ADD_LIBRARY(
  I2C STATIC
  I2C.cpp include/HAL/I2C.hpp)

TARGET_LINK_LIBRARIES(
  I2C
  PRIVATE Register
          Clock
          CmsisBridge
          HalTypes
          GPIO
          DMA
          SysConfig
          project_options)

TARGET_INCLUDE_DIRECTORIES(I2C PUBLIC include)
