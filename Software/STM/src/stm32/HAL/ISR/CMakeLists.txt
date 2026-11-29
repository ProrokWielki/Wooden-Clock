ADD_LIBRARY(
  ISR
  InterruptServiceRoutine.cpp)

TARGET_LINK_LIBRARIES(
  ISR
  PRIVATE FreeRTOS HAL BSP project_options)
