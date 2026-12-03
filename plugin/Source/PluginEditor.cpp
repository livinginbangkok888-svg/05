#include "PluginEditor.h"
#include "BinaryData.h"

using namespace juce;

// Carpeta de presets del usuario: Documentos/N00000 V.02/Presets/<categoría>/<nombre>.mgp
static File presetRoot() { const File docs = File::getSpecialLocation (File::userDocumentsDirectory), d = docs.getChildFile ("N00000 V.59").getChildFile ("Presets"), old = docs.getChildFile ("N00000 V.02").getChildFile ("Presets"); if (! d.isDirectory() && old.isDirectory()) old.copyDirectoryTo (d); /* la primera vez se traen los presets de la V.02 */ d.createDirectory(); return d; }
static bool safeRel (const String& rel) { return rel.isNotEmpty() && ! rel.contains ("..") && ! rel.contains (":") && ! rel.startsWithChar ('/') && ! rel.startsWithChar ('\\'); }

N0Editor::N0Editor (N0Processor& p) : AudioProcessorEditor (p), proc (p)
{
    lastParams.resize ((size_t) mg::NP); for (int k = 0; k < mg::NP; ++k) lastParams[(size_t) k] = proc.paramValue (k);
    web = std::make_unique<WebBrowserComponent> (makeOptions());
    addAndMakeVisible (*web);
    setResizable (true, true);
    setResizeLimits (980, 620, 3200, 2000);
    setSize (1440, 900);
    web->goToURL (WebBrowserComponent::getResourceProviderRoot());
    startTimerHz (30);
}

N0Editor::~N0Editor() { stopTimer(); }
void N0Editor::resized() { if (web != nullptr) web->setBounds (getLocalBounds()); }
void N0Editor::reloadPage() { if (web != nullptr) web->goToURL (WebBrowserComponent::getResourceProviderRoot()); }

WebBrowserComponent::Options N0Editor::makeOptions()
{
    using Completion = WebBrowserComponent::NativeFunctionCompletion;
    return WebBrowserComponent::Options {}
        .withBackend (WebBrowserComponent::Options::Backend::webview2)
        .withWinWebView2Options (WebBrowserComponent::Options::WinWebView2 {}
                                     .withUserDataFolder (File::getSpecialLocation (File::tempDirectory).getChildFile ("N00000WebView")))
        .withNativeIntegrationEnabled()
        .withKeepPageLoadedWhenBrowserIsHidden()
        .withNativeFunction ("mg_param", [this] (const Array<var>& a, Completion done)
        {
            if (a.size() >= 2) { const int k = (int) a[0]; proc.setParamFromUI (k, (double) a[1]); if (k >= 0 && k < mg::NP) lastParams[(size_t) k] = proc.paramValue (k); }
            done (var());
        })
        .withNativeFunction ("mg_msg", [this] (const Array<var>& a, Completion done)
        {
            if (a.size() >= 1) proc.applyMsg (a[0].toString());
            done (var());
        })
        .withNativeFunction ("mg_store", [this] (const Array<var>& a, Completion done)
        {
            if (a.size() >= 1) { proc.storeExtras (a[0].toString()); proc.updateHostDisplay (AudioProcessor::ChangeDetails().withNonParameterStateChanged (true)); }
            done (var());
        })
        .withNativeFunction ("mg_state", [this] (const Array<var>&, Completion done) { done (proc.stateForUI()); })
        .withNativeFunction ("mg_bus", [this] (const Array<var>&, Completion done) { done (proc.busInfo()); })
        .withNativeFunction ("mg_unload", [this] (const Array<var>& a, Completion done) { if (a.size() >= 1) proc.unloadSample ((int) a[0], a.size() >= 2 ? (int) a[1] : 0); done (var()); })
        .withNativeFunction ("mg_sample_data", [this] (const Array<var>& a, Completion done) { done (a.size() >= 1 ? proc.sampleData ((int) a[0], a.size() >= 2 ? (int) a[1] : 0) : var()); })
        .withNativeFunction ("mg_sample_put", [this] (const Array<var>& a, Completion done) { done (a.size() >= 3 ? proc.loadSampleData ((int) a[0], a[1].toString(), a[2].toString(), a.size() >= 4 ? (int) a[3] : 0) : var()); })
        .withNativeFunction ("mg_file", [this] (const Array<var>& a, Completion done)
        {
            const int slot = a.size() >= 1 ? (int) a[0] : 0, ln = a.size() >= 2 ? (int) a[1] : 0;
            chooser = std::make_unique<FileChooser> ("Elige un archivo de audio", File(), "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");
            chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles, [this, slot, ln, done] (const FileChooser& fc)
            {
                const File f = fc.getResult();
                done (f.existsAsFile() ? proc.loadSample (slot, f, ln) : var());
            });
        })
        .withNativeFunction ("mg_preset_list", [] (const Array<var>&, Completion done)
        {
            Array<var> out; const File root = presetRoot();
            for (auto& f : root.findChildFiles (File::findFiles, true, "*.mgp"))
                out.add (f.getRelativePathFrom (root).replaceCharacter ('\\', '/'));
            done (var (out));
        })
        .withNativeFunction ("mg_preset_read", [] (const Array<var>& a, Completion done)
        {
            const String rel = a.size() >= 1 ? a[0].toString() : String();
            const File f = safeRel (rel) ? presetRoot().getChildFile (rel) : File();
            done (f.existsAsFile() ? var (f.loadFileAsString()) : var());
        })
        .withNativeFunction ("mg_preset_write", [] (const Array<var>& a, Completion done)
        {
            const String rel = a.size() >= 1 ? a[0].toString() : String();
            bool ok = false;
            if (a.size() >= 2 && safeRel (rel) && rel.endsWithIgnoreCase (".mgp"))
            {
                const File f = presetRoot().getChildFile (rel);
                ok = f.getParentDirectory().createDirectory().wasOk() && f.replaceWithText (a[1].toString());
            }
            done (var (ok));
        })
        .withNativeFunction ("mg_preset_delete", [] (const Array<var>& a, Completion done)
        {
            const String rel = a.size() >= 1 ? a[0].toString() : String();
            done (var (safeRel (rel) && rel.endsWithIgnoreCase (".mgp") && presetRoot().getChildFile (rel).deleteFile()));
        })
        .withNativeFunction ("mg_preset_reveal", [] (const Array<var>&, Completion done) { presetRoot().revealToUser(); done (var()); })
        .withNativeFunction ("mg_pick", [this] (const Array<var>& a, Completion done)
        {
            const String kind = a.size() >= 1 ? a[0].toString() : String ("wav");
            chooser = std::make_unique<FileChooser> (kind == "wav" ? "Elige una wavetable (.wav)" : "Elige un preset", File(), kind == "wav" ? "*.wav" : "*.mgp;*.json");
            chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles, [done] (const FileChooser& fc)
            {
                const File f = fc.getResult();
                if (! f.existsAsFile() || f.getSize() > 96 * 1024 * 1024) { done (var()); return; }
                MemoryBlock mb; f.loadFileAsData (mb);
                auto* o = new DynamicObject();
                o->setProperty ("name", f.getFileNameWithoutExtension());
                o->setProperty ("b64", Base64::toBase64 (mb.getData(), mb.getSize()));
                done (var (o));
            });
        })
        .withResourceProvider ([this] (const String& url) { return resource (url); });
}

std::optional<WebBrowserComponent::Resource> N0Editor::resource (const String& url)
{
    if (url == "/" || url.startsWithIgnoreCase ("/index.html"))
    {
        std::vector<std::byte> data ((size_t) BinaryData::index_htmlSize);
        std::memcpy (data.data(), BinaryData::index_html, data.size());
        return WebBrowserComponent::Resource { std::move (data), String ("text/html") };
    }
    return std::nullopt;
}

void N0Editor::timerCallback()
{
    if (web == nullptr) return;
    if (proc.readTelemetry (tele, mtr))
    {
        const int N = mg::TELE().N; Array<var> a; a.ensureStorageAllocated (N);
        for (int i = 0; i < N; ++i) { const float v = tele[(size_t) i]; a.add (std::isfinite (v) ? (double) v : 0.0); }
        web->emitEventIfBrowserIsVisible ("tele", var (a));
        Array<var> z; for (float v : mtr) z.add (std::isfinite (v) ? (double) v : 0.0);
        web->emitEventIfBrowserIsVisible ("mtr", var (z));
    }
    Array<var> changed;   // automatización del anfitrión -> interfaz
    for (int k = 0; k < mg::NP; ++k)
    {
        const double v = proc.paramValue (k);
        if (std::abs (v - lastParams[(size_t) k]) > 1.0e-7) { lastParams[(size_t) k] = v; Array<var> pair; pair.add (k); pair.add (v); changed.add (var (pair)); }
    }
    if (! changed.isEmpty()) web->emitEventIfBrowserIsVisible ("params", var (changed));
}
