ADD_LIBRARY(
  Magnetometer STATIC
  include/BSP/Magnetometer.hpp Magnetometer.cpp)

TARGET_LINK_LIBRARIES(
  Magnetometer
  PRIVATE LSM9DS1 HAL project_options)

TARGET_INCLUDE_DIRECTORIES(Magnetometer PUBLIC include)
