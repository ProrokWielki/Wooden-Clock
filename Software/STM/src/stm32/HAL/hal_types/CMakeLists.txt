ADD_LIBRARY(
  HalTypes STATIC
  include/HAL/types.hpp types.cpp)

TARGET_LINK_LIBRARIES(
  HalTypes
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(HalTypes PUBLIC include)
