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
    juce::TextButton randomizeButton;
    juce::Label title, subtitle;
    std::array<juce::ToggleButton, 8> on;
    std::array<juce::Label, 8> effectNames;
    std::array<std::array<juce::Slider, 3>, 8> effectSliders;
    std::array<std::array<juce::Label, 3>, 8> effectLabels;
    std::array<std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 3>, 8> effectAttachments;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>, 8> onAttachments;
    std::array<juce::Slider, 7> globals;
    std::array<juce::Label, 7> globalLabels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 7> globalAttachments;
    std::array<juce::ToggleButton, 2> syncButtons;
    std::array<juce::ComboBox, 2> syncDivisions;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>, 2> syncButtonAttachments;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>, 2> syncDivisionAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FluxRackAudioProcessorEditor)
};
