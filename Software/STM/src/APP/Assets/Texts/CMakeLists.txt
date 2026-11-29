ADD_LIBRARY(
  Texts
  texts.cpp)

TARGET_LINK_LIBRARIES(
  Texts
  PUBLIC EmbedGUI project_options)

TARGET_INCLUDE_DIRECTORIES(Texts PUBLIC .)
