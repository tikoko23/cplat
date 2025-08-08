cmake_minimum_required(VERSION 3.5.0...3.25)
project(cplat VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif ()

if (USE_ASAN)
    link_libraries(asan)
    add_compile_options(-fsanitize=address)
endif ()

if (USE_UBSAN)
    link_libraries(ubsan)
    add_compile_options(-fsanitize=undefined)
endif ()

if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
    add_compile_definitions("CPLAT_DEBUG=1")
else ()
    add_compile_definitions("CPLAT_DEBUG=0")
endif ()

set(CPLAT_WINDOW_SYSTEM "0")
set(CPLAT_LIBS "")

if (CPLAT_HAS_X11)
    set(CPLAT_WINDOW_SYSTEM "${CPLAT_WINDOW_SYSTEM} | CPLAT_WINDOW_SYSTEM_X11")
    list(APPEND CPLAT_LIBS "X11")
    list(APPEND CPLAT_LIBS "Xrandr")
endif ()

link_libraries(${CPLAT_LIBS})

add_compile_definitions(
    "CPLAT_WINDOW_SYSTEM=(${CPLAT_WINDOW_SYSTEM})"
    "CPLAT_WINDOW_SYSTEM_X11=1"
)

add_subdirectory("external/ctl" EXCLUDE_FROM_ALL)
include_directories("include" "external/ctl/include")

file(GLOB_RECURSE LIB_SOURCES src/lib/**.c)
file(GLOB_RECURSE EXEC_SOURCES src/exec/**.c)
add_library(cplat_shared SHARED ${LIB_SOURCES})
add_library(cplat_static STATIC ${LIB_SOURCES})
target_link_libraries(cplat_static ctl_static)
target_link_libraries(cplat_shared ctl_shared)

add_executable(cplat_exec ${EXEC_SOURCES})
target_link_libraries(cplat_exec PRIVATE cplat_shared m)

set_target_properties(cplat_shared PROPERTIES OUTPUT_NAME "cplat")
set_target_properties(cplat_static PROPERTIES OUTPUT_NAME "cplat")
set_target_properties(cplat_exec PROPERTIES OUTPUT_NAME "cplat")
