target_sources(crucible_gui
    PRIVATE
        app_data.hpp
        gui_state.hpp
        main_window.hpp
)

add_subdirectory(dialogs)
add_subdirectory(panels)
add_subdirectory(storage)
add_subdirectory(util)
