ADD_EXECUTABLE(
  UtRegisterTest
  register_test.cpp)

TARGET_LINK_LIBRARIES(
  UtRegisterTest GTest::gtest_main project_options)

INCLUDE(GoogleTest)
GTEST_DISCOVER_TESTS(UtRegisterTest)
