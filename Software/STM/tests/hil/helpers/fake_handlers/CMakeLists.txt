ADD_LIBRARY(
  FakeHandlers
  fake_handlers.c)

TARGET_LINK_LIBRARIES(
  FakeHandlers
  PRIVATE project_options)
