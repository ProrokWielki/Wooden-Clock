SET(GPIO_SOURCES ${CMAKE_SOURCE_DIR}/src/stm32/HAL/GPIO/GPIO.cpp
                 ${CMAKE_SOURCE_DIR}/src/stm32/HAL/GPIO/include/HAL/GPIO.hpp)

ADD_EXECUTABLE(
  UtGpioTest
  ${GPIO_SOURCES} gpio_test.cpp)

TARGET_LINK_LIBRARIES(
  UtGpioTest
  GTest::gtest_main
  GTest::gmock
  RegisterMock
  ClockMock
  SysConfigMock
  CmsisBridge
  HalTypes
  project_options)

INCLUDE(GoogleTest)
GTEST_DISCOVER_TESTS(UtGpioTest)
