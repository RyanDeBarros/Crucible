target_sources(crucible_gui
    PRIVATE
        gui_state.hpp
        main_window.hpp
)

add_subdirectory(dialogs)
add_subdirectory(panels)
add_subdirectory(storage)
add_subdirectory(util)
