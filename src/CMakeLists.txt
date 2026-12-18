if(TUI)
  target_sources(${PROJECT_NAME} PRIVATE
    observer.cpp
    model.cpp
    tui.cpp)
else()
  target_sources(${PROJECT_NAME} PRIVATE
    observer.cpp
    model.cpp
    gui.cpp)
endif()
