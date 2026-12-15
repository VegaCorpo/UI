cmake_minimum_required(VERSION 3.14)

project(orbital_ui VERSION 0.2.1)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
set(CMAKE_CXX_STANDARD 20 CACHE STRING "C++ standard")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CPM_USE_LOCAL_PACKAGES ON)

include(cmake/CPM.cmake)
CPMUsePackageLock(package-lock.cmake)
CPMGetPackage("ImGui")
CPMGetPackage("Common")


# --- Choose Backend ---
set(ORBITAL_UI_BACKEND "OPENGL" CACHE STRING "Backend graphique utilisé par le plugin UI")
set_property(CACHE ORBITAL_UI_BACKEND PROPERTY STRINGS "OPENGL" "NONE")

if (ORBITAL_UI_BACKEND STREQUAL "OPENGL")
    CPMGetPackage("glfw")
    find_package(OpenGL REQUIRED)
endif()

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release")
endif()

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    if (MSVC)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /Zi /Od")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /DEBUG")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g3 -O0")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -g3 -O0")
    endif()
endif()

if (CMAKE_BUILD_TYPE STREQUAL "Asan")
    if (MSVC)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /Zi /Od")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /DEBUG")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g3 -O0 -fsanitize=address")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -g3 -O0 -fsanitize=address")
    endif()
endif()

set(IMGUI_CORE_SOURCES
    ${CPM_PACKAGE_imgui_SOURCE_DIR}/imgui.cpp
    ${CPM_PACKAGE_imgui_SOURCE_DIR}/imgui_draw.cpp
    ${CPM_PACKAGE_imgui_SOURCE_DIR}/imgui_tables.cpp
    ${CPM_PACKAGE_imgui_SOURCE_DIR}/imgui_widgets.cpp
)

if (ORBITAL_UI_BACKEND STREQUAL "OPENGL")
    list(APPEND IMGUI_CORE_SOURCES
        ${CPM_PACKAGE_imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
        ${CPM_PACKAGE_imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    )
endif()

add_library(imgui_core SHARED ${IMGUI_CORE_SOURCES})

add_library(orbital_ui SHARED
    src/UIEngineExtern.cpp
    src/UIEngine.cpp
    src/ImGUILayer.cpp
    src/VisibilitySettings.cpp
    templates/BaseTemplateContent.cpp
    templates/TemplateContentFactory.cpp
    templates/lib/InfoInterfaceContent.cpp
    templates/lib/MainInterfaceContent.cpp
    templates/lib/TimeInterfaceContent.cpp
    templates/lib/LoadInterfaceContent.cpp
    templates/lib/SaveInterfaceContent.cpp
    preset/PresetLoader.cpp
)

target_compile_definitions(orbital_ui PRIVATE
    ORBITAL_MODULE_NAME="${PROJECT_NAME}"
    ORBITAL_MODULE_VERSION="${PROJECT_VERSION}"
)

if (ORBITAL_UI_BACKEND STREQUAL "OPENGL")
    target_link_libraries(imgui_core PUBLIC glfw OpenGL::GL)
    target_compile_definitions(orbital_ui PRIVATE ORBITAL_UI_BACKEND_OPENGL)
endif()

CPMAddPackage("gh:nlohmann/json@3.11.3")
target_link_libraries(orbital_ui PRIVATE nlohmann_json::nlohmann_json)

target_link_libraries(orbital_ui PRIVATE imgui_core Common)

target_compile_definitions(orbital_ui PRIVATE
    ORBITAL_MODULE_NAME="${PROJECT_NAME}"
    ORBITAL_MODULE_VERSION="${PROJECT_VERSION}"
)

target_include_directories(imgui_core PUBLIC
    ${CPM_PACKAGE_imgui_SOURCE_DIR}
    ${CPM_PACKAGE_imgui_SOURCE_DIR}/backends
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/templates
    ${CMAKE_CURRENT_SOURCE_DIR}/preset
    ${CPM_PACKAGE_rlImGui_SOURCE_DIR}
    ${Common_SOURCE_DIR}
    ${Common_SOURCE_DIR}/include
)

if(WIN32)
    target_compile_definitions(orbital_ui PRIVATE NOGDI NOUSER WIN32_LEAN_AND_MEAN)

    set(PROJECT_DIR ${CMAKE_SOURCE_DIR})
    set(BUILD_DIR ${CMAKE_BINARY_DIR})
    set(UI_DIR "${BUILD_DIR}/ui/${CMAKE_BUILD_TYPE}")

    set(TARGET_DIR "${PROJECT_DIR}")
endif()
