ADD_LIBRARY(
  Flash STATIC
  Flash.cpp include/HAL/Flash.hpp)

TARGET_LINK_LIBRARIES(
  Flash
  PRIVATE CmsisBridge Register HalTypes project_options)

TARGET_INCLUDE_DIRECTORIES(Flash PUBLIC include)
