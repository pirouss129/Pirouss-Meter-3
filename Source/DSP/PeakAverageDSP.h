#pragma once

#include <JuceHeader.h>
#include <vector>
#include <algorithm>
#include <cmath>

class PeakAverageDSP
{
public:
    PeakAverageDSP() = default;
    ~PeakAverageDSP() = default;

    void prepare(double sampleRate);
    void reset();
    void processSample(float peakLin);

    // Fenetre, gate et historique
    void setWindowMs(float newWindowMs);
    void setGateThresholdDb(float newThresholdDb);
    void setHistorySize(int numWindows);

    // Balistique des cretes hautes (smoothedMaxDb)
    void setMaxAttackMs(float newAttackMs);
    void setMaxReleaseMs(float newReleaseMs);

    // Balistique des cretes basses (smoothedMinDb)
    void setMinAttackMs(float newAttackMs);
    void setMinReleaseMs(float newReleaseMs);

    float getWindowMs() const noexcept { return windowMs; }
    float getGateThresholdDb() const noexcept { return gateThresholdDb; }

    float getMaxAttackMs() const noexcept { return maxAttackMs; }
    float getMaxReleaseMs() const noexcept { return maxReleaseMs; }
    float getMinAttackMs() const noexcept { return minAttackMs; }
    float getMinReleaseMs() const noexcept { return minReleaseMs; }

    // Moyenne glissante des cretes (en dBFS)
    float getAveragePeakDb() const noexcept { return averagePeakDb; }

    // Dispersion glissante autour de la moyenne (en dB)
    float getCrestSpreadDb() const noexcept { return crestSpreadDb; }

    // Plafond et plancher de cretes lisses (en dBFS)
    float getSmoothedMaxDb() const noexcept { return smoothedMaxDb; }
    float getSmoothedMinDb() const noexcept { return smoothedMinDb; }

private:
    void updateWindowSamples();
    void pushWindowDb(float db);
    void updateSmoothedBounds(float windowDb);
    void recomputeStats();

    double currentSampleRate = 48000.0;
    float windowMs = 100.0f;        // Fenetre par defaut : 100 ms
    float gateThresholdDb = -45.0f; // Seuil par defaut : -45 dBFS

    // Valeurs par defaut coherentes avec le comportement initial
    float maxAttackMs = 80.0f;
    float maxReleaseMs = 1500.0f;
    float minAttackMs = 150.0f;
    float minReleaseMs = 1500.0f;

    int samplesPerWindow = 4800;
    int sampleCounter = 0;
    float currentWindowPeak = 0.0f;

    // Buffer circulaire des dernieres fenetres au-dessus du seuil
    int maxHistoryWindows = 50;
    std::vector<float> historyDb;
    int writeIndex = 0;
    int validCount = 0;

    float averagePeakDb = -100.0f;
    float crestSpreadDb = 0.0f;

    bool hasBoundSample = false;
    float smoothedMaxDb = -100.0f;
    float smoothedMinDb = -100.0f;
};