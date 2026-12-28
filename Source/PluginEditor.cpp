#include "PluginEditor.h"

ChopperEditor::ChopperEditor(ChopperProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    loadButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffff6a00));
    loadButton.onClick = [this]
    {
        chooser = std::make_unique<juce::FileChooser>("Load sample",
            juce::File::getSpecialLocation(juce::File::userMusicDirectory),
            "*.wav;*.mp3;*.aiff;*.flac;*.ogg");
        chooser->launchAsync(juce::FileBrowserComponent::openMode
            | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            { if (fc.getResult().existsAsFile()) loadFile(fc.getResult()); });
    };
    addAndMakeVisible(loadButton);

    for (int n : {4, 8, 16, 32}) sliceBox.addItem(juce::String(n) + " slices", n);
    sliceBox.setSelectedId(processor.getSlices(), juce::dontSendNotification);
    sliceBox.onChange = [this] { processor.setSlices(sliceBox.getSelectedId()); repaint(); };
    addAndMakeVisible(sliceBox);

    gainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 20);
    gainSlider.setRange(0.0, 1.5, 0.01);
    gainSlider.setValue(processor.gain.load(), juce::dontSendNotification);
    gainSlider.onValueChange = [this] { processor.gain.store((float)gainSlider.getValue()); };
    gainSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff6a00));
    addAndMakeVisible(gainSlider);

    gainLabel.setText("GAIN", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centred);
    gainLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(gainLabel);

    nameLabel.setText(processor.getSampleName(), juce::dontSendNotification);
    nameLabel.setJustificationType(juce::Justification::centred);
    nameLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(nameLabel);
    setSize(760, 480);
}

void ChopperEditor::loadFile(const juce::File& f)
{
    if (processor.loadSample(f))
    {
        nameLabel.setText(processor.getSampleName(), juce::dontSendNotification);
        repaint();
    }
}
void ChopperEditor::filesDropped(const juce::StringArray& files, int, int)
{
    if (!files.isEmpty()) loadFile(juce::File(files[0]));
}
void ChopperEditor::mouseDown(const juce::MouseEvent& e)
{
    if (waveArea.contains(e.getPosition()))
    {
        int s = (e.x - waveArea.getX()) * processor.getSlices() / juce::jmax(1, waveArea.getWidth());
        processor.previewSlice(s);
    }
}

void ChopperEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff141414));
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(34.0f, juce::Font::bold));
    g.drawText("CHOPPER", 0, 12, getWidth(), 42, juce::Justification::centred);
    g.setColour(juce::Colour(0xffff6a00));
    g.setFont(juce::FontOptions(16.0f, juce::Font::bold));
    g.drawText("by MROTA  |  C4 = slice 1  |  click wave to preview",
               0, 54, getWidth(), 24, juce::Justification::centred);

    g.setColour(juce::Colour(0xff222222));
    g.fillRoundedRectangle(waveArea.toFloat(), 8.0f);
    const juce::ScopedLock sl(processor.getLock());
    auto& buf = processor.getSampleBuffer();
    if (buf.getNumSamples() == 0)
    {
        g.setColour(juce::Colours::grey);
        g.setFont(juce::FontOptions(20.0f));
        g.drawText("Drag a sample here or LOAD SAMPLE", waveArea, juce::Justification::centred);
        return;
    }
    g.setColour(juce::Colour(0xffff6a00));
    int total = buf.getNumSamples();
    for (int x = 0; x < waveArea.getWidth(); ++x)
    {
        int start = x * total / waveArea.getWidth();
        int end = juce::jmax(start + 1, (x + 1) * total / waveArea.getWidth());
        float peak = 0.0f;
        for (int i = start; i < end; i += juce::jmax(1, (end - start) / 64))
            peak = juce::jmax(peak, std::abs(buf.getSample(0, i)));
        float h = peak * waveArea.getHeight() * 0.48f;
        float cx = (float)(waveArea.getX() + x);
        float cy = (float)waveArea.getCentreY();
        g.drawLine(cx, cy - h, cx, cy + h, 1.0f);
    }
    g.setColour(juce::Colours::white.withAlpha(0.65f));
    int n = processor.getSlices();
    for (int i = 1; i < n; ++i)
    {
        float x = waveArea.getX() + waveArea.getWidth() * (float)i / (float)n;
        g.drawLine(x, (float)waveArea.getY(), x, (float)waveArea.getBottom(), 1.0f);
    }
}

void ChopperEditor::resized()
{
    auto a = getLocalBounds().reduced(24);
    a.removeFromTop(64);
    waveArea = a.removeFromTop(220);
    nameLabel.setBounds(a.removeFromTop(30));
    a.removeFromTop(10);
    loadButton.setBounds(a.removeFromLeft(200).removeFromTop(44));
    a.removeFromLeft(20);
    sliceBox.setBounds(a.removeFromLeft(160).removeFromTop(44));
    auto g = a.removeFromRight(120);
    gainLabel.setBounds(g.removeFromTop(20));
    gainSlider.setBounds(g.removeFromTop(90));
}
