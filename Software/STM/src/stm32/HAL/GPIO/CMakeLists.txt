ADD_LIBRARY(
  GPIO STATIC
  GPIO.cpp include/HAL/GPIO.hpp)

TARGET_LINK_LIBRARIES(
  GPIO
  PRIVATE CmsisBridge Clock SysConfig project_options
  PUBLIC Register HalTypes)

TARGET_INCLUDE_DIRECTORIES(GPIO PUBLIC include)
