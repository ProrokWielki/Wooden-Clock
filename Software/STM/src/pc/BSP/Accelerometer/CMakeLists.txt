ADD_LIBRARY(
  Accelerometer STATIC
  Accelerometer.cpp include/BSP/Accelerometer.hpp)

TARGET_LINK_LIBRARIES(
  Accelerometer
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(Accelerometer PUBLIC include)
