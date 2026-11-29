ADD_LIBRARY(
  Clock STATIC
  Clock.cpp include/HAL/Clock.hpp)

TARGET_LINK_LIBRARIES(
  Clock
  PRIVATE CmsisBridge Register HalTypes project_options)

TARGET_INCLUDE_DIRECTORIES(Clock PUBLIC include)
