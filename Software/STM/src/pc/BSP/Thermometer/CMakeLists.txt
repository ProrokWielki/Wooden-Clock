ADD_LIBRARY(
  Thermometer STATIC
  include/BSP/Thermometer.hpp Thermometer.cpp)

TARGET_LINK_LIBRARIES(
  Thermometer project_options)

TARGET_INCLUDE_DIRECTORIES(Thermometer PUBLIC include)
