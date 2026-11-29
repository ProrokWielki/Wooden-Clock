ADD_LIBRARY(
  Communication STATIC
  Communication.cpp include/BSP/Communication.hpp)

TARGET_LINK_LIBRARIES(
  Communication
  PRIVATE HAL project_options)

TARGET_INCLUDE_DIRECTORIES(Communication PUBLIC include)
