ADD_LIBRARY(
  CmsisBridge STATIC
  cmsis_bridge.cpp include/cmsis_bridge/cmsis_bridge.hpp)

TARGET_LINK_LIBRARIES(
  CmsisBridge
  PRIVATE CMSIS HalTypes project_options)

TARGET_INCLUDE_DIRECTORIES(CmsisBridge PUBLIC include)
