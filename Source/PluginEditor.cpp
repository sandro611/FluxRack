#include "PluginEditor.h"
FluxRackAudioProcessorEditor::FluxRackAudioProcessorEditor(FluxRackAudioProcessor& p) : AudioProcessorEditor(&p), processor(p)
{
    setSize(820, 530);
    title.setText("FLUXRACK", juce::dontSendNotification); title.setFont(juce::Font(juce::FontOptions(28.0f, juce::Font::bold))); title.setColour(juce::Label::textColourId, juce::Colour(0xffe9f2ff)); addAndMakeVisible(title);
    subtitle.setText("CREATIVE MULTI-EFFECTS  /  X64 VST3", juce::dontSendNotification); subtitle.setFont(juce::Font(juce::FontOptions(12.0f))); subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff91a4b9)); addAndMakeVisible(subtitle);
    const juce::StringArray fx {"GRAIN PITCH", "PHASER", "RUNCITER", "DELAY", "REVERB", "FLANGER", "MODULATION"};
    for (int i=0;i<7;++i) {
        names[static_cast<size_t>(i)].setText(fx[i], juce::dontSendNotification); names[static_cast<size_t>(i)].setJustificationType(juce::Justification::centred); names[static_cast<size_t>(i)].setColour(juce::Label::textColourId, juce::Colour(0xffd6e3f0)); addAndMakeVisible(names[static_cast<size_t>(i)]);
        on[static_cast<size_t>(i)].setButtonText("ON"); addAndMakeVisible(on[static_cast<size_t>(i)]);
        mix[static_cast<size_t>(i)].setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); mix[static_cast<size_t>(i)].setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18); mix[static_cast<size_t>(i)].setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff55d6c2)); addAndMakeVisible(mix[static_cast<size_t>(i)]);
        mixAttach[static_cast<size_t>(i)] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "wet"+juce::String(i), mix[static_cast<size_t>(i)]);
        const juce::StringArray id {"grainOn","phaserOn","runciterOn","delayOn","reverbOn","flangerOn","modOn"};
        onAttach[static_cast<size_t>(i)] = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.parameters, id[i], on[static_cast<size_t>(i)]);
    }
    master.setSliderStyle(juce::Slider::LinearHorizontal); master.setTextBoxStyle(juce::Slider::TextBoxRight, false, 55, 20); master.setColour(juce::Slider::thumbColourId, juce::Colour(0xff55d6c2)); addAndMakeVisible(master);
    masterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "masterMix", master);
    const juce::StringArray extraIds { "pitch", "grain", "rate", "depth", "time", "feedback", "tone" };
    const juce::StringArray extraNames { "PITCH (SEMITONES)", "GRAIN (MS)", "RATE (HZ)", "DEPTH", "TIME (MS)", "FEEDBACK", "TONE" };
    for (int i=0;i<7;++i) { auto& sl=extra[static_cast<size_t>(i)]; sl.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); sl.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18); sl.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff8ba9ff)); addAndMakeVisible(sl); auto& lb=extraLabels[static_cast<size_t>(i)]; lb.setText(extraNames[i], juce::dontSendNotification); lb.setFont(juce::Font(juce::FontOptions(9.0f))); lb.setColour(juce::Label::textColourId, juce::Colour(0xff91a4b9)); lb.setJustificationType(juce::Justification::centred); addAndMakeVisible(lb); extraAttach[static_cast<size_t>(i)] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, extraIds[i], sl); }
}
void FluxRackAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101722)); g.setColour(juce::Colour(0xff1c2938)); g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(14.0f), 14.0f);
    g.setColour(juce::Colour(0xff55d6c2)); g.fillRoundedRectangle(28.0f, 27.0f, 5.0f, 46.0f, 2.5f);
    g.setColour(juce::Colour(0xff26384a)); for(int i=0;i<7;++i) g.drawRoundedRectangle(26.0f+i*109.0f, 112.0f, 102.0f, 218.0f, 9.0f, 1.0f);
    g.setColour(juce::Colour(0xff26384a)); g.drawRoundedRectangle(26.0f, 346.0f, 768.0f, 119.0f, 9.0f, 1.0f);
    g.setColour(juce::Colour(0xff91a4b9)); g.setFont(12.0f); g.drawText("GLOBAL CONTROLS", 36, 350, 200, 20, juce::Justification::centredLeft); g.drawText("OUTPUT", 36, 484, 62, 20, juce::Justification::centredLeft);
}
void FluxRackAudioProcessorEditor::resized()
{
    title.setBounds(44, 24, 250, 38); subtitle.setBounds(46, 60, 300, 22);
    for(int i=0;i<7;++i) { const int x=26+i*109; names[static_cast<size_t>(i)].setBounds(x+5, 124, 92, 32); on[static_cast<size_t>(i)].setBounds(x+19, 164, 64, 24); mix[static_cast<size_t>(i)].setBounds(x+8, 198, 86, 112); const int ex=32+i*108; extraLabels[static_cast<size_t>(i)].setBounds(ex, 373, 96, 18); extra[static_cast<size_t>(i)].setBounds(ex+9, 391, 78, 68); }
    master.setBounds(99, 480, 220, 28);
}
