/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TutorialPluginAudioProcessorEditor::TutorialPluginAudioProcessorEditor (TutorialPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (200, 200);
    //Our custom size

    //defining parameters of our slider object
    midiVolume.setSliderStyle(juce::Slider::LinearBarVertical);
    midiVolume.setRange(0.0, 127.0, 1.0);
    midiVolume.setTextBoxStyle(juce::Slider::NoTextBox, false, 90, 0);
    midiVolume.setPopupDisplayEnabled(true, false, this);
    midiVolume.setTextValueSuffix(" Volume");
    midiVolume.setValue(1.0);
    // this adds slider to editor
    addAndMakeVisible(&midiVolume);

    // add the listener slider
    midiVolume.addListener(this);

}

TutorialPluginAudioProcessorEditor::~TutorialPluginAudioProcessorEditor()
{
}

//==============================================================================
void TutorialPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    // fill whole plugin white
    g.fillAll(juce::Colours::white);
    //set drawing colour to black
    g.setColour (juce::Colours::black);
    //font size
    g.setFont (15.0f);
    // drawFittedText (const String &text, int x, int y, int width, int height, Justification justificationFlags
    g.drawFittedText("Midi Volume", 0, 0, getWidth(), 30, juce::Justification::centred, 1);
}

void TutorialPluginAudioProcessorEditor::resized()
{
    // sets position and size of slider with arguments (x, y, w, h)
    midiVolume.setBounds(40, 30, 20, getHeight() - 60);

    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}

void TutorialPluginAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{
    audioProcessor.noteOnVel = midiVolume.getValue();
}
