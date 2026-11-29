ADD_LIBRARY(
  BSP STATIC
  BSP.cpp include/BSP/BSP.hpp)

TARGET_LINK_LIBRARIES(
  BSP
  PUBLIC AudioOutput
         Display
         Clock
         Accelerometer
         Magnetometer
         Button
         Communication
         Thermometer
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(BSP PUBLIC include)

ADD_SUBDIRECTORY(AudioOutput)
ADD_SUBDIRECTORY(Display)
ADD_SUBDIRECTORY(Accelerometer)
ADD_SUBDIRECTORY(Magnetometer)
ADD_SUBDIRECTORY(Clock)
ADD_SUBDIRECTORY(Button)
ADD_SUBDIRECTORY(Thermometer)
ADD_SUBDIRECTORY(Communication)
