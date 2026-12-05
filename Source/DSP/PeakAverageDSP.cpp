/*
  ==============================================================================

    averagePeakDSP.cpp
    Created: 27 Nov 2026 10:02:16pm
    Author:  rousseau-p

  ==============================================================================
*/

#include "PeakAverageDSP.h"

void PeakAverageDSP::prepare(double sampleRate)
{
    currentSampleRate = (sampleRate > 0.0) ? sampleRate : 48000.0;
    updateWindowSamples();
    historyDb.assign(static_cast<size_t>(std::max(1, maxHistoryWindows)), -100.0f);
    reset();
}

void PeakAverageDSP::reset()
{
    sampleCounter = 0;
    currentWindowPeak = 0.0f;
    writeIndex = 0;
    validCount = 0;
    averagePeakDb = -100.0f;
    crestSpreadDb = 0.0f;
    hasBoundSample = false;
    smoothedMaxDb = -100.0f;
    smoothedMinDb = -100.0f;
}

void PeakAverageDSP::setWindowMs(float newWindowMs)
{
    windowMs = std::clamp(newWindowMs, 10.0f, 2000.0f);
    updateWindowSamples();

    if (sampleCounter >= samplesPerWindow)
    {
        sampleCounter = 0;
        currentWindowPeak = 0.0f;
    }
}

void PeakAverageDSP::setGateThresholdDb(float newThresholdDb)
{
    gateThresholdDb = std::clamp(newThresholdDb, -100.0f, 0.0f);
}

void PeakAverageDSP::setHistorySize(int numWindows)
{
    maxHistoryWindows = std::clamp(numWindows, 5, 500);
    historyDb.assign(static_cast<size_t>(maxHistoryWindows), -100.0f);
    reset();
}

void PeakAverageDSP::setMaxAttackMs(float newAttackMs)
{
    maxAttackMs = std::clamp(newAttackMs, 5.0f, 2000.0f);
}

void PeakAverageDSP::setMaxReleaseMs(float newReleaseMs)
{
    maxReleaseMs = std::clamp(newReleaseMs, 20.0f, 8000.0f);
}

void PeakAverageDSP::setMinAttackMs(float newAttackMs)
{
    minAttackMs = std::clamp(newAttackMs, 5.0f, 2000.0f);
}

void PeakAverageDSP::setMinReleaseMs(float newReleaseMs)
{
    minReleaseMs = std::clamp(newReleaseMs, 20.0f, 8000.0f);
}

void PeakAverageDSP::updateWindowSamples()
{
    const double seconds = static_cast<double>(windowMs) * 0.001;
    samplesPerWindow = std::max(1, juce::roundToInt(currentSampleRate * seconds));
}

void PeakAverageDSP::pushWindowDb(float db)
{
    historyDb[static_cast<size_t>(writeIndex)] = db;
    writeIndex = (writeIndex + 1) % maxHistoryWindows;

    if (validCount < maxHistoryWindows)
        ++validCount;

    updateSmoothedBounds(db);
    recomputeStats();
}

void PeakAverageDSP::updateSmoothedBounds(float windowDb)
{
    if (!hasBoundSample)
    {
        smoothedMaxDb = windowDb;
        smoothedMinDb = windowDb;
        hasBoundSample = true;
        return;
    }

    const double dtSec = std::max(0.001, static_cast<double>(samplesPerWindow) / currentSampleRate);

    auto coeffFromMs = [dtSec](float ms) noexcept -> float
        {
            const double tauSec = std::max(0.001, static_cast<double>(ms) * 0.001);
            return 1.0f - static_cast<float>(std::exp(-dtSec / tauSec));
        };

    // Plafond max : monte selon maxAttackMs, redescend selon maxReleaseMs
    const float maxAlpha = (windowDb > smoothedMaxDb)
        ? coeffFromMs(maxAttackMs)
        : coeffFromMs(maxReleaseMs);
    smoothedMaxDb += maxAlpha * (windowDb - smoothedMaxDb);

    // Plancher min : descend selon minAttackMs, remonte selon minReleaseMs
    const float minAlpha = (windowDb < smoothedMinDb)
        ? coeffFromMs(minAttackMs)
        : coeffFromMs(minReleaseMs);
    smoothedMinDb += minAlpha * (windowDb - smoothedMinDb);

    // Garde toujours le plancher sous ou egal au plafond
    if (smoothedMinDb > smoothedMaxDb)
        smoothedMinDb = smoothedMaxDb;
}

void PeakAverageDSP::recomputeStats()
{
    if (validCount <= 0)
    {
        averagePeakDb = -100.0f;
        crestSpreadDb = 0.0f;
        return;
    }

    double sum = 0.0;
    for (int i = 0; i < validCount; ++i)
        sum += static_cast<double>(historyDb[static_cast<size_t>(i)]);

    const float mean = static_cast<float>(sum / static_cast<double>(validCount));

    double devSum = 0.0;
    for (int i = 0; i < validCount; ++i)
        devSum += std::abs(static_cast<double>(historyDb[static_cast<size_t>(i)]) - static_cast<double>(mean));

    const float meanAbsDev = static_cast<float>(devSum / static_cast<double>(validCount));

    averagePeakDb = mean;
    crestSpreadDb = std::clamp(meanAbsDev * 2.0f, 0.5f, 24.0f);
}

void PeakAverageDSP::processSample(float peakLin)
{
    currentWindowPeak = std::max(currentWindowPeak, peakLin);

    if (++sampleCounter >= samplesPerWindow)
    {
        const float windowDb = juce::Decibels::gainToDecibels(currentWindowPeak, -100.0f);

        if (windowDb > gateThresholdDb)
            pushWindowDb(windowDb);

        sampleCounter = 0;
        currentWindowPeak = 0.0f;
    }
}