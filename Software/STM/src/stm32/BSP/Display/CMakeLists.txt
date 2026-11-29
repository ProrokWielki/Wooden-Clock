ADD_LIBRARY(
  StmDisplay STATIC
  Display.cpp include/BSP/Display.hpp)

TARGET_LINK_LIBRARIES(
  StmDisplay
  PRIVATE HAL project_options)

TARGET_INCLUDE_DIRECTORIES(StmDisplay PUBLIC include)
