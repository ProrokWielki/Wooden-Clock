INCLUDE_GUARD()
OPTION(PC_SANITIZERS "ASan + UBSan in PC Debug builds" ON)
OPTION(PC_COVERAGE "Coverage instrumentation on PC" OFF)

SET(_cxx "$<COMPILE_LANGUAGE:CXX>")
SET(_clang
    "$<OR:$<COMPILE_LANG_AND_ID:C,Clang>,$<COMPILE_LANG_AND_ID:CXX,Clang>>")
SET(_gcc "$<OR:$<COMPILE_LANG_AND_ID:C,GNU>,$<COMPILE_LANG_AND_ID:CXX,GNU>>")

ADD_LIBRARY(
  common_options INTERFACE)
TARGET_COMPILE_FEATURES(common_options INTERFACE cxx_std_20)
TARGET_COMPILE_OPTIONS(
  common_options
  INTERFACE "$<$<COMPILE_LANGUAGE:C,CXX>:-Wall;-Wextra;-Wpedantic;-Werror>")

ADD_LIBRARY(
  project_options INTERFACE)

IF(CMAKE_CROSSCOMPILING)
  ADD_LIBRARY(arm_options INTERFACE)
  TARGET_LINK_LIBRARIES(arm_options INTERFACE common_options)
  TARGET_COMPILE_OPTIONS(
    arm_options
    INTERFACE
      "$<$<COMPILE_LANGUAGE:C,CXX>:-fno-exceptions;-fno-unwind-tables;-fno-asynchronous-unwind-tables>"
      "$<${_cxx}:-fno-rtti;-fno-threadsafe-statics>"
      "$<$<COMPILE_LANG_AND_ID:CXX,Clang>:-fno-use-cxa-atexit>"
      "$<${_clang}:-fdata-sections>")

  ADD_LIBRARY(stm_options INTERFACE)
  TARGET_LINK_LIBRARIES(stm_options INTERFACE arm_options)
  TARGET_COMPILE_OPTIONS(
    stm_options
    INTERFACE
      "$<$<COMPILE_LANGUAGE:C,CXX>:-fomit-frame-pointer;-fno-math-errno;-fno-stack-protector;-ffp-contract=fast>"
  )
  TARGET_COMPILE_DEFINITIONS(stm_options
                             INTERFACE $<$<NOT:$<CONFIG:Debug>>:NDEBUG>)

  ADD_LIBRARY(hil_options INTERFACE)
  TARGET_LINK_LIBRARIES(hil_options INTERFACE arm_options)
  SET(_checks
      -fsanitize=undefined,float-divide-by-zero,float-cast-overflow
      -fsanitize-trap=all
      -fstack-protector-strong
      -ftrivial-auto-var-init=pattern
      -fno-omit-frame-pointer
      -fno-optimize-sibling-calls
      -fno-delete-null-pointer-checks
      -fstack-usage)
  TARGET_COMPILE_OPTIONS(
    hil_options
    INTERFACE "$<$<COMPILE_LANGUAGE:C,CXX>:${_checks}>"
              $<${_clang}:-fsanitize=local-bounds>
              $<${_gcc}:-fsanitize=bounds-strict>)
  TARGET_COMPILE_DEFINITIONS(hil_options INTERFACE _GLIBCXX_ASSERTIONS HIL_TEST)

  IF(HIL)
    TARGET_LINK_LIBRARIES(project_options INTERFACE hil_options)
  ELSE()
    TARGET_LINK_LIBRARIES(project_options INTERFACE stm_options)
  ENDIF()
ELSE()
  TARGET_LINK_LIBRARIES(project_options INTERFACE common_options)
  IF(PC_SANITIZERS)
    SET(_san
        "-fsanitize=undefined;-fno-sanitize-recover=all;-fno-omit-frame-pointer"
    )
    TARGET_COMPILE_OPTIONS(project_options
                           INTERFACE "$<$<CONFIG:Debug>:${_san}>")
    TARGET_LINK_OPTIONS(project_options INTERFACE "$<$<CONFIG:Debug>:${_san}>")
    TARGET_COMPILE_DEFINITIONS(project_options
                               INTERFACE $<$<CONFIG:Debug>:_GLIBCXX_ASSERTIONS>)
  ENDIF()
  IF(PC_COVERAGE)
    TARGET_COMPILE_OPTIONS(project_options INTERFACE --coverage)
    TARGET_LINK_OPTIONS(project_options INTERFACE --coverage)
  ENDIF()
ENDIF()
