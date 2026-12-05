/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "UI/header/PiroussHeader.h"
#include "UI/Bargraph/peakMeter.h"
#include "UI/Buttons/PiroussSlider.h"
#include "UI/Bargraph/averageMeter.h"
#include "UI/Buttons/PiroussButton.h"

//==============================================================================
/**
*/
class PiroussMeter3AudioProcessorEditor : public juce::AudioProcessorEditor,
	public juce::Timer
    //public juce::AudioProcessorValueTreeState::Listener
{
public:
    PiroussMeter3AudioProcessorEditor (PiroussMeter3AudioProcessor&);
    ~PiroussMeter3AudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
	void timerCallback() override;
    void resized() override;

    

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    PiroussMeter3AudioProcessor& audioProcessor;

    //==============================================================================
    // Déclarations

    // Titre et couleurs de base
    const juce::String pluginTitle = "Pirouss Meter 3";
    const juce::String pluginVersion = JucePlugin_VersionString; // utiliser dans le clic droit
    //const juce::Colour colorTitle = juce::Colour(0xffc8a86b); // Neve/Studer style
    const juce::Colour colorTitle = juce::Colour(0xff29b6f6); // 

    // Couleur de fond du plugin
    const juce::Colour colorBackground = juce::Colour(0xff2a2a2a);
    //const juce::Colour colorBackground = juce::Colours::ghostwhite;

    //==============================================================================
    // AREAS DE L'INTERFACE
    // Zone de l'en-tête
    juce::Rectangle<int> headerArea;

	// Zone du bargraph 1
	juce::Rectangle<int> area1;
	juce::Rectangle<int> bargraph1Area;
    juce::Rectangle<int> attack1SliderArea;
    juce::Rectangle<int> release1SliderArea;
    juce::Rectangle<int> hold1SliderArea;

    // Zone du bargraph 2
    juce::Rectangle<int> area2;
    juce::Rectangle<int> bargraph2Area;
    juce::Rectangle<int> attack2SliderArea;
    juce::Rectangle<int> release2SliderArea;
    juce::Rectangle<int> hold2SliderArea;

	// Zone du bargraph 3
	juce::Rectangle <int> area3;
    juce::Rectangle <int> bargraph3Area;
    juce::Rectangle <int> windowSliderArea;
    juce::Rectangle <int> gateSliderArea;
	juce::Rectangle <int> resetAvgButtonArea;

	// Zone du bargraph 4
    juce::Rectangle <int> area4;
    juce::Rectangle <int> bargraph4Area;
	juce::Rectangle <int> attack3SliderArea;
	juce::Rectangle <int> release3SliderArea;
	juce::Rectangle <int> attack4SliderArea;
	juce::Rectangle <int> release4SliderArea;


    //=============================================================================
    // INSTANCES DES COMPOSANTS

    // Instance de l'en-tête du plugin
    PiroussHeader titlePlate{ pluginTitle, pluginVersion, colorTitle };

	// Instances des bargraphs
	PeakMeter peakMeter1;
	PeakMeter peakMeter2;
	AverageMeter averageMeter1;
	AverageMeter averageMeter2;

	// Instances des potards
	PiroussSlider attack1Slider{ "Attack", colorTitle };
	PiroussSlider release1Slider{ "Release", colorTitle };
	PiroussSlider hold1Slider{ "Hold", colorTitle };

	PiroussSlider attack2Slider{ "Attack", colorTitle };
	PiroussSlider release2Slider{ "Release", colorTitle };
	PiroussSlider hold2Slider{ "Hold", colorTitle };

	PiroussSlider windowSlider{ "Window", colorTitle };
	PiroussSlider gateSlider{ "Gate", colorTitle };
	PiroussButton resetAvgButton{ "Reset Avg" };

	PiroussSlider attack3Slider{ "Attack High", colorTitle };
	PiroussSlider release3Slider{ "Release High", colorTitle };
	PiroussSlider attack4Slider{ "Attack Low", colorTitle };
	PiroussSlider release4Slider{ "Release Low", colorTitle };

    //=============================================================================
    // ATTACHMENTS APVTS
    //=============================================================================
    // ATTACHMENTS APVTS
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attack1Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> release1Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> hold1Attachment;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attack2Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> release2Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> hold2Attachment;

	std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> windowAttachment;
	std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gateAttachment;

	std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attack3Attachment;
	std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> release3Attachment;
	std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attack4Attachment;
	std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> release4Attachment;

    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PiroussMeter3AudioProcessorEditor)
};
