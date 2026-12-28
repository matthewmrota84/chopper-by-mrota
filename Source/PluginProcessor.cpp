#include "PluginProcessor.h"
#include "PluginEditor.h"

ChopperProcessor::ChopperProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)) {}

void ChopperProcessor::prepareToPlay(double sr, int) { hostRate = sr; }

bool ChopperProcessor::isBusesLayoutSupported(const BusesLayout& l) const
{
    return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || l.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

bool ChopperProcessor::loadSample(const juce::File& f)
{
    juce::AudioFormatManager fm; fm.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> r(fm.createReaderFor(f));
    if (!r) return false;
    juce::AudioBuffer<float> buf((int)r->numChannels, (int)r->lengthInSamples);
    r->read(&buf, 0, (int)r->lengthInSamples, 0, true, true);
    const juce::ScopedLock sl(lock);
    sampleBuffer = std::move(buf);
    fileRate = r->sampleRate;
    sampleName = f.getFileName();
    samplePath = f.getFullPathName();
    for (auto& v : voices) v.active = false;
    return true;
}

void ChopperProcessor::startSlice(int slice, int note)
{
    if (sampleBuffer.getNumSamples() == 0) return;
    int n = juce::jmax(1, slices.load());
    slice = ((slice % n) + n) % n;
    double len = (double)sampleBuffer.getNumSamples() / n;
    for (auto& v : voices) if (!v.active)
    {
        v.active = true; v.note = note;
        v.pos = slice * len; v.end = v.pos + len;
        return;
    }
}
void ChopperProcessor::previewSlice(int i)
{
    const juce::ScopedLock sl(lock); startSlice(i, -1);
}

void ChopperProcessor::processBlock(juce::AudioBuffer<float>& out, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    out.clear();
    const juce::ScopedLock sl(lock);
    for (auto m : midi)
    {
        auto msg = m.getMessage();
        if (msg.isNoteOn()) startSlice(msg.getNoteNumber() - 60, msg.getNoteNumber());
        if (msg.isNoteOff())
            for (auto& v : voices) if (v.note == msg.getNoteNumber()) v.active = false;
    }
    if (sampleBuffer.getNumSamples() == 0) return;
    double step = fileRate / hostRate;
    for (auto& v : voices) if (v.active)
    {
        for (int i = 0; i < out.getNumSamples(); ++i)
        {
            if (v.pos >= v.end) { v.active = false; break; }
            int p = (int)v.pos;
            for (int ch = 0; ch < out.getNumChannels(); ++ch)
            {
                int sc = juce::jmin(ch, sampleBuffer.getNumChannels() - 1);
                out.addSample(ch, i, sampleBuffer.getSample(sc, p) * gain.load());
            }
            v.pos += step;
        }
    }
}

juce::AudioProcessorEditor* ChopperProcessor::createEditor() { return new ChopperEditor(*this); }

void ChopperProcessor::getStateInformation(juce::MemoryBlock& d)
{
    juce::ValueTree t("Chopper");
    t.setProperty("path", samplePath, nullptr);
    t.setProperty("slices", slices.load(), nullptr);
    if (auto xml = t.createXml()) copyXmlToBinary(*xml, d);
}
void ChopperProcessor::setStateInformation(const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size))
    {
        auto t = juce::ValueTree::fromXml(*xml);
        slices.store((int)t.getProperty("slices", 16));
        auto p = t.getProperty("path").toString();
        if (p.isNotEmpty()) loadSample(juce::File(p));
    }
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ChopperProcessor(); }
