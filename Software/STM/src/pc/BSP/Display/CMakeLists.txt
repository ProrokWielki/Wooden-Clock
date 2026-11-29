ADD_LIBRARY(
  Display STATIC
  Display.cpp include/BSP/Display.hpp)

TARGET_LINK_LIBRARIES(
  Display
  PRIVATE imgui allegro allegro_main allegro_primitives BSP project_options)

TARGET_INCLUDE_DIRECTORIES(Display PUBLIC include)
