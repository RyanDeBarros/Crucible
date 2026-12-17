include(FetchContent)

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG        v3.4.0
)

FetchContent_MakeAvailable(tomlplusplus)

add_library(crucible_core STATIC)
add_library(crucible::core ALIAS crucible_core)

target_include_directories(crucible_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(crucible_core
    PUBLIC
        cxx_std_23
)

target_link_libraries(crucible_core
    PRIVATE
        tomlplusplus::tomlplusplus
)

target_compile_definitions(crucible_core
    PUBLIC
        REFLECTOR_ERROR=crucible::core::Error
        REFLECTOR_ERROR_INCLUDE=crucible/core/util/error.hpp
)

add_subdirectory(include/external)
add_subdirectory(include/crucible/core)
add_subdirectory(src)
