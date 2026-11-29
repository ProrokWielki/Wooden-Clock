ADD_LIBRARY(
  TestingFramework STATIC
  testing_framework.cpp testing_framework.hpp)

TARGET_LINK_LIBRARIES(
  TestingFramework
  PRIVATE project_options)

TARGET_INCLUDE_DIRECTORIES(TestingFramework PUBLIC .)
