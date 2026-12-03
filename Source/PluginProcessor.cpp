#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace {
const juce::StringArray ids { "grainOn", "phaserOn", "runciterOn", "delayOn", "reverbOn", "flangerOn", "modOn" };
const juce::StringArray names { "Grain Pitch", "Phaser", "Runciter", "Delay", "Reverb", "Flanger", "Modulation" };
}

FluxRackAudioProcessor::FluxRackAudioProcessor()
 : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
   parameters(*this, nullptr, "PARAMETERS", createParameterLayout()) {}

FluxRackAudioProcessor::APVTS::ParameterLayout FluxRackAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("masterMix", "Master Mix", juce::NormalisableRange<float>(0.0f, 1.0f), 1.0f));
    for (int i = 0; i < effectCount; ++i) {
        layout.add(std::make_unique<juce::AudioParameterBool>(ids[i], names[i] + " On", i == 0 || i == 3));
        layout.add(std::make_unique<juce::AudioParameterFloat>("wet" + juce::String(i), names[i] + " Mix", juce::NormalisableRange<float>(0.0f, 1.0f), 0.35f));
    }
    layout.add(std::make_unique<juce::AudioParameterFloat>("pitch", "Grain Pitch", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.01f), 7.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("grain", "Grain Size", juce::NormalisableRange<float>(30.0f, 250.0f, 1.0f), 90.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("rate", "Mod Rate", juce::NormalisableRange<float>(0.05f, 8.0f, 0.01f), 0.3f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("depth", "Mod Depth", juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("time", "Delay Time", juce::NormalisableRange<float>(30.0f, 1200.0f, 1.0f), 360.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("feedback", "Feedback", juce::NormalisableRange<float>(0.0f, 0.92f), 0.38f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("tone", "Tone", juce::NormalisableRange<float>(0.0f, 1.0f), 0.55f));
    return layout;
}

bool FluxRackAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    return (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo()) && in == out;
}

void FluxRackAudioProcessor::prepareToPlay(double sampleRate, int)
{
    sr = sampleRate;
    const auto size = static_cast<size_t>(std::max(4096.0, sr * 2.5));
    for (auto& effect : rings) for (auto& channel : effect) channel.assign(size, 0.0f);
    write.fill(0);
    for (auto& ch : phaserState) ch.fill(0.0f);
}

float FluxRackAudioProcessor::read(const std::vector<float>& ring, float delaySamples) const noexcept
{
    if (ring.empty()) return 0.0f;
    const float size = static_cast<float>(ring.size());
    float pos = static_cast<float>(write[0]) - delaySamples;
    while (pos < 0.0f) pos += size;
    const int a = static_cast<int>(pos) % static_cast<int>(ring.size());
    const int b = (a + 1) % static_cast<int>(ring.size());
    const float frac = pos - std::floor(pos);
    return ring[static_cast<size_t>(a)] * (1.0f - frac) + ring[static_cast<size_t>(b)] * frac;
}

void FluxRackAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = std::min(2, buffer.getNumChannels());
    const int n = buffer.getNumSamples();
    auto val = [this](const char* id) { return parameters.getRawParameterValue(id)->load(); };
    const float master = val("masterMix"), pitchRatio = std::pow(2.0f, val("pitch") / 12.0f);
    const float grainMs = val("grain"), rate = val("rate"), depth = val("depth"), timeMs = val("time"), feedback = val("feedback"), tone = val("tone");
    const float grainLen = grainMs * static_cast<float>(sr) / 1000.0f;
    std::array<float, effectCount> wet{}; std::array<bool, effectCount> enabled{};
    for (int i = 0; i < effectCount; ++i) { wet[static_cast<size_t>(i)] = val(("wet" + juce::String(i)).toRawUTF8()); enabled[static_cast<size_t>(i)] = val(ids[i].toRawUTF8()) > 0.5f; }
    const float delaySamps = timeMs * static_cast<float>(sr) / 1000.0f;
    for (int s = 0; s < n; ++s) {
        const int w = write[0];
        const float phase = static_cast<float>(w) * rate / static_cast<float>(sr) * juce::MathConstants<float>::twoPi;
        for (int ch = 0; ch < channels; ++ch) {
            float x = buffer.getSample(ch, s), y = x;
            auto& grain = rings[0][static_cast<size_t>(ch)];
            auto& ph = phaserState[static_cast<size_t>(ch)];
            auto blend = [](float dry, float wet, float mix) { return dry + (wet - dry) * mix; };
            if (enabled[0]) {
                grain[static_cast<size_t>(w)] = y;
                const float p = std::fmod(static_cast<float>(w), grainLen) / grainLen;
                const float p2 = std::fmod(p + 0.5f, 1.0f);
                const float d1 = std::max(2.0f, grainLen * (1.0f - p));
                const float d2 = std::max(2.0f, grainLen * (1.0f - p2));
                const float g1 = 0.5f - 0.5f * std::cos(juce::MathConstants<float>::twoPi * p);
                const float g2 = 0.5f - 0.5f * std::cos(juce::MathConstants<float>::twoPi * p2);
                const float shifted = (read(grain, d1 * pitchRatio) * g1 + read(grain, d2 * pitchRatio) * g2) / std::max(0.25f, g1 + g2);
                y = blend(y, shifted, wet[0]);
            }
            if (enabled[1]) {
                float z = y; const float a = 0.15f + 0.72f * (0.5f + 0.5f * std::sin(phase));
                for (auto& state : ph) { const float out = -a * z + state; state = z + a * out; z = out; }
                y = blend(y, z, wet[1]);
            }
            if (enabled[2]) {
                const float ringMod = y * (0.65f + 0.35f * std::sin(phase * 0.73f + ch * 0.4f));
                const float driven = std::tanh(y * (1.0f + 14.0f * (1.0f - tone)));
                y = blend(y, 0.65f * driven + 0.35f * ringMod, wet[2]);
            }
            if (enabled[3]) {
                auto& d = rings[3][static_cast<size_t>(ch)]; d[static_cast<size_t>(w)] = y + read(d, delaySamps) * feedback;
                y = blend(y, read(d, delaySamps), wet[3]);
            }
            if (enabled[4]) {
                auto& r = rings[4][static_cast<size_t>(ch)];
                const float a = read(r, sr * 0.0297f), b = read(r, sr * 0.0371f), c = read(r, sr * 0.0411f), e = read(r, sr * 0.0533f);
                const float tail = (a + b + c + e) * 0.25f;
                r[static_cast<size_t>(w)] = y + tail * (0.55f + 0.35f * tone);
                y = blend(y, tail, wet[4]);
            }
            if (enabled[5]) {
                auto& f = rings[5][static_cast<size_t>(ch)]; f[static_cast<size_t>(w)] = y;
                const float mod = 1.0f + (0.5f + 0.5f * std::sin(phase * 0.42f)) * depth * 9.0f;
                y = blend(y, read(f, 2.0f + mod * 0.001f * static_cast<float>(sr)), wet[5]);
            }
            if (enabled[6]) {
                auto& m = rings[6][static_cast<size_t>(ch)]; m[static_cast<size_t>(w)] = y;
                const float mod = (0.5f + 0.5f * std::sin(phase + ch * 0.2f)) * depth;
                const float chorus = read(m, (14.0f + 18.0f * mod) * static_cast<float>(sr) / 1000.0f);
                y = blend(y, 0.5f * (y + chorus), wet[6]);
            }
            buffer.setSample(ch, s, x + (y - x) * master);
        }
        write[0] = (w + 1) % static_cast<int>(rings[0][0].size());
        for (int i = 1; i < effectCount; ++i) write[static_cast<size_t>(i)] = write[0];
    }
}

juce::AudioProcessorEditor* FluxRackAudioProcessor::createEditor() { return new FluxRackAudioProcessorEditor(*this); }
void FluxRackAudioProcessor::getStateInformation(juce::MemoryBlock& dest) { auto state = parameters.copyState(); std::unique_ptr<juce::XmlElement> xml(state.createXml()); copyXmlToBinary(*xml, dest); }
void FluxRackAudioProcessor::setStateInformation(const void* data, int size) { std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size)); if (xml && xml->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*xml)); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new FluxRackAudioProcessor(); }
