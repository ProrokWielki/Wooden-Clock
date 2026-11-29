ADD_LIBRARY(
  RTC STATIC
  include/HAL/RTC.hpp RTC.cpp)

TARGET_LINK_LIBRARIES(
  RTC
  PRIVATE Register HalTypes CmsisBridge Clock Power project_options)

TARGET_INCLUDE_DIRECTORIES(RTC PUBLIC include)
