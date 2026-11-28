cmake_minimum_required(VERSION 3.16)
project(microSofa LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(microSofa ${SOURCE_FILES})
target_include_directories(microSofa PRIVATE src)
target_compile_definitions(
    microSofa PRIVATE PLUGIN_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/")

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(GLEW REQUIRED)
find_package(PNG REQUIRED)

set(MSOFA_REFERENCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib" CACHE PATH
    "Directory containing the supplied microSofaImpl reference library")

if(WIN32)
    find_library(MSOFA_REFERENCE_IMPORT_LIBRARY
        NAMES microSofaImpl libmicroSofaImpl
        PATHS "${MSOFA_REFERENCE_DIR}"
        NO_DEFAULT_PATH REQUIRED)
    find_file(MSOFA_REFERENCE_RUNTIME
        NAMES microSofaImpl.dll libmicroSofaImpl.dll
        PATHS "${MSOFA_REFERENCE_DIR}"
        NO_DEFAULT_PATH REQUIRED)
    add_library(microSofaImpl SHARED IMPORTED)
    set_target_properties(microSofaImpl PROPERTIES
        IMPORTED_IMPLIB "${MSOFA_REFERENCE_IMPORT_LIBRARY}"
        IMPORTED_LOCATION "${MSOFA_REFERENCE_RUNTIME}")
else()
    find_library(MSOFA_REFERENCE_LIBRARY
        NAMES microSofaImpl
        PATHS "${MSOFA_REFERENCE_DIR}"
        NO_DEFAULT_PATH REQUIRED)
    add_library(microSofaImpl SHARED IMPORTED)
    set_target_properties(microSofaImpl PROPERTIES
        IMPORTED_LOCATION "${MSOFA_REFERENCE_LIBRARY}")
endif()

target_link_libraries(microSofa PRIVATE
    OpenGL::GL OpenGL::GLU GLUT::GLUT GLEW::GLEW PNG::PNG microSofaImpl)

if(WIN32)
    add_custom_command(TARGET microSofa POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${MSOFA_REFERENCE_RUNTIME}" "$<TARGET_FILE_DIR:microSofa>"
        COMMENT "Copying the reference DLL next to microSofa")
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(microSofa PRIVATE -Wall -Wextra -pedantic)
endif()
