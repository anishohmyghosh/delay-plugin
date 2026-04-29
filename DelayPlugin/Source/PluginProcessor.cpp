/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
DelayPluginAudioProcessor::DelayPluginAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                    )
#endif
{
    gainParam = new juce::AudioParameterFloat(juce::ParameterID("1",1), "Gain", 0.0f, 1.0f, 0);
    timeParam = new juce::AudioParameterFloat(juce::ParameterID("2",2), "Time", 0.1f, 5.0f, 1.0);
    
    addParameter(gainParam);
    addParameter(timeParam);
    
    //set curr vals
    currGain = *gainParam;
    currTime = *timeParam;
}

DelayPluginAudioProcessor::~DelayPluginAudioProcessor()
{
}

//==============================================================================
const juce::String DelayPluginAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool DelayPluginAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool DelayPluginAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool DelayPluginAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double DelayPluginAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DelayPluginAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int DelayPluginAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DelayPluginAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String DelayPluginAudioProcessor::getProgramName (int index)
{
    return {};
}

void DelayPluginAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void DelayPluginAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    
    const int numChannels = getTotalNumInputChannels();

    // Set delay buffer size based on desired delay time
    delayBufferSamples = static_cast<int>(currTime * sampleRate);
    delayBuffer.setSize(numChannels, delayBufferSamples);
    delayBuffer.clear();
    delayWritePosition.resize(numChannels, 0);
}

void DelayPluginAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool DelayPluginAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void DelayPluginAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto numInputChannels  = getTotalNumInputChannels();
    //auto numOutputChannels = getTotalNumOutputChannels();

    currGain = *gainParam;
    currTime = *timeParam;
    
    if (currGain != *gainParam || currTime != *timeParam){
        currGain = *gainParam;
        currTime = *timeParam;
    }
    
    if (delayBufferSamples != currTime * getSampleRate()){
        updateBuffer();
    }
    
    for (int channel = 0; channel < numInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer(channel);

        for (int n = 0; n < buffer.getNumSamples(); ++n)
        {
            // define read pointer within circular buffer
            int readPtr = delayWritePosition[channel] - delayBufferSamples;
            if(readPtr < 0) {
                readPtr += delayBufferSamples;
            }

            float delayedSample = delayBuffer.getSample(channel, readPtr);

            // set input sample
            float inputSample = channelData[n];
            
            // calculate output with delay
            channelData[n] = inputSample + delayedSample * currGain;

            // Store the new sample into the delay buffer
            delayBuffer.setSample(channel, delayWritePosition[channel], inputSample);

            // update write pointer
            delayWritePosition[channel] = (delayWritePosition[channel] + 1) % delayBufferSamples;
            
        }

        
    }
    
    
}

//==============================================================================
bool DelayPluginAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* DelayPluginAudioProcessor::createEditor()
{
    return new DelayPluginAudioProcessorEditor (*this);
}

//==============================================================================
void DelayPluginAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void DelayPluginAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DelayPluginAudioProcessor();
}

void DelayPluginAudioProcessor::updateBuffer(){
    const int numChannels = getTotalNumInputChannels();
    int newDelayBufferSamples = static_cast<int>(currTime * getSampleRate());

    // same code from prepare to play repeated
    if (newDelayBufferSamples != delayBufferSamples)
    {
        delayBufferSamples = newDelayBufferSamples;
        delayBuffer.setSize(numChannels, delayBufferSamples);
        delayBuffer.clear();
        delayWritePosition.resize(numChannels, 0);
    }
}
