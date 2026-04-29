/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/


class DelayPluginAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                            private juce::Slider::Listener,
                                            public juce::Timer
{
public:
    DelayPluginAudioProcessorEditor (DelayPluginAudioProcessor&);
    ~DelayPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
    void timerCallback() override
    {
        repaint();
    }

private:
    void sliderValueChanged (juce::Slider* slider) override;
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    
    // Declaring GUI Components
    DelayPluginAudioProcessor& audioProcessor;
    juce::Slider gain;
    juce::Slider time;
    
    juce::Label titleLabel;
    juce::Label gainLabel;
    juce::Label timeLabel;
    
    // Declaring Audio Processing Parameters
    juce::AudioParameterFloat* gainParam;
    juce::AudioParameterFloat* timeParam;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DelayPluginAudioProcessorEditor)
};
