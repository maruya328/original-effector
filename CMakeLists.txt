cmake_minimum_required(VERSION 3.22)
project(KontaktPlaceholder VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(Kontakt
    PRODUCT_NAME "Kontakt"
    BUNDLE_ID "com.nativeinstruments.kontakt"
    PLUGIN_MANUFACTURER_CODE "NiPr"
    PLUGIN_CODE "NiK7"
    FORMATS VST3 AU
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
)

target_sources(Kontakt PRIVATE
    PluginProcessor.h
    PluginProcessor.cpp
)

target_link_libraries(Kontakt PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_audio_formats
)
