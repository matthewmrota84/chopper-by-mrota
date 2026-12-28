#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <atomic>

class ChopperProcessor : public juce::AudioProcessor
{
public:
    ChopperProcessor();
    ~ChopperProcessor() override = default;
    void prepareToPlay(double, int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Chopper by Mrota"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    bool loadSample(const juce::File& f);
    void previewSlice(int i);
    void setSlices(int n) { slices.store(n); }
    int getSlices() const { return slices.load(); }
    juce::String getSampleName() const { return sampleName; }
    const juce::AudioBuffer<float>& getSampleBuffer() const { return sampleBuffer; }
    juce::CriticalSection& getLock() { return lock; }
    std::atomic<float> gain { 0.9f };

private:
    struct Voice { bool active=false; double pos=0, end=0; int note=-1; };
    void startSlice(int slice, int note);
    juce::AudioBuffer<float> sampleBuffer;
    double fileRate = 44100.0, hostRate = 44100.0;
    juce::String sampleName = "No sample loaded";
    juce::String samplePath;
    std::atomic<int> slices { 16 };
    Voice voices[32];
    juce::CriticalSection lock;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChopperProcessor)
};
