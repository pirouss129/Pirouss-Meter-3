/*
  ==============================================================================

    averageMeter.h
    Created: 27 Nov 2026 10:00:10pm
    Author:  rousseau-p

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <cmath>

class AverageMeter : public juce::Component
{
public:
    static constexpr float minScaleDb = -50.0f;
    static constexpr float maxScaleDb = 0.0f;

    AverageMeter();
    ~AverageMeter() override = default;

    // Mode dispersion statistique (centré sur avgDb avec ± spreadDb * 0.5f)
    void setSpreadMode(float leftAvgDb, float leftSpreadDb,
        float rightAvgDb, float rightSpreadDb);

    // Mode plage min/max lissés (avec repère de moyenne)
    void setMinMaxMode(float leftAvgDb, float leftMinDb, float leftMaxDb,
        float rightAvgDb, float rightMinDb, float rightMaxDb);

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    float dbToNormalized(float db) const noexcept;
    float yForDb(float db, juce::Rectangle<float> meterArea) const noexcept;

    void drawChannelRange(juce::Graphics& g,
        juce::Rectangle<float> barRect,
        float avgDb,
        float lowDb,
        float highDb,
        const juce::String& label) const;

    void drawCenterScale(juce::Graphics& g,
        juce::Rectangle<float> scaleRect,
        juce::Rectangle<float> meterArea) const;

    float currentLeftAvgDb = minScaleDb;
    float currentLeftMinDb = minScaleDb;
    float currentLeftMaxDb = minScaleDb;

    float currentRightAvgDb = minScaleDb;
    float currentRightMinDb = minScaleDb;
    float currentRightMaxDb = minScaleDb;

    juce::Rectangle<float> leftMeterBounds;
    juce::Rectangle<float> rightMeterBounds;
    juce::Rectangle<float> scaleBounds;
    juce::Rectangle<float> meterVerticalArea;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AverageMeter)
};