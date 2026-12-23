#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class NullFillAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit NullFillAudioProcessorEditor(NullFillAudioProcessor&);
    ~NullFillAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    class NullLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        NullLookAndFeel();
        void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
        void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
        void drawComboBox(juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
    };
    struct Control : juce::Component
    {
        juce::Slider slider;
        juce::Label label;
        Control(const juce::String& name, NullLookAndFeel& look);
        void resized() override;
    };
    void timerCallback() override;
    void randomize();

    NullFillAudioProcessor& processor;
    NullLookAndFeel look;
    std::array<std::unique_ptr<Control>, 11> controls;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 11> attachments;
    juce::ComboBox modeBox;
    juce::AudioProcessorValueTreeState::ComboBoxAttachment modeAttachment;
    juce::ToggleButton evolveButton { "AUTO EVOLVE" };
    juce::AudioProcessorValueTreeState::ButtonAttachment evolveAttachment;
    juce::TextButton mutateButton { "MUTATE" };
    juce::Label title, subtitle, status, creator, modeLabel;
    float pulse = 0.0f;
    float phase = 0.0f;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NullFillAudioProcessorEditor)
};
