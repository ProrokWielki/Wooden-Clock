ADD_LIBRARY(
  Bootloader STATIC
  bootloader.cpp bootloader.hpp)

TARGET_LINK_LIBRARIES(
  Bootloader
  PRIVATE CMSIS FreeRTOS flashing_msg project_options)

TARGET_INCLUDE_DIRECTORIES(Bootloader PUBLIC .)
