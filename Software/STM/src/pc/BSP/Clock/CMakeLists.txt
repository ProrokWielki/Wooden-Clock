ADD_LIBRARY(
  Clock STATIC
  Clock.cpp include/BSP/Clock.hpp)

TARGET_LINK_LIBRARIES(
  Clock
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(Clock PUBLIC include)
