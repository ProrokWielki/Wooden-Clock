ADD_LIBRARY(
  AudioOutput STATIC
  AudioOutput.cpp include/BSP/AudioOutput.hpp)

TARGET_LINK_LIBRARIES(
  AudioOutput
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(AudioOutput PUBLIC include)
