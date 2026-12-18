cmake_minimum_required(VERSION 3.28.3)
if(TUI)
  project(estimator-tui LANGUAGES CXX)
else()
  project(Estimator LANGUAGES CXX)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(wxBUILD_SHARED OFF CACHE BOOL "" FORCE)
set(wxBUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(wxBUILD_TESTS OFF CACHE BOOL "" FORCE)

include(FetchContent)

if(TUI)
  FetchContent_Declare(ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v7.0.3
  )
  FetchContent_MakeAvailable(ftxui)
else()
  FetchContent_Declare(
    wxWidgets
    GIT_REPOSITORY https://github.com/wxWidgets/wxWidgets.git
    GIT_TAG v3.4.0
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(wxWidgets)
endif()

FetchContent_Declare(
  json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

if(TUI)
  add_executable(${PROJECT_NAME} src/tui.cpp)
else()
  if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 src/gui.cpp)
  else()
    add_executable(${PROJECT_NAME} src/gui.cpp)
  endif()
endif()

if(TUI)
  target_link_libraries(${PROJECT_NAME} PRIVATE ftxui::ftxui nlohmann_json::nlohmann_json)
else()
  target_link_libraries(${PROJECT_NAME} PRIVATE wx::core wx::base nlohmann_json::nlohmann_json)
endif()

if(MINGW)
  target_link_options(${PROJECT_NAME} PRIVATE -static-libgcc -static-libstdc++ -static)
endif()

if(MINGW AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 14)
  target_link_options(${PROJECT_NAME} PRIVATE -Wl,--allow-multiple-definition)
endif()

if(WIN32 AND NOT TUI)
  target_sources(${PROJECT_NAME} PRIVATE app.rc)
endif()

add_subdirectory(src)
