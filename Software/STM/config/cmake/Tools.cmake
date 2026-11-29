ADD_CUSTOM_TARGET(
  doc
  COMMAND doxygen ${PROJECT_SOURCE_DIR}/config/doxygen/Doxyfile
  USES_TERMINAL VERBATIM)

ADD_CUSTOM_TARGET(
  tidy
  COMMAND ${PROJECT_SOURCE_DIR}/ci/run_clang_tidy.sh ${PROJECT_SOURCE_DIR}
  USES_TERMINAL VERBATIM)

ADD_CUSTOM_TARGET(
  iwyu
  COMMAND ${PROJECT_SOURCE_DIR}/ci/run_iwyu.sh ${PROJECT_SOURCE_DIR}
  USES_TERMINAL VERBATIM)

IF(TARGET WoodenClock)
  ADD_CUSTOM_TARGET(
    flash
    COMMAND
      openocd -f /usr/share/openocd/scripts/interface/jlink.cfg -c
      "transport select swd" -f /usr/share/openocd/scripts/target/stm32l4x.cfg
      -c "program $<TARGET_FILE:WoodenClock> reset exit"
    USES_TERMINAL VERBATIM)
  ADD_DEPENDENCIES(flash WoodenClock)
ENDIF()

IF(TARGET WoodenClockSimulator AND NOT CMAKE_CROSSCOMPILING)
  ADD_CUSTOM_TARGET(
    run
    COMMAND $<TARGET_FILE:WoodenClockSimulator>
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    USES_TERMINAL VERBATIM)
  ADD_DEPENDENCIES(run WoodenClockSimulator)
ENDIF()

IF(TARGET unit_tests AND PC_COVERAGE)
  ADD_CUSTOM_TARGET(
    coverage
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    COMMAND ${CMAKE_COMMAND} -E make_directory coverage
    COMMAND lcov --ignore-errors inconsistent,mismatch,unused -c -d . -o
            coverage/coverage.in
    COMMAND
      lcov --ignore-errors inconsistent,mismatch,unused -r coverage/coverage.in
      "*/tests/*" "/usr/include/*" "*/googlemock/*" "*/googletest/*" -o
      coverage/filtered.in
    COMMAND genhtml coverage/filtered.in -o coverage
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL VERBATIM)
  ADD_DEPENDENCIES(coverage unit_tests)
ENDIF()

ADD_CUSTOM_TARGET(
  copy-compile-commands ALL
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          ${CMAKE_BINARY_DIR}/compile_commands.json ${PROJECT_SOURCE_DIR}
  VERBATIM)

ADD_DEPENDENCIES(tidy copy-compile-commands)
ADD_DEPENDENCIES(iwyu copy-compile-commands)
