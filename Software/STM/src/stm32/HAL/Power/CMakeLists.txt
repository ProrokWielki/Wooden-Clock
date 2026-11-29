ADD_LIBRARY(
  Power STATIC
  include/HAL/Power.hpp Power.cpp)

TARGET_LINK_LIBRARIES(
  Power
  PRIVATE CmsisBridge Register HalTypes project_options)

TARGET_INCLUDE_DIRECTORIES(Power PUBLIC include)
