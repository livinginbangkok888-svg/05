cmake_minimum_required(VERSION 3.22)
project(N00000 VERSION 0.59.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")   # sin dependencia del runtime de Visual C++

# JUCE: usa -DJUCE_DIR=<carpeta> si ya lo tienes; si no, se descarga la versión 8.0.15.
if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.15 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
endif()

option(MG_COPY_AFTER_BUILD "Copia el .vst3 a la carpeta de plugins del sistema al compilar" OFF)

juce_add_plugin(N00000
    PRODUCT_NAME "N00000 V.59"
    COMPANY_NAME "Nacho"
    BUNDLE_ID "com.nachoakanacho.n00000v59"
    PLUGIN_MANUFACTURER_CODE Nach
    PLUGIN_CODE Nv59
    FORMATS VST3 Standalone
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    VST3_CATEGORIES Instrument Synth
    NEEDS_WEBVIEW2 TRUE
    COPY_PLUGIN_AFTER_BUILD ${MG_COPY_AFTER_BUILD})

juce_add_binary_data(N00000Data SOURCES Resources/index.html)

target_sources(N00000 PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_include_directories(N00000 PRIVATE Source Source/engine)
target_compile_definitions(N00000 PUBLIC
    _USE_MATH_DEFINES
    JUCE_WEB_BROWSER=1
    JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_USE_MP3AUDIOFORMAT=1
    JUCE_DISPLAY_SPLASH_SCREEN=0)
if(MSVC)
    target_compile_options(N00000 PRIVATE /bigobj /fp:precise)   # el motor es grande; mismas matemáticas que la web (sin fast-math)
endif()
target_link_libraries(N00000
    PRIVATE N00000Data juce::juce_audio_utils juce::juce_audio_formats juce::juce_gui_extra
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)
