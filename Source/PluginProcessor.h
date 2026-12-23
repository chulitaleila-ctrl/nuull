#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <vector>

class NullFillAudioProcessor final : public juce::AudioProcessor
{
public:
    NullFillAudioProcessor();
    ~NullFillAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "NULL//FILL"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 5.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    float getActivity() const noexcept { return activity.load(); }
    float getGeneratedLevel() const noexcept { return generatedLevel.load(); }
    float getGapState() const noexcept { return gapState.load(); }
    float getVoiceEnvelope() const noexcept { return voiceEnvelope.load(); }

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    static constexpr int historySeconds = 5;
    static constexpr int maxGrains = 32;
    struct Grain
    {
        double position = 0.0;
        double increment = 1.0;
        int age = 0;
        int length = 1;
        float gain = 0.0f;
        float phase = 0.0f;
        float modulationRate = 0.0f;
        bool active = false;
    };
    struct FilterState { float low = 0.0f, band = 0.0f; };

    std::array<std::vector<float>, 2> history;
    std::array<std::array<Grain, maxGrains>, 2> grains;
    std::array<FilterState, 2> filterStates;
    int writePosition = 0;
    int historySize = 0;
    double currentSampleRate = 44100.0;
    float envelope = 0.0f;
    float wetGate = 0.0f;
    float gapSamples = 0.0f;
    int samplesUntilSpawn = 0;
    bool inGap = false;
    juce::Random random;
    std::atomic<float> activity { 0.0f }, generatedLevel { 0.0f }, gapState { 0.0f }, voiceEnvelope { 0.0f };

    float readHistory(int channel, double position) const noexcept;
    void spawnGrain(int channel, float grainMs, float pitch, float mutation, float density, int mode, float spectral);
    float shapeSample(float sample, int channel, int mode, float matter, float spectral, Grain& grain) noexcept;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NullFillAudioProcessor)
};
