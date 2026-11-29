ADD_LIBRARY(
  DAC STATIC
  DAC.cpp include/HAL/DAC.hpp)

TARGET_LINK_LIBRARIES(
  DAC
  PRIVATE HalTypes
          APP
          CmsisBridge
          GPIO
          Clock
          Register
          DMA
          project_options)

TARGET_INCLUDE_DIRECTORIES(DAC PUBLIC include)
