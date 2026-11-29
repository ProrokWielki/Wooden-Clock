ADD_LIBRARY(
  Button STATIC
  Button.cpp include/BSP/Button.hpp)

TARGET_LINK_LIBRARIES(
  Button
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(Button PUBLIC include)
