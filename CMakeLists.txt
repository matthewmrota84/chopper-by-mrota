cmake_minimum_required(VERSION 3.22)
project(ChopperByMrota VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(ChopperByMrota
  COMPANY_NAME "Mrota"
  PLUGIN_MANUFACTURER_CODE Mrta
  PLUGIN_CODE Chop
  FORMATS VST3
      IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    VST3_CATEGORIES Instrument Sampler
  PRODUCT_NAME "Chopper by Mrota")

target_sources(ChopperByMrota PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp)

target_compile_definitions(ChopperByMrota PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(ChopperByMrota PRIVATE
  juce::juce_audio_utils
          juce::juce_audio_formats
  PUBLIC
  juce::juce_recommended_config_flags
  juce::juce_recommended_warning_flags)
