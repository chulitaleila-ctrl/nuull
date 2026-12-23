#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    constexpr float pi = juce::MathConstants<float>::pi;
    float smoothStep(float x) noexcept { x = juce::jlimit(0.0f, 1.0f, x); return x * x * (3.0f - 2.0f * x); }
}

NullFillAudioProcessor::NullFillAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Voice", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "NULLFILL", createParameterLayout())
{}

juce::AudioProcessorValueTreeState::ParameterLayout NullFillAudioProcessor::createParameterLayout()
{
    using Float = juce::AudioParameterFloat;
    using Choice = juce::AudioParameterChoice;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<Float>("threshold", "Threshold", juce::NormalisableRange<float>(-60.0f, -18.0f, 0.1f), -42.0f));
    p.push_back(std::make_unique<Float>("gap", "Gap Hold", juce::NormalisableRange<float>(8.0f, 180.0f, 1.0f), 42.0f));
    p.push_back(std::make_unique<Float>("grain", "Grain", juce::NormalisableRange<float>(25.0f, 600.0f, 1.0f), 170.0f));
    p.push_back(std::make_unique<Float>("density", "Density", juce::NormalisableRange<float>(0.2f, 22.0f, 0.1f), 5.5f));
    p.push_back(std::make_unique<Float>("mutation", "Mutation", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.78f));
    p.push_back(std::make_unique<Float>("pitch", "Pitch", juce::NormalisableRange<float>(-24.0f, 24.0f, 0.01f), 5.0f));
    p.push_back(std::make_unique<Float>("matter", "Matter", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.62f));
    p.push_back(std::make_unique<Float>("spectral", "Spectral", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.55f));
    p.push_back(std::make_unique<Float>("space", "Space", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.48f));
    p.push_back(std::make_unique<Float>("mix", "Wet", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.85f));
    p.push_back(std::make_unique<Float>("output", "Output", juce::NormalisableRange<float>(-24.0f, 6.0f, 0.1f), -2.0f));
    p.push_back(std::make_unique<Choice>("mode", "Organism", juce::StringArray {
        "ORGANISM", "PHANTOM MEMORY", "VOCAL FOSSIL", "ANATOMY.EXE", "SPECIES",
        "MATTER", "NULL", "PARASITE", "DREAM ENGINE", "XENOLINGUA" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterBool>("evolve", "Auto Evolve", true));
    return { p.begin(), p.end() };
}

void NullFillAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    historySize = juce::jmax(1, (int) (sampleRate * historySeconds));
    for (auto& h : history) h.assign((size_t) historySize, 0.0f);
    for (auto& channelGrains : grains) for (auto& g : channelGrains) g = {};
    for (auto& f : filterStates) f = {};
    writePosition = 0;
    envelope = wetGate = gapSamples = 0.0f;
    samplesUntilSpawn = 0;
    inGap = false;
}

void NullFillAudioProcessor::releaseResources() {}

float NullFillAudioProcessor::readHistory(int channel, double position) const noexcept
{
    if (historySize <= 1) return 0.0f;
    while (position < 0.0) position += historySize;
    while (position >= historySize) position -= historySize;
    const int i0 = (int) position;
    const int i1 = (i0 + 1) % historySize;
    const float frac = (float) (position - i0);
    return history[(size_t) channel][(size_t) i0] * (1.0f - frac) + history[(size_t) channel][(size_t) i1] * frac;
}

void NullFillAudioProcessor::spawnGrain(int channel, float grainMs, float pitch, float mutation, float density, int mode, float spectral)
{
    auto& pool = grains[(size_t) channel];
    Grain* slot = nullptr;
    for (auto& g : pool) if (!g.active) { slot = &g; break; }
    if (slot == nullptr) slot = &*std::min_element(pool.begin(), pool.end(), [](const Grain& a, const Grain& b) { return a.age > b.age; });

    const int length = juce::jlimit(96, juce::jmax(96, historySize / 2), (int) (currentSampleRate * grainMs * 0.001f));
    const double safeHistory = (double) juce::jmax(128, historySize - length - 2);
    const double lookBack = currentSampleRate * (0.045 + random.nextDouble() * (0.85 + 2.4 * mutation));
    const double offset = juce::jlimit(64.0, safeHistory, lookBack);
    const float semitoneDrift = (random.nextFloat() * 2.0f - 1.0f) * mutation * (mode == 4 ? 30.0f : 18.0f);
    const double semitones = pitch + semitoneDrift;
    double ratio = std::pow(2.0, semitones / 12.0);
    if (mode == 1 && random.nextFloat() < mutation * 0.42f) ratio = -ratio;
    if (mode == 8) ratio *= 0.65 + random.nextDouble() * 0.8;
    if (mode == 9) ratio *= random.nextBool() ? 1.0 : 0.5;
    ratio *= 1.0 + (random.nextDouble() * 2.0 - 1.0) * mutation * 0.22;

    slot->position = (double) writePosition - offset;
    slot->increment = juce::jlimit(-3.2, 3.2, ratio);
    slot->age = 0;
    slot->length = length;
    slot->gain = (0.16f + 0.20f * density / 22.0f) * (0.75f + random.nextFloat() * 0.5f);
    slot->phase = random.nextFloat() * juce::MathConstants<float>::twoPi;
    slot->modulationRate = 0.15f + random.nextFloat() * (2.0f + spectral * 13.0f);
    slot->active = true;
}

float NullFillAudioProcessor::shapeSample(float x, int channel, int mode, float matter, float spectral, Grain& grain) noexcept
{
    auto& f = filterStates[(size_t) channel];
    const float mod = std::sin(grain.phase);
    grain.phase += (0.0002f + grain.modulationRate / (float) currentSampleRate) * juce::MathConstants<float>::twoPi;
    if (grain.phase > juce::MathConstants<float>::twoPi) grain.phase -= juce::MathConstants<float>::twoPi;

    switch (mode)
    {
        case 0: // ORGANISM: breathing formant bands
            f.low += (0.012f + matter * 0.045f) * (x - f.low);
            x = x * (0.65f + 0.35f * mod) + (x - f.low) * (0.3f + spectral * 1.4f);
            break;
        case 1: // PHANTOM MEMORY: spectral afterimage / gated residue
            f.low += 0.018f * (x - f.low);
            x = (x - f.low) * (0.55f + 0.45f * std::abs(mod)) + f.low * 0.25f;
            break;
        case 2: // VOCAL FOSSIL: brittle mineral partials
            x = std::sin(x * (2.0f + matter * 18.0f)) * (0.55f + 0.45f * std::abs(x));
            x = std::floor(x * (8.0f + spectral * 48.0f)) / (8.0f + spectral * 48.0f);
            break;
        case 3: // ANATOMY.EXE: moving throat / nasal resonances
            f.low += 0.025f * (x - f.low);
            f.band += 0.07f * ((x - f.low) - f.band);
            x = f.band * (1.0f + spectral * 2.0f) + f.low * (0.25f + 0.35f * mod);
            break;
        case 4: // SPECIES: unstable harmonic population
            x = std::tanh(x * (1.0f + matter * 8.0f)) * (0.6f + 0.4f * std::sin(grain.phase * (1.0f + spectral * 7.0f)));
            break;
        case 5: // MATTER: liquid / elastic / metallic transitions
            f.low += (0.004f + spectral * 0.055f) * (x - f.low);
            x = std::tanh((x + f.low * matter * 2.0f) * (1.0f + matter * 7.0f));
            break;
        case 6: // NULL: subtractive holes and phase voids
            x *= 0.5f + 0.5f * std::sin(grain.phase * (2.0f + spectral * 18.0f));
            break;
        case 7: // PARASITE: amplitude-locked secondary oscillator
            x = x * (0.25f + 0.75f * std::abs(mod)) + std::sin(grain.phase * 1.73f) * std::abs(x) * matter;
            break;
        case 8: // DREAM ENGINE: unstable slow pitch-cloud envelope
            x = x * (0.72f + 0.28f * std::sin(grain.phase * 0.31f)) + f.low * spectral * 0.4f;
            f.low += 0.008f * (x - f.low);
            break;
        case 9: // XENOLINGUA: formant fragmentation and alien consonants
            f.band += 0.11f * (x - f.band);
            x = (x - f.band) * (0.35f + spectral * 2.0f) + std::copysign(std::sqrt(std::abs(f.band)), f.band) * matter;
            break;
        default: break;
    }
    return juce::jlimit(-1.5f, 1.5f, x);
}

void NullFillAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int inputChannels = juce::jmin(2, getTotalNumInputChannels());
    const int outputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();
    for (int ch = inputChannels; ch < outputChannels; ++ch) buffer.clear(ch, 0, numSamples);

    auto value = [this](const char* id) { return parameters.getRawParameterValue(id)->load(); };
    const float threshold = juce::Decibels::decibelsToGain(value("threshold"));
    const int gapHold = (int) (currentSampleRate * value("gap") * 0.001f);
    const float grainMs = value("grain"), density = value("density"), mutation = value("mutation");
    const float pitch = value("pitch"), matter = value("matter"), spectral = value("spectral");
    const float space = value("space"), wet = value("mix"), outputGain = juce::Decibels::decibelsToGain(value("output"));
    const int mode = juce::jlimit(0, 9, (int) value("mode"));
    const bool evolve = value("evolve") > 0.5f;
    const int spawnInterval = juce::jmax(1, (int) (currentSampleRate / juce::jmax(0.2f, density)));
    float activitySum = 0.0f, generatedSum = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float mono = 0.0f;
        for (int ch = 0; ch < inputChannels; ++ch) mono += buffer.getSample(ch, i);
        mono /= (float) juce::jmax(1, inputChannels);
        const float magnitude = std::abs(mono);
        const float attack = 0.035f, release = 0.0014f;
        envelope += (magnitude > envelope ? attack : release) * (magnitude - envelope);
        const bool quiet = envelope < threshold;
        gapSamples = quiet ? gapSamples + 1.0f : 0.0f;
        const bool confirmedGap = quiet && gapSamples >= (float) gapHold;

        // Hysteretic gap state: generated audio is only allowed after a confirmed vocal gap.
        if (confirmedGap != inGap)
        {
            inGap = confirmedGap;
            if (inGap) samplesUntilSpawn = 0;
        }
        const float gateTarget = inGap ? 1.0f : 0.0f;
        const float gateStep = 1.0f / (float) juce::jmax(1, (int) (currentSampleRate * (inGap ? 0.018 : 0.009)));
        wetGate += juce::jlimit(-gateStep, gateStep, gateTarget - wetGate);

        // Capture the live voice continuously; the synthesis engine reads only from this private history.
        for (int ch = 0; ch < 2; ++ch)
        {
            const int sourceCh = inputChannels == 1 ? 0 : ch;
            history[(size_t) ch][(size_t) writePosition] = inputChannels > 0 ? buffer.getSample(sourceCh, i) : 0.0f;
        }

        if (inGap && samplesUntilSpawn <= 0)
        {
            for (int ch = 0; ch < 2; ++ch)
                spawnGrain(ch, grainMs, pitch, mutation, density, mode, spectral);
            const float randomFactor = evolve ? (0.45f + random.nextFloat() * (1.1f + mutation * 1.7f)) : 1.0f;
            samplesUntilSpawn = (int) (spawnInterval * randomFactor);
        }
        --samplesUntilSpawn;

        for (int ch = 0; ch < outputChannels; ++ch)
        {
            const int sourceCh = inputChannels == 1 ? 0 : juce::jmin(ch, inputChannels - 1);
            const float dry = inputChannels > 0 ? buffer.getSample(sourceCh, i) : 0.0f;
            float synthesized = 0.0f;
            const int grainCh = juce::jmin(ch, 1);
            for (auto& grain : grains[(size_t) grainCh])
            {
                if (!grain.active) continue;
                const float phase = (float) grain.age / (float) juce::jmax(1, grain.length - 1);
                const float window = 0.5f - 0.5f * std::cos(juce::MathConstants<float>::twoPi * phase);
                float sample = readHistory(grainCh, grain.position);
                sample = shapeSample(sample, grainCh, mode, matter, spectral, grain);
                const float stereoDrift = ch == 1 ? (1.0f - space * 0.42f + std::sin(grain.phase * 0.37f) * space * 0.18f) : (1.0f + std::sin(grain.phase * 0.29f) * space * 0.12f);
                synthesized += sample * window * grain.gain * stereoDrift;
                grain.position += grain.increment;
                if (++grain.age >= grain.length) grain.active = false;
            }
            // No generated signal is audible while the input voice is active. Dry voice remains untouched.
            const float wetOnlyInGap = inGap ? synthesized * wet * wetGate : 0.0f;
            const float result = (dry + wetOnlyInGap) * outputGain;
            buffer.setSample(ch, i, result);
            generatedSum += std::abs(wetOnlyInGap);
        }
        writePosition = (writePosition + 1) % historySize;
        activitySum += juce::jlimit(0.0f, 1.0f, envelope * 5.0f);
    }
    const float inv = 1.0f / (float) juce::jmax(1, numSamples * juce::jmax(1, outputChannels));
    activity.store(activitySum / (float) juce::jmax(1, numSamples));
    generatedLevel.store(generatedSum * inv * 3.0f);
    gapState.store(inGap ? wetGate : 0.0f);
    voiceEnvelope.store(envelope);
}

void NullFillAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void NullFillAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new NullFillAudioProcessor(); }
