/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
DelayPluginAudioProcessorEditor::DelayPluginAudioProcessorEditor (DelayPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (500, 300);
    
    startTimerHz(30); // visual updates 30 times a second
    
    // Title Label
    titleLabel.setText ("Delay Plugin", juce::dontSendNotification);
    titleLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (titleLabel);
    
    // Gain Label
    gainLabel.setText ("Gain (dB)", juce::dontSendNotification);
    gainLabel.attachToComponent (&gain, false); // true = label goes to the left
    addAndMakeVisible (gainLabel);

    // Time Label
    timeLabel.setText ("Time (s)", juce::dontSendNotification);
    timeLabel.attachToComponent (&time, false);
    addAndMakeVisible (timeLabel);

    
    // these define the parameters of our slider object
    gain.setSliderStyle (juce::Slider::LinearHorizontal);
    gain.setRange (0.0, 1.0, 0.1);
    gain.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 90);
    gain.setPopupDisplayEnabled (true, false, this);
    gain.setTextValueSuffix (" Gain (dB)");
    gain.setValue (0);
    // this function adds the slider to the editor
    addAndMakeVisible (&gain);
    // add the listener to the slider
    gain.addListener (this);
    
    time.setSliderStyle (juce::Slider::LinearHorizontal);
    time.setRange (0.1, 5.0, 0.1);
    time.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 90);
    time.setPopupDisplayEnabled (true, false, this);
    time.setTextValueSuffix (" Time (s)");
    time.setValue (1.0);
    // this function adds the slider to the editor
    addAndMakeVisible (&time);
    // add the listener to the slider
    time.addListener (this);
    
    // Connect to Parameters
    auto parameterTree = audioProcessor.getParameters();
    gainParam = (juce::AudioParameterFloat*)parameterTree.getUnchecked(0);
    timeParam = (juce::AudioParameterFloat*)parameterTree.getUnchecked(1);
    
    // Set the Ranges
    gain.setRange(gainParam->range.start, gainParam->range.end, gainParam->range.interval);
    time.setRange(timeParam->range.start, timeParam->range.end, timeParam->range.interval);

    
    // Start Vals
    gain.setValue(0,juce::NotificationType::dontSendNotification);
    time.setValue(1,juce::NotificationType::dontSendNotification);
    
    // Map changes to parameters
    gain.onValueChange = [this]
    {
        *gainParam = gain.getValue();
    };
    
    time.onValueChange = [this]
    {
        *timeParam = time.getValue();
    };
    
    startTimerHz(30);

}

DelayPluginAudioProcessorEditor::~DelayPluginAudioProcessorEditor()
{
}


//==============================================================================
void DelayPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));

    auto area = getLocalBounds();
    int vizTop = 160; // start below sliders
    int vizHeight = area.getHeight() - vizTop;

    juce::Rectangle<int> vizArea (20, vizTop, area.getWidth() - 40, vizHeight - 20);

    g.setColour (juce::Colours::darkgrey);
    g.fillRect(vizArea);

    auto centerY = vizArea.getCentreY();

    // Circle parameters
    float baseCircleRadius = 20.0f;
    float gainVal = gain.getValue();
    float timeVal = time.getValue();

    // Map time (0.1 to 5.0) -> position in vizArea
    float normalizedTime = juce::jlimit(0.0f, 1.0f, (timeVal - 0.1f) / (5.0f - 0.1f));
    float delayedCircleX = juce::jmap(normalizedTime, (float)vizArea.getX() + 50.0f, (float)vizArea.getRight() - 50.0f);

    // Scale delayed circle size based on gain
    float delayedCircleRadius = baseCircleRadius * gainVal;

    // Draw Original Circle
    g.setColour(juce::Colours::white);
    g.fillEllipse((float)vizArea.getX() + 50.0f - baseCircleRadius, centerY - baseCircleRadius,
                      baseCircleRadius * 2, baseCircleRadius * 2);

    // Draw Delayed Circle
    g.setColour(juce::Colours::aqua);
    g.fillEllipse(delayedCircleX - delayedCircleRadius, centerY - delayedCircleRadius,
                    delayedCircleRadius * 2, delayedCircleRadius * 2);
    //g.drawFittedText ("Gain", 0, 0, getWidth(), 30, juce::Justification::left, 1);
    //g.drawFittedText ("Frequency", 0, 0, getWidth(), 30, juce::Justification::left, 1);


}

void DelayPluginAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    // sets the position and size of the slider with arguments (x, y, width, height)
    titleLabel.setBounds (0, 0, getWidth(), 40); // full width, top 40 pixels
    gain.setBounds (20, 60, getWidth() - 40, 20);
    time.setBounds(20, 120, getWidth() - 40, 20);
}

void DelayPluginAudioProcessorEditor::sliderValueChanged (juce::Slider* slider)
{
    audioProcessor.noteOnVel = gain.getValue();
}
