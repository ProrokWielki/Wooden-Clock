ADD_LIBRARY(
  SPI STATIC
  include/HAL/SPI.hpp SPI.cpp)

TARGET_LINK_LIBRARIES(
  SPI
  PRIVATE CmsisBridge HalTypes Clock GPIO Register project_options)

TARGET_INCLUDE_DIRECTORIES(SPI PUBLIC include)
