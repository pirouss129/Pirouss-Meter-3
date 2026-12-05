/*
  ==============================================================================

    peakMeter.h
    Created: 27 Nov 2026 9:59:10pm
    Author:  rousseau-p

  ==============================================================================
*/

#pragma once

#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <cmath>

class PeakMeter : public juce::Component
{
public:
    static constexpr float minDb = -50.0f;
    static constexpr float maxDb = 0.0f;

    PeakMeter();
    ~PeakMeter() override = default;

    // Recoit directement les niveaux deja lisses en dB depuis PpmDetector
    void setLevelsDb(float leftDb, float rightDb);

    // Couleurs selon le niveau en dB
    static juce::Colour colourForDb(float db);

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    float dbToNormalized(float db) const noexcept;
    float yForDb(float db, juce::Rectangle<float> meterArea) const noexcept;

    void drawChannelMeter(juce::Graphics& g,
        juce::Rectangle<float> barRect,
        float currentDb,
        const juce::String& label) const;

    void drawCenterScale(juce::Graphics& g,
        juce::Rectangle<float> scaleRect,
        juce::Rectangle<float> meterArea) const;

    float currentLeftDb = minDb;
    float currentRightDb = minDb;

    juce::Rectangle<float> leftMeterBounds;
    juce::Rectangle<float> rightMeterBounds;
    juce::Rectangle<float> scaleBounds;
    juce::Rectangle<float> meterVerticalArea;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PeakMeter)
};