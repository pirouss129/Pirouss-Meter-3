/*
  ==============================================================================

    slider.h
    Created: 27 Nov 2026 9:57:17pm
    Author:  rousseau-p

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

class PiroussSlider : public juce::Component
{
public:
    juce::Slider slider;
    juce::Label label;

    PiroussSlider(const juce::String& titleText, juce::Colour accentColour = juce::Colour(0xff29b6f6))
    {
        // --- CONFIG SLIDER ---
        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxLeft, false, 55, 18);
        

        slider.setColour(juce::Slider::textBoxTextColourId, accentColour);
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff121212));
        slider.setColour(juce::Slider::rotarySliderFillColourId, accentColour);
        slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff222222));

        // --- CONFIG LABEL ---
        label.setText(titleText, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.0f, juce::Font::bold));
        label.setJustificationType(juce::Justification::centred);
        label.setColour(juce::Label::textColourId, juce::Colours::white);

        addAndMakeVisible(slider);
        addAndMakeVisible(label);
    }

    void resized() override
    {
        auto bounds = getLocalBounds();
        label.setBounds(bounds.removeFromTop(16)); // En-tête réservé pour le titre
        slider.setBounds(bounds);                  // Le reste va au potard
    }
};
