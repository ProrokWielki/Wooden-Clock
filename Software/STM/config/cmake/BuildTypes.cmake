SET(_types Debug Release Speed Size)
IF(NOT CMAKE_BUILD_TYPE IN_LIST _types)
  MESSAGE(FATAL_ERROR "CMAKE_BUILD_TYPE must be one of: ${_types}")
ENDIF()

FOREACH(lang C CXX)
  SET(CMAKE_${lang}_FLAGS_DEBUG "-Og -g")
  SET(CMAKE_${lang}_FLAGS_RELEASE "-O2")
  SET(CMAKE_${lang}_FLAGS_SPEED "-O3 -ffast-math")
  SET(CMAKE_${lang}_FLAGS_SIZE "-Os")
ENDFOREACH()

SET(CMAKE_ASM_FLAGS_DEBUG "-g")
