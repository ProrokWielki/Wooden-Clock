ADD_LIBRARY(
  OsAbstraction STATIC
  os_abstraction.cpp os_abstraction.hpp)

TARGET_LINK_LIBRARIES(
  OsAbstraction
  PRIVATE FreeRTOS project_options)

TARGET_INCLUDE_DIRECTORIES(OsAbstraction PUBLIC .)
