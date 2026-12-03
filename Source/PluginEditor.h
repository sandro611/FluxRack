#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class FluxRackAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit FluxRackAudioProcessorEditor(FluxRackAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    FluxRackAudioProcessor& processor;
    juce::Slider master;
    juce::Label title, subtitle;
    std::array<juce::ToggleButton, 7> on;
    std::array<juce::Slider, 7> mix;
    std::array<juce::Label, 7> names;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 7> mixAttach;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>, 7> onAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterAttach;
    std::array<juce::Slider, 7> extra;
    std::array<juce::Label, 7> extraLabels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 7> extraAttach;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FluxRackAudioProcessorEditor)
};
