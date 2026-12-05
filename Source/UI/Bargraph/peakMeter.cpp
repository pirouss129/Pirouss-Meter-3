/*
  ==============================================================================

    peakMeter.cpp
    Created: 27 Nov 2026 9:59:25pm
    Author:  rousseau-p

  ==============================================================================
*/

#include "PeakMeter.h"
#include "PeakMeter.h"
#include <algorithm>

PeakMeter::PeakMeter()
{
    setOpaque(true);
}

void PeakMeter::setLevelsDb(float leftDb, float rightDb)
{
    currentLeftDb = std::clamp(leftDb, minDb, maxDb);
    currentRightDb = std::clamp(rightDb, minDb, maxDb);
    repaint();
}

juce::Colour PeakMeter::colourForDb(float db)
{
    if (db >= -5.0f)  return juce::Colour(0xffff1744); // Rouge (0 a -5 dB)
    if (db >= -9.0f)  return juce::Colour(0xffff9100); // Orange (-5 a -9 dB)
    if (db >= -18.0f) return juce::Colour(0xffffea00); // Jaune (-9 a -18 dB)
    return juce::Colour(0xff00e676);                  // Vert (en-dessous de -18 dB)
}

float PeakMeter::dbToNormalized(float db) const noexcept
{
    if (maxDb <= minDb)
        return 0.0f;

    return std::clamp((db - minDb) / (maxDb - minDb), 0.0f, 1.0f);
}

float PeakMeter::yForDb(float db, juce::Rectangle<float> area) const noexcept
{
    const float norm = dbToNormalized(db);
    return area.getBottom() - norm * area.getHeight();
}

void PeakMeter::resized()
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

void PeakMeter::drawChannelMeter(juce::Graphics& g,
    juce::Rectangle<float> barRect,
    float currentDb,
    const juce::String& label) const
{
    const float cornerRadius = barRect.getWidth() * 0.5f;

    // Piste de fond sobre
    g.setColour(juce::Colour(0xff1c222b));
    g.fillRoundedRectangle(barRect, cornerRadius);

    // Remplissage segmente par zones de couleur
    if (currentDb > minDb)
    {
        struct Zone { float low; float high; };
        const Zone zones[] = {
            { minDb,  -18.0f },
            { -18.0f, -9.0f },
            { -9.0f,  -5.0f },
            { -5.0f,  maxDb }
        };

        for (const auto& z : zones)
        {
            if (z.high <= minDb || z.low >= maxDb || z.high <= z.low)
                continue;

            const float segBottomDb = std::max(z.low, minDb);
            const float segTopDb = std::min(z.high, currentDb);

            if (segTopDb > segBottomDb)
            {
                const float yTop = yForDb(segTopDb, barRect);
                const float yBottom = yForDb(segBottomDb, barRect);
                const float h = std::max(1.0f, yBottom - yTop);

                g.setColour(colourForDb(segTopDb - 0.001f));
                g.fillRect(barRect.getX(), yTop, barRect.getWidth(), h);
            }
        }
    }

    // Contour fin
    g.setColour(juce::Colour(0xff2e3744));
    g.drawRoundedRectangle(barRect, cornerRadius, 1.0f);

    // Label L / R en bas
    const float labelTop = barRect.getBottom() + 6.0f;
    const juce::Rectangle<float> labelRect(barRect.getCentreX() - 20.0f, labelTop, 40.0f, 18.0f);
    g.setColour(juce::Colour(0xff9aa5b4));
    g.setFont(juce::Font(12.0f, juce::Font::bold));
    g.drawText(label, labelRect, juce::Justification::centred, false);
}

void PeakMeter::drawCenterScale(juce::Graphics& g,
    juce::Rectangle<float> scaleRect,
    juce::Rectangle<float> meterArea) const
{
    constexpr float stepDb = 10.0f;

    g.setFont(juce::Font(11.0f, juce::Font::plain));

    const int startStep = static_cast<int>(std::floor(maxDb / stepDb)) * 10;
    const int endStep = static_cast<int>(std::ceil(minDb / stepDb)) * 10;

    for (int dbInt = startStep; dbInt >= endStep; dbInt -= 10)
    {
        const float dbVal = static_cast<float>(dbInt);
        if (dbVal < minDb - 0.01f || dbVal > maxDb + 0.01f)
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

void PeakMeter::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff12161c));

    drawChannelMeter(g, leftMeterBounds, currentLeftDb, "L");
    drawCenterScale(g, scaleBounds, meterVerticalArea);
    drawChannelMeter(g, rightMeterBounds, currentRightDb, "R");
}