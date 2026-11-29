ADD_LIBRARY(
  MCU STATIC
  startup_stm32l452xx.s SystemInit.c)

TARGET_LINK_LIBRARIES(
  MCU
  PRIVATE CMSIS project_options)
