#include "PluginProcessor.h"
#include "PluginEditor.h"

ChopperProcessor::ChopperProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout ChopperProcessor::createLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"rate", 1}, "Rate",
        juce::NormalisableRange<float>(0.1f, 20.0f, 0.01f, 0.3f), 4.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"depth", 1}, "Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"mix", 1}, "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    return { params.begin(), params.end() };
}

void ChopperProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    phase = 0.0;
    smoothedGain = 1.0f;
}

bool ChopperProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void ChopperProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const float rate = apvts.getRawParameterValue("rate")->load();
    const float depth = apvts.getRawParameterValue("depth")->load() / 100.0f;
    const float mix = apvts.getRawParameterValue("mix")->load() / 100.0f;
    const double phaseInc = rate / currentSampleRate;

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        const float target = (phase < 0.5) ? 1.0f : (1.0f - depth);
        smoothedGain += 0.01f * (target - smoothedGain);
        const float gain = (1.0f - mix) + mix * smoothedGain;

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.getWritePointer(ch)[i] *= gain;

        phase += phaseInc;
        if (phase >= 1.0) phase -= 1.0;
    }
}

juce::AudioProcessorEditor* ChopperProcessor::createEditor()
{
    return new ChopperEditor(*this);
}

void ChopperProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary(*xml, destData);
}

void ChopperProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ChopperProcessor();
}
