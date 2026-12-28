#pragma once
#include "PluginProcessor.h"

class ChopperEditor : public juce::AudioProcessorEditor
{
public:
    explicit ChopperEditor(ChopperProcessor& p);
    ~ChopperEditor() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    ChopperProcessor& processor;

    juce::Slider rateSlider, depthSlider, mixSlider;
    juce::Label rateLabel, depthLabel, mixLabel, titleLabel;

    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    Attachment rateAttachment, depthAttachment, mixAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChopperEditor)
};
