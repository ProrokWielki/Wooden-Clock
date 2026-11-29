ADD_LIBRARY(
  StmThermometer STATIC
  include/BSP/Thermometer.hpp Thermometer.cpp)

TARGET_LINK_LIBRARIES(
  StmThermometer
  PRIVATE BME280 HAL project_options)

TARGET_INCLUDE_DIRECTORIES(StmThermometer PUBLIC include)
