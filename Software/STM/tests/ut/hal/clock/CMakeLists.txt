SET(CLOCK_SOURCES ${CMAKE_SOURCE_DIR}/src/stm32/HAL/Clock/Clock.cpp
                  ${CMAKE_SOURCE_DIR}/src/stm32/HAL/Clock/include/HAL/Clock.hpp)

ADD_EXECUTABLE(
  UtClockTest
  ${CLOCK_SOURCES} clock_test.cpp)

TARGET_LINK_LIBRARIES(
  UtClockTest
  GTest::gtest_main
  GTest::gmock
  RegisterMock
  CmsisBridge
  HalTypes
  project_options)

INCLUDE(GoogleTest)
GTEST_DISCOVER_TESTS(UtClockTest)
