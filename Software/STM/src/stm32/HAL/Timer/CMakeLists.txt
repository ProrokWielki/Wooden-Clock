ADD_LIBRARY(
  Timer STATIC
  include/HAL/Timer.hpp Timer.cpp)

TARGET_INCLUDE_DIRECTORIES(Timer PUBLIC include)

TARGET_LINK_LIBRARIES(
  Timer
  PRIVATE CmsisBridge HalTypes Register Clock project_options)
