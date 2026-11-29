ADD_LIBRARY(
  StmAudioOutput STATIC
  AudioOutput.cpp include/BSP/AudioOutput.hpp)

TARGET_LINK_LIBRARIES(
  StmAudioOutput
  PRIVATE HAL project_options)

TARGET_INCLUDE_DIRECTORIES(StmAudioOutput PUBLIC include)
