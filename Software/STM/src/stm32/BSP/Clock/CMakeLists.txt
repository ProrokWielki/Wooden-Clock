ADD_LIBRARY(
  StmClock STATIC
  Clock.cpp include/BSP/Clock.hpp)

TARGET_LINK_LIBRARIES(
  StmClock
  PRIVATE HAL project_options)

TARGET_INCLUDE_DIRECTORIES(StmClock PUBLIC include)
