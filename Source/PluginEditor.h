#pragma once
#include "PluginProcessor.h"

class ChopperEditor : public juce::AudioProcessorEditor,
                      public juce::FileDragAndDropTarget
{
public:
    explicit ChopperEditor(ChopperProcessor& p);
    ~ChopperEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
    bool isInterestedInFileDrag(const juce::StringArray&) override { return true; }
    void filesDropped(const juce::StringArray& files, int, int) override;
    void mouseDown(const juce::MouseEvent&) override;
private:
    void loadFile(const juce::File& f);
    ChopperProcessor& processor;
    juce::TextButton loadButton { "LOAD SAMPLE" };
    juce::ComboBox sliceBox;
    juce::Slider gainSlider;
    juce::Label nameLabel, gainLabel;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::Rectangle<int> waveArea;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChopperEditor)
};
