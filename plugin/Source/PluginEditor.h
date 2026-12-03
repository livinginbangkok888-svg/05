#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

// La interfaz es la misma página HTML de la web (N00000 V59), dentro de un WebView (WebView2 en Windows).
class N0Editor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit N0Editor (N0Processor&);
    ~N0Editor() override;
    void resized() override;
    void paint (juce::Graphics& g) override { g.fillAll (juce::Colours::white); }
    void reloadPage();
private:
    void timerCallback() override;
    juce::WebBrowserComponent::Options makeOptions();
    std::optional<juce::WebBrowserComponent::Resource> resource (const juce::String& url);
    N0Processor& proc;
    std::unique_ptr<juce::WebBrowserComponent> web;
    std::unique_ptr<juce::FileChooser> chooser;
    std::vector<float> tele, mtr;
    std::vector<double> lastParams;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (N0Editor)
};
