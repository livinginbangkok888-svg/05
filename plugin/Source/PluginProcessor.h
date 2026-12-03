#pragma once
#include <atomic>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include "engine/MgEngine.h"

// Un sample cargado, ya remuestreado a la frecuencia del proyecto.
struct MGSample { std::vector<float> l, r; juce::String name, path; juce::Array<juce::var> overview; };

// N00000 V.59: el mismo motor que la web (4 líneas: sinte, líneas 2 y 3, y la línea de FX de batería), MIDI, tempo del anfitrión y salidas separadas.
class N0Processor : public juce::AudioProcessor, private juce::Timer
{
public:
    static constexpr int NAUX = 15;   // OUT 2..16
    N0Processor();
    ~N0Processor() override;
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "N00000 V.59"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 20.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // --- interfaz (hilo de mensajes)
    void setParamFromUI (int index, double value);
    void applyMsg (const juce::String& json);
    void storeExtras (const juce::String& json);
    juce::var stateForUI();
    juce::var loadSample (int slot, const juce::File& file, int ln = 0);
    void unloadSample (int slot, int ln = 0);
    juce::var sampleData (int slot, int ln = 0);
    juce::var loadSampleData (int slot, const juce::String& name, const juce::String& b64, int ln = 0);
    bool readTelemetry (std::vector<float>& dest, std::vector<float>& meters);
    double paramValue (int index) const { return params[index]->get(); }
    juce::var busInfo();

private:
    using Fn = std::function<void()>;
    void push (Fn f);
    void timerCallback() override;
    void replayExtras();
    void applyParsed (const mg::Json& m);
    mg::Engine* line (int i);   // crea la línea si no existe (solo desde el hilo de audio)
    void renderChunk (float* L, float* R, int off, int n, juce::AudioBuffer<float>& buf);

    juce::AudioParameterFloat* params[mg::NP] {};
    std::unique_ptr<mg::Engine> E[4];
    int nl = 1, sel = 0; bool e3Used = false; double lineP[3][mg::NP] {}; int dout[8] {}; double dh = 0;
    std::vector<float> X16[16], tl, tR2;
    double mS = 0, mD = 0, pk[2] {}, sq[2] {}; long long mn = 0; int tcount = 0, trN = 2048;
    juce::SpinLock queueLock, teleLock;
    std::vector<Fn> pending, work, done;
    std::vector<float> teleAudio, teleShared, mtrAudio = std::vector<float> (46, 0.f), mtrShared = std::vector<float> (46, 0.f); double mL[3] {};
    bool teleFresh = false;
    double currentSR = 48000.0;
    juce::CriticalSection stateLock;
    juce::String extras;
    std::shared_ptr<MGSample> samples[4][7];
    juce::AudioFormatManager formats;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (N0Processor)
};
