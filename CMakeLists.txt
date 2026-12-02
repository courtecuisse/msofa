cmake_minimum_required(VERSION 3.16)
project(microSofa LANGUAGES CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS
    "src/*.h"
    "src/*.hpp"
    "src/*.inl")
file(GLOB_RECURSE SCENE_FILES CONFIGURE_DEPENDS "data/*.scn")

add_executable(microSofa ${SOURCE_FILES} ${HEADER_FILES} ${SCENE_FILES})
target_include_directories(microSofa PRIVATE src)
target_compile_definitions(
    microSofa PRIVATE PLUGIN_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/")

find_package(OpenGL REQUIRED)

set(MSOFA_REFERENCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib" CACHE PATH
    "Directory containing the supplied microSofaImpl reference library")

if(WIN32)
    if(NOT MINGW OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "The Windows reference requires GCC from MSYS2 UCRT64.")
    endif()
    find_file(MSOFA_REFERENCE_ARCHIVE
        NAMES libmicroSofaImpl-ucrt64.a
        PATHS "${MSOFA_REFERENCE_DIR}"
        NO_DEFAULT_PATH)
    if(NOT MSOFA_REFERENCE_ARCHIVE)
        message(FATAL_ERROR "Missing libmicroSofaImpl-ucrt64.a in ${MSOFA_REFERENCE_DIR}")
    endif()
    add_library(microSofaImpl STATIC IMPORTED)
    set_target_properties(microSofaImpl PROPERTIES
        IMPORTED_LOCATION "${MSOFA_REFERENCE_ARCHIVE}")

    # The legacy VTK reader has its own archive member. The linker selects it
    # only until the student registers a VTK loader.
    target_link_options(microSofa PRIVATE -static
        "LINKER:--undefined=declare_initMeshVTKLoader")

    # Resolve the libraries from the compiler's UCRT64 installation so the same
    # CMake project also configures without an MSYS2 shell (e.g. in Qt Creator).
    get_filename_component(_ucrt_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    get_filename_component(_ucrt_prefix "${_ucrt_bin}" DIRECTORY)
    foreach(dependency IN ITEMS freeglut glew32 png16 z)
        find_file(MSOFA_${dependency}_ARCHIVE
            NAMES "lib${dependency}.a"
            PATHS "${_ucrt_prefix}/lib"
            NO_DEFAULT_PATH)
        if(NOT MSOFA_${dependency}_ARCHIVE)
            message(FATAL_ERROR
                "Missing lib${dependency}.a in ${_ucrt_prefix}/lib. Install the UCRT64 FreeGLUT, GLEW and libpng packages.")
        endif()
        list(APPEND _ucrt_libraries "${MSOFA_${dependency}_ARCHIVE}")
    endforeach()
    target_include_directories(microSofa SYSTEM PRIVATE "${_ucrt_prefix}/include")
    target_compile_definitions(microSofa PRIVATE FREEGLUT_STATIC GLEW_STATIC)
    target_link_libraries(microSofa PRIVATE
        microSofaImpl ${_ucrt_libraries} OpenGL::GL OpenGL::GLU winmm gdi32)
else()
    find_package(GLUT QUIET)
    if(GLUT_FOUND)
        set(MSOFA_GLUT_TARGET GLUT::GLUT)
    else()
        include(FetchContent)
        set(FREEGLUT_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
        set(FREEGLUT_BUILD_STATIC_LIBS ON CACHE BOOL "" FORCE)
        set(FREEGLUT_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(freeglut
            URL https://github.com/freeglut/freeglut/archive/refs/tags/v3.8.0.tar.gz
            URL_HASH SHA256=bc3d5ab1439769f53ce648657227d6f2f6de84d429cb1dbe0e98e0a2e61c4c49)
        FetchContent_MakeAvailable(freeglut)
        set(MSOFA_GLUT_TARGET freeglut_static)
    endif()
    find_package(GLEW QUIET)
    if(GLEW_FOUND)
        set(MSOFA_GLEW_TARGET GLEW::GLEW)
    else()
        include(FetchContent)
        set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
        set(BUILD_UTILS OFF CACHE BOOL "" FORCE)
        set(GLEW_CUSTOM_OUTPUT_DIRS ON CACHE BOOL "" FORCE)
        FetchContent_Declare(glew
            URL https://github.com/nigels-com/glew/releases/download/glew-2.3.1/glew-2.3.1.tgz
            URL_HASH SHA256=b64790f94b926acd7e8f84c5d6000a86cb43967bd1e688b03089079799c9e889
            SOURCE_SUBDIR build/cmake)
        FetchContent_MakeAvailable(glew)
        set(MSOFA_GLEW_TARGET glew_s)
    endif()
    find_package(PNG REQUIRED)
    find_library(MSOFA_REFERENCE_LIBRARY
        NAMES microSofaImpl
        PATHS "${MSOFA_REFERENCE_DIR}"
        NO_DEFAULT_PATH REQUIRED)
    add_library(microSofaImpl SHARED IMPORTED)
    set_target_properties(microSofaImpl PROPERTIES
        IMPORTED_LOCATION "${MSOFA_REFERENCE_LIBRARY}")
    target_link_libraries(microSofa PRIVATE
        OpenGL::GL OpenGL::GLU ${MSOFA_GLUT_TARGET}
        ${MSOFA_GLEW_TARGET} PNG::PNG microSofaImpl)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(microSofa PRIVATE -Wall -Wextra -pedantic)
endif()
