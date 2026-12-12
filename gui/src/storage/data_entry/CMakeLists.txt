target_sources(crucible_gui
    PRIVATE
        data_entry_widget.cpp
        bool_data_entry.cpp
        int_data_entry.cpp
        float_data_entry.cpp
        string_data_entry.cpp
        pointer_data_entry.cpp
        enum_data_entry.cpp
        list_data_entry.cpp
        set_data_entry.cpp
        map_data_entry.cpp
        struct_data_entry.cpp
        joker_data_entry.cpp
)

target_compile_options(crucible_gui PRIVATE
    "$<$<CXX_COMPILER_ID:MSVC>:/bigobj>"
)
