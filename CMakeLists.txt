cmake_minimum_required(VERSION 3.15)

# Set up the project and ensure there is a working C++ compiler
project(
  ${SKBUILD_PROJECT_NAME}
  VERSION ${SKBUILD_PROJECT_VERSION}
  LANGUAGES CXX)

set(PYBIND11_FINDPYTHON ON)
find_package(Python3 COMPONENTS Interpreter Development.Module REQUIRED)
find_package(pybind11 CONFIG REQUIRED)
set(HDF5_USE_STATIC_LIBRARIES OFF)
find_package(HDF5 COMPONENTS C REQUIRED)

set(HDF5_RUNTIME_DIR "")


if(TARGET hdf5::hdf5-shared)
  get_target_property(HDF5_IMPORTED_IMPLIB_RELEASE hdf5::hdf5-shared IMPORTED_IMPLIB_RELEASE)
  get_target_property(HDF5_IMPORTED_IMPLIB hdf5::hdf5-shared IMPORTED_IMPLIB)
  get_target_property(HDF5_IMPORTED_LOCATION_RELEASE hdf5::hdf5-shared IMPORTED_LOCATION_RELEASE)
  get_target_property(HDF5_IMPORTED_LOCATION hdf5::hdf5-shared IMPORTED_LOCATION)

  set(HDF5_PATH_HINT "")

  foreach(candidate
      "${HDF5_IMPORTED_LOCATION_RELEASE}"
      "${HDF5_IMPORTED_LOCATION}"
      "${HDF5_IMPORTED_IMPLIB_RELEASE}"
      "${HDF5_IMPORTED_IMPLIB}"
      "${HDF5_C_LIBRARY}"
      "${HDF5_LIBRARY}")
    if(candidate AND EXISTS "${candidate}")
      set(HDF5_PATH_HINT "${candidate}")
      break()
    endif()
  endforeach()

  if(HDF5_PATH_HINT)
    get_filename_component(HDF5_PATH_DIR "${HDF5_PATH_HINT}" DIRECTORY)
    get_filename_component(HDF5_ROOT_DIR "${HDF5_PATH_DIR}" DIRECTORY)
    set(HDF5_RUNTIME_DIR "${HDF5_ROOT_DIR}/bin")
  endif()
elseif(HDF5_LIBRARIES)
  list(GET HDF5_LIBRARIES 0 HDF5_PRIMARY_LIBRARY)
  if(EXISTS "${HDF5_PRIMARY_LIBRARY}")
    get_filename_component(HDF5_LIBRARY_DIR "${HDF5_PRIMARY_LIBRARY}" DIRECTORY)
    get_filename_component(HDF5_ROOT_DIR "${HDF5_LIBRARY_DIR}" DIRECTORY)
    set(HDF5_RUNTIME_DIR "${HDF5_ROOT_DIR}/bin")
  endif()
endif()

file(GLOB MCNPY_CORE_SOURCES "src/core/*.cpp")


if(NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 20)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_CXX_EXTENSIONS OFF)
endif()

add_library(mcnpy_core SHARED ${MCNPY_CORE_SOURCES})

target_include_directories(mcnpy_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/core>
  $<INSTALL_INTERFACE:include>
)

include(GenerateExportHeader)
generate_export_header(mcnpy_core)
target_include_directories(mcnpy_core PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>)

target_link_libraries(mcnpy_core PRIVATE HDF5::HDF5)

if(WIN32)
  target_compile_definitions(mcnpy_core PRIVATE H5_BUILT_AS_DYNAMIC_LIB)
endif()

# mcnpy pybind11 library generation
pybind11_add_module(mcnpy_py MODULE src/bindings/mcnpy.cpp)
target_link_libraries(mcnpy_py PRIVATE mcnpy_core)

set(STUBGEN_DLL_ARGS "")

if(HDF5_RUNTIME_DIR AND EXISTS "${HDF5_RUNTIME_DIR}")
  list(APPEND STUBGEN_DLL_ARGS --dll-dir "${HDF5_RUNTIME_DIR}")
endif()

add_custom_command(
  TARGET mcnpy_py POST_BUILD
  COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_stubs.py
          --module mcnpy.mcnpy_py
          --output-root ${CMAKE_CURRENT_SOURCE_DIR}/src
          --build-dir $<TARGET_FILE_DIR:mcnpy_py>
          --source-package-dir ${CMAKE_CURRENT_SOURCE_DIR}/src/mcnpy
          ${STUBGEN_DLL_ARGS}
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  COMMENT "Generating pybind11 stubs for mcnpy.mcnpy_py"
  VERBATIM
)

# installation
install(TARGETS mcnpy_py DESTINATION mcnpy)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/src/mcnpy/mcnpy_py.pyi DESTINATION mcnpy)

install(TARGETS mcnpy_core 
    EXPORT mcnpy_lib_export
    LIBRARY DESTINATION mcnpy  # .so on Linux
    RUNTIME DESTINATION mcnpy  # .dll on Windows
    ARCHIVE DESTINATION mcnpy/lib
)

install(DIRECTORY src/core/ DESTINATION mcnpy/include
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/mcnpy_core_export.h DESTINATION mcnpy/include)