#include "PluginEditor.h"

ChopperEditor::ChopperEditor(ChopperProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      rateAttachment(p.apvts, "rate", rateSlider),
      depthAttachment(p.apvts, "depth", depthSlider),
      mixAttachment(p.apvts, "mix", mixSlider)
{
    titleLabel.setText("CHOPPER by MROTA", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setFont(juce::FontOptions(28.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(titleLabel);

    auto setup = [this](juce::Slider& s, juce::Label& l, const juce::String& name)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 20);
        s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::red);
        s.setColour(juce::Slider::thumbColourId, juce::Colours::white);
        addAndMakeVisible(s);

        l.setText(name, juce::dontSendNotification);
        l.setJustificationType(juce::Justification::centred);
        l.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(l);
    };

    setup(rateSlider, rateLabel, "RATE");
    setup(depthSlider, depthLabel, "DEPTH");
    setup(mixSlider, mixLabel, "MIX");

    setSize(480, 320);
}

void ChopperEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff111111));
    g.setColour(juce::Colours::red);
    g.fillRect(0, 0, getWidth(), 4);
}

void ChopperEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    titleLabel.setBounds(area.removeFromTop(50));

    auto row = area;
    auto rateArea = row.removeFromLeft(row.getWidth() / 3);
    auto depthArea = row.removeFromLeft(row.getWidth() / 2);
    auto mixArea = row;

    rateLabel.setBounds(rateArea.removeFromTop(25));
    rateSlider.setBounds(rateArea);
    depthLabel.setBounds(depthArea.removeFromTop(25));
    depthSlider.setBounds(depthArea);
    mixLabel.setBounds(mixArea.removeFromTop(25));
    mixSlider.setBounds(mixArea);
}
