INCLUDE("${CMAKE_CURRENT_LIST_DIR}/arm-common.cmake")

SET(CMAKE_C_COMPILER clang)
SET(CMAKE_CXX_COMPILER clang++)
SET(CMAKE_ASM_COMPILER clang)
SET(CMAKE_C_COMPILER_TARGET arm-none-eabi)
SET(CMAKE_CXX_COMPILER_TARGET arm-none-eabi)
SET(CMAKE_ASM_COMPILER_TARGET arm-none-eabi)

SEPARATE_ARGUMENTS(_cpu UNIX_COMMAND "${ARM_CPU_FLAGS}")
FUNCTION(gcc_query out)
  EXECUTE_PROCESS(
    COMMAND arm-none-eabi-gcc ${_cpu} ${ARGN}
    OUTPUT_VARIABLE _v
    OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
  SET(${out}
      "${_v}"
      PARENT_SCOPE)
ENDFUNCTION()

GCC_QUERY(ARM_SYSROOT -print-sysroot)
GCC_QUERY(ARM_GCC_VERSION -dumpfullversion)
GCC_QUERY(ARM_MULTIDIR -print-multi-directory)
GET_FILENAME_COMPONENT(ARM_SYSROOT "${ARM_SYSROOT}" REALPATH)

SET(CMAKE_SYSROOT "${ARM_SYSROOT}")
SET(_cxx "${ARM_SYSROOT}/include/c++/${ARM_GCC_VERSION}")
INCLUDE_DIRECTORIES(SYSTEM "${_cxx}" "${_cxx}/arm-none-eabi/${ARM_MULTIDIR}"
                    "${ARM_SYSROOT}/include")

SET(_flags "${ARM_CPU_FLAGS} -fshort-enums")
SET(CMAKE_C_FLAGS_INIT "${_flags}")
SET(CMAKE_CXX_FLAGS_INIT "${_flags}")
SET(CMAKE_ASM_FLAGS_INIT "${ARM_CPU_FLAGS} -Wa,--no-warn")

FOREACH(
  f
  crti.o
  crtbegin.o
  crtend.o
  crtn.o
  libstdc++.a
  libsupc++.a
  libc.a
  libm.a
  libnosys.a
  libgcc.a)
  GCC_QUERY(_path_${f} -print-file-name=${f})
ENDFOREACH()

GET_FILENAME_COMPONENT(_gcc_lib_dir "${_path_libgcc.a}" DIRECTORY)
GET_FILENAME_COMPONENT(_c_lib_dir "${_path_libc.a}" DIRECTORY)

SET(CMAKE_EXE_LINKER_FLAGS_INIT
    "-L${_gcc_lib_dir} -L${_c_lib_dir} -nostartfiles -nodefaultlibs -Wl,--no-warn-execstack -Wl,--print-memory-usage ${_path_crti.o} ${_path_crtbegin.o}"
)

SET(_libs
    "-Wl,--start-group ${_path_libstdc++.a} ${_path_libsupc++.a} ${_path_libc.a} ${_path_libm.a} ${_path_libnosys.a} ${_path_libgcc.a} -Wl,--end-group ${_path_crtend.o} ${_path_crtn.o}"
)
SET(CMAKE_C_STANDARD_LIBRARIES
    "${_libs}"
    CACHE STRING "" FORCE)
SET(CMAKE_CXX_STANDARD_LIBRARIES
    "${_libs}"
    CACHE STRING "" FORCE)
