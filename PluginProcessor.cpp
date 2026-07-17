#include "PluginProcessor.h"

KontaktMasqueradeAudioProcessor::KontaktMasqueradeAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    mFormatManager.registerBasicFormats();
    for (int i = 0; i < 16; ++i)
        mSampler.addVoice (new juce::SamplerVoice());
}

KontaktMasqueradeAudioProcessor::~KontaktMasqueradeAudioProcessor() {}

void KontaktMasqueradeAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    mSampler.setCurrentPlaybackSampleRate (sampleRate);
}

void KontaktMasqueradeAudioProcessor::releaseResources() {}

bool KontaktMasqueradeAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

void KontaktMasqueradeAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    mSampler.renderNextBlock (buffer, midiMessages, 0, buffer.getNumSamples());
}

bool KontaktMasqueradeAudioProcessor::hasEditor() const { return false; }
juce::AudioProcessorEditor* KontaktMasqueradeAudioProcessor::createEditor() { return nullptr; }

void KontaktMasqueradeAudioProcessor::getStateInformation (juce::MemoryBlock& destData) {}
void KontaktMasqueradeAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KontaktMasqueradeAudioProcessor();
}
