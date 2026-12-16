target_sources(crucible_gui
    PRIVATE
        app_data.cpp
        gui_state.cpp
        main.cpp
        main_window.cpp
)

add_subdirectory(dialogs)
add_subdirectory(panels)
add_subdirectory(storage)
add_subdirectory(util)
