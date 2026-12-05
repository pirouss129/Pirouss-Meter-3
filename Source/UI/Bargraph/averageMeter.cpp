/*
  ==============================================================================

    averageMeter.cpp
    Created: 27 Nov 2026 10:00:35pm
    Author:  rousseau-p

  ==============================================================================
*/

#include "averageMeter.h"
#include <algorithm>

AverageMeter::AverageMeter()
{
    setOpaque(true);
}

void AverageMeter::setSpreadMode(float leftAvgDb, float leftSpreadDb,
    float rightAvgDb, float rightSpreadDb)
{
    const float lHalf = std::max(0.5f, leftSpreadDb * 0.5f);
    const float rHalf = std::max(0.5f, rightSpreadDb * 0.5f);

    setMinMaxMode(leftAvgDb, leftAvgDb - lHalf, leftAvgDb + lHalf,
        rightAvgDb, rightAvgDb - rHalf, rightAvgDb + rHalf);
}

void AverageMeter::setMinMaxMode(float leftAvgDb, float leftMinDb, float leftMaxDb,
    float rightAvgDb, float rightMinDb, float rightMaxDb)
{
    const float lAvg = std::clamp(leftAvgDb, minScaleDb, maxScaleDb);
    const float lMin = std::clamp(leftMinDb, minScaleDb, maxScaleDb);
    const float lMax = std::clamp(leftMaxDb, minScaleDb, maxScaleDb);

    const float rAvg = std::clamp(rightAvgDb, minScaleDb, maxScaleDb);
    const float rMin = std::clamp(rightMinDb, minScaleDb, maxScaleDb);
    const float rMax = std::clamp(rightMaxDb, minScaleDb, maxScaleDb);

    const float finalLeftMin = std::min(lMin, lMax);
    const float finalLeftMax = std::max(lMin, lMax);
    const float finalRightMin = std::min(rMin, rMax);
    const float finalRightMax = std::max(rMin, rMax);

    if (lAvg != currentLeftAvgDb ||
        finalLeftMin != currentLeftMinDb ||
        finalLeftMax != currentLeftMaxDb ||
        rAvg != currentRightAvgDb ||
        finalRightMin != currentRightMinDb ||
        finalRightMax != currentRightMaxDb)
    {
        currentLeftAvgDb = lAvg;
        currentLeftMinDb = finalLeftMin;
        currentLeftMaxDb = finalLeftMax;

        currentRightAvgDb = rAvg;
        currentRightMinDb = finalRightMin;
        currentRightMaxDb = finalRightMax;

        repaint();
    }
}

float AverageMeter::dbToNormalized(float db) const noexcept
{
    if (maxScaleDb <= minScaleDb)
        return 0.0f;

    return std::clamp((db - minScaleDb) / (maxScaleDb - minScaleDb), 0.0f, 1.0f);
}

float AverageMeter::yForDb(float db, juce::Rectangle<float> area) const noexcept
{
    const float norm = dbToNormalized(db);
    return area.getBottom() - norm * area.getHeight();
}

void AverageMeter::resized()
{
    auto bounds = getLocalBounds().toFloat().reduced(8.0f, 10.0f);

    constexpr float labelHeight = 20.0f;
    bounds.removeFromBottom(labelHeight);

    meterVerticalArea = bounds.reduced(0.0f, 4.0f);

    const float totalWidth = bounds.getWidth();
    const float scaleWidth = juce::jlimit(34.0f, 48.0f, totalWidth * 0.24f);
    const float barColumnWidth = std::max(16.0f, (totalWidth - scaleWidth) * 0.5f);
    const float barWidth = juce::jlimit(8.0f, 18.0f, barColumnWidth * 0.42f);

    const float leftColX = bounds.getX();
    const float scaleX = leftColX + barColumnWidth;
    const float rightColX = scaleX + scaleWidth;

    leftMeterBounds = juce::Rectangle<float>(
        leftColX + (barColumnWidth - barWidth) * 0.5f,
        meterVerticalArea.getY(),
        barWidth,
        meterVerticalArea.getHeight()
    );

    scaleBounds = juce::Rectangle<float>(
        scaleX,
        meterVerticalArea.getY(),
        scaleWidth,
        meterVerticalArea.getHeight()
    );

    rightMeterBounds = juce::Rectangle<float>(
        rightColX + (barColumnWidth - barWidth) * 0.5f,
        meterVerticalArea.getY(),
        barWidth,
        meterVerticalArea.getHeight()
    );
}

void AverageMeter::drawChannelRange(juce::Graphics& g,
    juce::Rectangle<float> barRect,
    float avgDb,
    float lowDb,
    float highDb,
    const juce::String& label) const
{
    const float cornerRadius = barRect.getWidth() * 0.5f;

    // Piste de fond sobre
    g.setColour(juce::Colour(0xff1c222b));
    g.fillRoundedRectangle(barRect, cornerRadius);

    // Contour fin
    g.setColour(juce::Colour(0xff2e3744));
    g.drawRoundedRectangle(barRect, cornerRadius, 1.0f);

    if (avgDb > minScaleDb + 0.05f || highDb > minScaleDb + 0.05f)
    {
        const float yTop = yForDb(highDb, barRect);
        const float yBottom = yForDb(lowDb, barRect);
        const float yAvg = yForDb(avgDb, barRect);

        const juce::Colour blueMain(0xff29b6f6);
        const juce::Colour blueDark(0xff0288d1);

        // Barre verticale entre le bas (lowDb) et le haut (highDb)
        const float bandH = std::max(2.0f, yBottom - yTop);
        const auto bandRect = juce::Rectangle<float>(
            barRect.getX() + 1.0f,
            yTop,
            std::max(2.0f, barRect.getWidth() - 2.0f),
            bandH
        );

        g.setColour(blueDark.withAlpha(0.28f));
        g.fillRoundedRectangle(bandRect, 2.0f);

        g.setColour(blueMain.withAlpha(0.55f));
        g.drawRoundedRectangle(bandRect, 2.0f, 1.0f);

        // Trait bleu net sur la moyenne des crêtes
        if (avgDb > minScaleDb + 0.05f)
        {
            g.setColour(blueMain.withAlpha(0.32f));
            g.fillRoundedRectangle(barRect.getX() - 2.0f, yAvg - 3.0f, barRect.getWidth() + 4.0f, 6.0f, 2.0f);

            g.setColour(blueMain);
            g.fillRoundedRectangle(barRect.getX() - 2.0f, yAvg - 1.5f, barRect.getWidth() + 4.0f, 3.0f, 1.5f);
        }
    }

    // Label L / R en bas
    const float labelTop = barRect.getBottom() + 6.0f;
    const juce::Rectangle<float> labelRect(barRect.getCentreX() - 20.0f, labelTop, 40.0f, 18.0f);
    g.setColour(juce::Colour(0xff9aa5b4));
    g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
    g.drawText(label, labelRect, juce::Justification::centred, false);
}

void AverageMeter::drawCenterScale(juce::Graphics& g,
    juce::Rectangle<float> scaleRect,
    juce::Rectangle<float> meterArea) const
{
    constexpr float stepDb = 10.0f;

    g.setFont(juce::FontOptions(11.0f));

    const int startStep = static_cast<int>(std::floor(maxScaleDb / stepDb)) * 10;
    const int endStep = static_cast<int>(std::ceil(minScaleDb / stepDb)) * 10;

    for (int dbInt = startStep; dbInt >= endStep; dbInt -= 10)
    {
        const float dbVal = static_cast<float>(dbInt);
        if (dbVal < minScaleDb - 0.01f || dbVal > maxScaleDb + 0.01f)
            continue;

        const float y = yForDb(dbVal, meterArea);

        g.setColour(juce::Colour(0xff4a5568));
        g.drawHorizontalLine(juce::roundToInt(y), scaleRect.getCentreX() - 3.0f, scaleRect.getCentreX() + 3.0f);

        const juce::String text = (dbInt > 0) ? ("+" + juce::String(dbInt)) : juce::String(dbInt);
        const juce::Rectangle<float> textRect(scaleRect.getX(), y - 7.0f, scaleRect.getWidth(), 14.0f);

        g.setColour(juce::Colour(0xff8a96a6));
        g.drawText(text, textRect, juce::Justification::centred, false);
    }
}

void AverageMeter::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff12161c));

    drawChannelRange(g, leftMeterBounds, currentLeftAvgDb, currentLeftMinDb, currentLeftMaxDb, "L");
    drawCenterScale(g, scaleBounds, meterVerticalArea);
    drawChannelRange(g, rightMeterBounds, currentRightAvgDb, currentRightMinDb, currentRightMaxDb, "R");
}