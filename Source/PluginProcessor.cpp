/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PiroussMeter3AudioProcessor::PiroussMeter3AudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#else
    :
#endif
apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    apvts.addParameterListener("attack1", this);
    apvts.addParameterListener("release1", this);
    apvts.addParameterListener("hold1", this);

    apvts.addParameterListener("attack2", this);
    apvts.addParameterListener("release2", this);
    apvts.addParameterListener("hold2", this);

	apvts.addParameterListener("avgWindowMs", this);
	apvts.addParameterListener("avgGateDb", this);

	apvts.addParameterListener("avgMaxAttackMs", this);
	apvts.addParameterListener("avgMaxReleaseMs", this);
	apvts.addParameterListener("avgMinAttackMs", this);
	apvts.addParameterListener("avgMinReleaseMs", this);
	syncDetectorParameters();
}

PiroussMeter3AudioProcessor::~PiroussMeter3AudioProcessor()
{
    apvts.removeParameterListener("attack1", this);
    apvts.removeParameterListener("release1", this);
    apvts.removeParameterListener("hold1", this);

    apvts.removeParameterListener("attack2", this);
    apvts.removeParameterListener("release2", this);
    apvts.removeParameterListener("hold2", this);

	apvts.removeParameterListener("avgWindowMs", this);
	apvts.removeParameterListener("avgGateDb", this);

	apvts.removeParameterListener("avgMaxAttackMs", this);
	apvts.removeParameterListener("avgMaxReleaseMs", this);
	apvts.removeParameterListener("avgMinAttackMs", this);
	apvts.removeParameterListener("avgMinReleaseMs", this);
}

juce::AudioProcessorValueTreeState::ParameterLayout PiroussMeter3AudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // --- Meter 1 ---
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "attack1", 1 },
        "attack1",
        juce::NormalisableRange<float>(0.0f, 600.0f, 0.1f, 0.5f),
        0.0f,
        "ms"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "release1", 1 },
        "release1",
        juce::NormalisableRange<float>(0.1f, 5.0f, 0.01f, 0.5f),
        0.7f,
        "s"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "hold1", 1 },
        "hold1",
        juce::NormalisableRange<float>(0.0f, 2000.0f, 1.0f, 0.5f),
        0.0f,
        "ms"));

    // --- Meter 2 ---
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "attack2", 1 },
        "attack2",
        juce::NormalisableRange<float>(0.0f, 600.0f, 0.1f, 0.5f),
        5.0f,
        "ms"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "release2", 1 },
        "release2",
        juce::NormalisableRange<float>(0.1f, 5.0f, 0.01f, 0.5f),
        1.5f,
        "s"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "hold2", 1 },
        "hold2",
        juce::NormalisableRange<float>(0.0f, 2000.0f, 1.0f, 0.5f),
        0.0f,
        "ms"));

	// --- Meter 3 ---

	params.push_back(std::make_unique<juce::AudioParameterFloat>(
		juce::ParameterID{ "avgWindowMs", 1 },
		"avgWindowMs",
		juce::NormalisableRange<float>(10.0f, 2000.0f, 1.0f, 0.5f),
		100.0f,
		"ms"));

	params.push_back(std::make_unique<juce::AudioParameterFloat>(
		juce::ParameterID{ "avgGateDb", 1 },
		"avgGateDb",
		juce::NormalisableRange<float>(-100.0f, 0.0f, 1.0f, 0.5f),
		-30.0f,
		"dB"));

    // --- Meter 4 ---
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "avgMaxAttackMs", 1 },
        "avgMaxAttackMs",
        juce::NormalisableRange<float>(0.0f, 600.0f, 0.1f, 0.5f),
        5.0f,
        "ms"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "avgMaxReleaseMs", 1 },
        "avgMaxReleaseMs",
        juce::NormalisableRange<float>(20.0f, 8000.0f, 1.0f, 0.5f),
        1500.0f,
        "ms"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "avgMinAttackMs", 1 },
        "avgMinAttackMs",
        juce::NormalisableRange<float>(0.0f, 600.0f, 0.1f, 0.5f),
        5.0f,
        "ms"));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "avgMinReleaseMs", 1 },
        "avgMinReleaseMs",
        juce::NormalisableRange<float>(20.0f, 8000.0f, 1.0f, 0.5f),
        1500.0f,
        "ms"));

    return { params.begin(), params.end() };
}

void PiroussMeter3AudioProcessor::syncDetectorParameters()
{
    const float attackPpmMs = apvts.getRawParameterValue("attack1")->load();
    const float releasePpmSec = apvts.getRawParameterValue("release1")->load();
    const float holdPpmMs    = apvts.getRawParameterValue("hold1")->load();

    const float attackQppmMs = apvts.getRawParameterValue("attack2")->load();
    const float releaseQppmSec = apvts.getRawParameterValue("release2")->load();
    const float holdQppmMs = apvts.getRawParameterValue("hold2")->load();

	const float windowMs = apvts.getRawParameterValue("avgWindowMs")->load();
	const float gateDb = apvts.getRawParameterValue("avgGateDb")->load();

	const float avgMaxAttackMs = apvts.getRawParameterValue("avgMaxAttackMs")->load();
	const float avgMaxReleaseMs = apvts.getRawParameterValue("avgMaxReleaseMs")->load();
	const float avgMinAttackMs = apvts.getRawParameterValue("avgMinAttackMs")->load();
	const float avgMinReleaseMs = apvts.getRawParameterValue("avgMinReleaseMs")->load();

    ppmDetector.updateParameters(attackPpmMs, releasePpmSec, holdPpmMs,
        attackQppmMs, releaseQppmSec, holdQppmMs);

	peakAverageL.setWindowMs(windowMs);
	peakAverageR.setWindowMs(windowMs);
	peakAverageL.setGateThresholdDb(gateDb);
	peakAverageR.setGateThresholdDb(gateDb);
	peakAverageL.setMaxAttackMs(avgMaxAttackMs);
	peakAverageR.setMaxAttackMs(avgMaxAttackMs);
	peakAverageL.setMaxReleaseMs(avgMaxReleaseMs);
	peakAverageR.setMaxReleaseMs(avgMaxReleaseMs);
	peakAverageL.setMinAttackMs(avgMinAttackMs);
	peakAverageR.setMinAttackMs(avgMinAttackMs);
	peakAverageL.setMinReleaseMs(avgMinReleaseMs);
	peakAverageR.setMinReleaseMs(avgMinReleaseMs);
}

void PiroussMeter3AudioProcessor::parameterChanged(const juce::String&, float)
{
    syncDetectorParameters();
}

//==============================================================================
const juce::String PiroussMeter3AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PiroussMeter3AudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool PiroussMeter3AudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool PiroussMeter3AudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double PiroussMeter3AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PiroussMeter3AudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int PiroussMeter3AudioProcessor::getCurrentProgram()
{
    return 0;
}

void PiroussMeter3AudioProcessor::setCurrentProgram (int index)
{
}

const juce::String PiroussMeter3AudioProcessor::getProgramName (int index)
{
    return {};
}

void PiroussMeter3AudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
// --- PREPARE TO PLAY ---
//==============================================================================
void PiroussMeter3AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);

    ppmDetector.prepare(sampleRate);
    peakAverageL.prepare(sampleRate);
    peakAverageR.prepare(sampleRate);

    const float windowMs = apvts.getRawParameterValue("avgWindowMs")->load();
    const float gateDb = apvts.getRawParameterValue("avgGateDb")->load();

    peakAverageL.setWindowMs(windowMs);
    peakAverageR.setWindowMs(windowMs);
    peakAverageL.setGateThresholdDb(gateDb);
    peakAverageR.setGateThresholdDb(gateDb);

	peakAverageL.setMaxAttackMs(apvts.getRawParameterValue("avgMaxAttackMs")->load());
	peakAverageR.setMaxAttackMs(apvts.getRawParameterValue("avgMaxAttackMs")->load());
	peakAverageL.setMaxReleaseMs(apvts.getRawParameterValue("avgMaxReleaseMs")->load());
	peakAverageR.setMaxReleaseMs(apvts.getRawParameterValue("avgMaxReleaseMs")->load());
	peakAverageL.setMinAttackMs(apvts.getRawParameterValue("avgMinAttackMs")->load());
	peakAverageR.setMinAttackMs(apvts.getRawParameterValue("avgMinAttackMs")->load());
	peakAverageL.setMinReleaseMs(apvts.getRawParameterValue("avgMinReleaseMs")->load());
	peakAverageR.setMinReleaseMs(apvts.getRawParameterValue("avgMinReleaseMs")->load());

    



    syncDetectorParameters();
}

//==============================================================================
// --- RELEASE RESOURCES ---
//==============================================================================
void PiroussMeter3AudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool PiroussMeter3AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

//==============================================================================
// --- PROCESS BLOCK ---
//==============================================================================
void PiroussMeter3AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    const int totalNumInputChannels = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, numSamples);

    if (totalNumInputChannels <= 0 || numSamples <= 0)
        return;

    // Mise a jour des parametres du PeakAverageDSP si modifies
    const float windowMs = apvts.getRawParameterValue("avgWindowMs")->load();
    const float gateDb = apvts.getRawParameterValue("avgGateDb")->load();

    

    // Detecteur PPM existant (sur le bloc complet)
    ppmDetector.processBlock(buffer);

    // Detecteur Peak Average L & R (echantillon par echantillon)
    auto* dataL = buffer.getReadPointer(0);
    auto* dataR = (totalNumInputChannels > 1) ? buffer.getReadPointer(1) : dataL;

    for (int i = 0; i < numSamples; ++i)
    {
        peakAverageL.processSample(std::abs(dataL[i]));
        peakAverageR.processSample(std::abs(dataR[i]));
    }
}

//==============================================================================
bool PiroussMeter3AudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* PiroussMeter3AudioProcessor::createEditor()
{
    return new PiroussMeter3AudioProcessorEditor (*this);
}

//==============================================================================
// --- GET & SET STATE ---
//==============================================================================
void PiroussMeter3AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto* editor = dynamic_cast<PiroussMeter3AudioProcessorEditor*>(getActiveEditor()))
    {
        apvts.state.setProperty("editorWidth", editor->getWidth(), nullptr);
        apvts.state.setProperty("editorHeight", editor->getHeight(), nullptr);
    }
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void PiroussMeter3AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState.get() != nullptr)
    {
        if (xmlState->hasTagName(apvts.state.getType()))
        {
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
        }
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PiroussMeter3AudioProcessor();
}
