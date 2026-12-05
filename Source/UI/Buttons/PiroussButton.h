/*
  ==============================================================================

    PiroussButton.h
    Created: 28 Nov 2026 4:15:59pm
    Author:  rousseau-p

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class PiroussButton : public juce::Component
{
public:
    juce::TextButton button;

    explicit PiroussButton(const juce::String& text = "Reset")
    {
        button.setButtonText(text);
        addAndMakeVisible(button);
    }

    void resized() override
    {
        button.setBounds(getLocalBounds());
    }
};
