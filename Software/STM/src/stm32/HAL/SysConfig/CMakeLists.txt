ADD_LIBRARY(
  SysConfig STATIC
  include/HAL/SysConfig.hpp SysConfig.cpp)

TARGET_LINK_LIBRARIES(
  SysConfig
  PRIVATE CmsisBridge Register HalTypes GPIO project_options)

TARGET_INCLUDE_DIRECTORIES(SysConfig PUBLIC include)
