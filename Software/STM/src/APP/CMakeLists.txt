ADD_LIBRARY(
  APP STATIC
  ${ASSETS} APP.cpp APP.hpp DataContainer.cpp DataContainer.hpp)

TARGET_LINK_LIBRARIES(
  APP
  PRIVATE Screens
          OsAbstraction
          BSP
          ButtonHandler
          EmbedGUI
          protobuf_wrapper
          debug_messages_handler
          project_options)

TARGET_INCLUDE_DIRECTORIES(APP PUBLIC .)

ADD_SUBDIRECTORY(Assets)
ADD_SUBDIRECTORY(ProtobufWrapper)
ADD_SUBDIRECTORY(DebugMessagesHandler)
ADD_SUBDIRECTORY(ButtonHandler)
ADD_SUBDIRECTORY(Screens)
