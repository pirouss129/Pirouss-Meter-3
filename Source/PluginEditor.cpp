/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PiroussMeter3AudioProcessorEditor::PiroussMeter3AudioProcessorEditor (PiroussMeter3AudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
	addAndMakeVisible(titlePlate);
	addAndMakeVisible(peakMeter1);
	addAndMakeVisible(peakMeter2);
	addAndMakeVisible(attack1Slider);
	addAndMakeVisible(release1Slider);
	addAndMakeVisible(hold1Slider);
	addAndMakeVisible(attack2Slider);
	addAndMakeVisible(release2Slider);
	addAndMakeVisible(hold2Slider);
	addAndMakeVisible(averageMeter1);
	addAndMakeVisible(averageMeter2);
	addAndMakeVisible(windowSlider);
	addAndMakeVisible(gateSlider);
	addAndMakeVisible(resetAvgButton);
	addAndMakeVisible(attack3Slider);
	addAndMakeVisible(release3Slider);
	addAndMakeVisible(attack4Slider);
	addAndMakeVisible(release4Slider);

	attack1Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "attack1", attack1Slider.slider);
	release1Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "release1", release1Slider.slider);
	hold1Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "hold1", hold1Slider.slider);

	attack2Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "attack2", attack2Slider.slider);
	release2Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "release2", release2Slider.slider);
	hold2Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "hold2", hold2Slider.slider);

	windowAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "avgWindowMs", windowSlider.slider);
	gateAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "avgGateDb", gateSlider.slider);
	resetAvgButton.button.onClick = [this]()
		{
			audioProcessor.resetPeakAverage();
		};

	attack3Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "avgMaxAttackMs", attack3Slider.slider);
	release3Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "avgMaxReleaseMs", release3Slider.slider);
	attack4Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "avgMinAttackMs", attack4Slider.slider);
	release4Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "avgMinReleaseMs", release4Slider.slider);

    setSize (400, 600);

    startTimerHz(30); // 3. Lancer le timer à 30 images/sec
}

PiroussMeter3AudioProcessorEditor::~PiroussMeter3AudioProcessorEditor()
{
	attack1Attachment.reset();
	release1Attachment.reset();
	hold1Attachment.reset();

	attack2Attachment.reset();
	release2Attachment.reset();
	hold2Attachment.reset();

	windowAttachment.reset();
	gateAttachment.reset();

	attack3Attachment.reset();
	release3Attachment.reset();
	attack4Attachment.reset();
	release4Attachment.reset();
}

//==============================================================================
// --- TIMER CALLBACK ---
//==============================================================================
void PiroussMeter3AudioProcessorEditor::timerCallback()
{
	// Récupération des niveaux PPM depuis le processeur (via le PpmDetector)
	float ppm1L = audioProcessor.ppmDetector.getPpmLeft();
	float ppm1R = audioProcessor.ppmDetector.getPpmRight();
	float ppm2L = audioProcessor.ppmDetector.getQppmLeft();
	float ppm2R = audioProcessor.ppmDetector.getQppmRight();

	peakMeter1.setLevelsDb(ppm1L, ppm1R);
	peakMeter2.setLevelsDb(ppm2L, ppm2R);

	float avgDbL = audioProcessor.peakAverageL.getAveragePeakDb();
	float avgDbR = audioProcessor.peakAverageR.getAveragePeakDb();
	float spreadDbL = audioProcessor.peakAverageL.getCrestSpreadDb();
	float spreadDbR = audioProcessor.peakAverageR.getCrestSpreadDb();
	float smoothedMaxDbL = audioProcessor.peakAverageL.getSmoothedMaxDb();
	float smoothedMinDbL = audioProcessor.peakAverageL.getSmoothedMinDb();
	float smoothedMaxDbR = audioProcessor.peakAverageR.getSmoothedMaxDb();
	float smoothedMinDbR = audioProcessor.peakAverageR.getSmoothedMinDb();

	averageMeter1.setSpreadMode(avgDbL, spreadDbL, avgDbR, spreadDbR);
	averageMeter2.setMinMaxMode(avgDbL, smoothedMinDbL, smoothedMaxDbL, avgDbR, smoothedMinDbR, smoothedMaxDbR );
}

//==============================================================================
void PiroussMeter3AudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (colorBackground);

}

void PiroussMeter3AudioProcessorEditor::resized()
{
	auto pluginBounds = getLocalBounds();

	headerArea = pluginBounds.removeFromTop(40);
	titlePlate.setBounds(headerArea);
	int totalHeight = pluginBounds.getHeight();
	int totalWidth = pluginBounds.getWidth();
	int colWidth = totalWidth / 4;

	// Meter 1
	area1 = pluginBounds.removeFromLeft(colWidth);
	const int col1Height = area1.getHeight();
	peakMeter1.setBounds(area1.removeFromTop(juce::roundToInt(col1Height * 0.70f)));
	attack1SliderArea = area1.removeFromTop(juce::roundToInt(col1Height * 0.10f));
	attack1Slider.setBounds(attack1SliderArea);
	release1SliderArea = area1.removeFromTop(juce::roundToInt(col1Height * 0.10f));
	release1Slider.setBounds(release1SliderArea);
	hold1SliderArea = area1.removeFromTop(juce::roundToInt(col1Height * 0.10f));
	hold1Slider.setBounds(hold1SliderArea);

	// Meter 2
	area2 = pluginBounds.removeFromLeft(colWidth);
	const int col2Height = area2.getHeight();
	peakMeter2.setBounds(area2.removeFromTop(juce::roundToInt(col2Height * 0.70f)));
	attack2SliderArea = area2.removeFromTop(juce::roundToInt(col2Height * 0.10f));
	attack2Slider.setBounds(attack2SliderArea);
	release2SliderArea = area2.removeFromTop(juce::roundToInt(col2Height * 0.10f));
	release2Slider.setBounds(release2SliderArea);
	hold2SliderArea = area2.removeFromTop(juce::roundToInt(col2Height * 0.10f));
	hold2Slider.setBounds(hold2SliderArea);

	// Meter 3
	area3 = pluginBounds.removeFromLeft(colWidth);
	const int col3Height = area3.getHeight();
	averageMeter1.setBounds(area3.removeFromTop(juce::roundToInt(col3Height * 0.70f)));
	windowSliderArea = area3.removeFromTop(juce::roundToInt(col3Height * 0.10f));
	windowSlider.setBounds(windowSliderArea);
	gateSliderArea = area3.removeFromTop(juce::roundToInt(col3Height * 0.10f));
	gateSlider.setBounds(gateSliderArea);
	resetAvgButtonArea = area3.removeFromTop(juce::roundToInt(col3Height * 0.10f));
	resetAvgButton.setBounds(resetAvgButtonArea);

	// Meter 4
	area4 = pluginBounds.removeFromLeft(colWidth);
	const int col4Height = area4.getHeight();
	bargraph4Area = area4.removeFromTop(juce::roundToInt(col4Height * 0.70f));
	averageMeter2.setBounds(bargraph4Area);
	attack3SliderArea = area4.removeFromTop(juce::roundToInt(col4Height * 0.30f / 4));
	attack3Slider.setBounds(attack3SliderArea);
	release3SliderArea = area4.removeFromTop(juce::roundToInt(col4Height * 0.30f / 4));
	release3Slider.setBounds(release3SliderArea);
	attack4SliderArea = area4.removeFromTop(juce::roundToInt(col4Height * 0.30f / 4));
	attack4Slider.setBounds(attack4SliderArea);
	release4SliderArea = area4.removeFromTop(juce::roundToInt(col4Height * 0.30f / 4));
	release4Slider.setBounds(release4SliderArea);
}

