ADD_LIBRARY(
  DMA STATIC
  DMA.cpp include/HAL/DMA.hpp)

TARGET_LINK_LIBRARIES(
  DMA
  PRIVATE HalTypes APP CmsisBridge Clock Register project_options)

TARGET_INCLUDE_DIRECTORIES(DMA PUBLIC include)
