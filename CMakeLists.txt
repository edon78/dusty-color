cmake_minimum_required(VERSION 3.22)
# Windows: build the runtime into the plugin so it runs on PCs without extra installs
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
project(DustyColor VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DustyColor
    COMPANY_NAME "YourName"
    PLUGIN_MANUFACTURER_CODE Yrnm
    PLUGIN_CODE Dcol
    FORMATS VST3 Standalone
    PRODUCT_NAME "Dusty Color"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE)

target_sources(DustyColor PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/NoiseBank.h
    Source/Presets.h)

target_compile_features(DustyColor PRIVATE cxx_std_17)

target_compile_definitions(DustyColor PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(DustyColor
    PRIVATE juce::juce_audio_utils
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags)
