cmake_minimum_required(VERSION 3.20)
project(hindustani24_native LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(H24_BUILD_TESTS "Build standalone C++20 engine unit tests" ON)

# 1. h24_core
add_library(h24_core STATIC h24_core/src/h24_core.cpp)
target_include_directories(h24_core PUBLIC h24_core/include)
set_target_properties(h24_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 2. h24_feed_engine
add_library(h24_feed_engine STATIC h24_feed_engine/src/h24_feed_engine.cpp)
target_include_directories(h24_feed_engine PUBLIC h24_feed_engine/include)
target_link_libraries(h24_feed_engine PUBLIC h24_core)
set_target_properties(h24_feed_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 3. h24_search_engine
add_library(h24_search_engine STATIC h24_search_engine/src/h24_search_engine.cpp)
target_include_directories(h24_search_engine PUBLIC h24_search_engine/include)
target_link_libraries(h24_search_engine PUBLIC h24_core)
set_target_properties(h24_search_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 4. h24_content_engine
add_library(h24_content_engine STATIC h24_content_engine/src/h24_content_engine.cpp)
target_include_directories(h24_content_engine PUBLIC h24_content_engine/include)
target_link_libraries(h24_content_engine PUBLIC h24_core)
set_target_properties(h24_content_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 5. h24_media_engine
add_library(h24_media_engine STATIC h24_media_engine/src/h24_media_engine.cpp)
target_include_directories(h24_media_engine PUBLIC h24_media_engine/include)
set_target_properties(h24_media_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 6. h24_cache_engine
add_library(h24_cache_engine STATIC h24_cache_engine/src/h24_cache_engine.cpp)
target_include_directories(h24_cache_engine PUBLIC h24_cache_engine/include)
set_target_properties(h24_cache_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 7. h24_ai_engine (On-device extractive summarizer & topic classifier)
add_library(h24_ai_engine STATIC h24_ai_engine/src/h24_ai_engine.cpp)
target_include_directories(h24_ai_engine PUBLIC h24_ai_engine/include)
target_link_libraries(h24_ai_engine PUBLIC h24_core)
set_target_properties(h24_ai_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

# 8. h24_web_brain / newsBrain C++ engine (copied from YallaNews)
# Collect all .cpp files recursively, excluding cli_main.cpp (has its own main())
# and hybrid_intelligence.cpp (uses <filesystem>, incompatible with Android NDK)
file(GLOB_RECURSE NEWS_BRAIN_SRCS
    h24_web_brain/src/*.cpp
    h24_web_brain/src/**/*.cpp
)
list(FILTER NEWS_BRAIN_SRCS EXCLUDE REGEX "cli_main\.cpp$")
if(ANDROID)
    list(FILTER NEWS_BRAIN_SRCS EXCLUDE REGEX "hybrid_intelligence\.cpp$")
    list(APPEND NEWS_BRAIN_SRCS
        h24_web_brain/src/android_stub/nlp_stub.cpp
    )
endif()

add_library(h24_web_brain STATIC ${NEWS_BRAIN_SRCS})
target_include_directories(h24_web_brain PUBLIC
    h24_web_brain/include
    h24_web_brain/include/yalla
    h24_web_brain/src
    ${CMAKE_SOURCE_DIR}/yalla_engine
)
target_compile_definitions(h24_web_brain PRIVATE NEWSBRAIN_EXPORTS)
if(WIN32)
    target_link_libraries(h24_web_brain PRIVATE winhttp)
endif()
if(ANDROID)
    target_compile_options(h24_web_brain PRIVATE -fms-extensions)
    target_link_libraries(h24_web_brain PRIVATE log android)
endif()
set_target_properties(h24_web_brain PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Unified FFI Shared Library (libh24_ffi.so on Android / h24_ffi.dll on Windows)
add_library(h24_ffi SHARED h24_ffi/src/h24_ffi.cpp)
target_include_directories(h24_ffi PUBLIC h24_ffi/include)
target_compile_definitions(h24_ffi PRIVATE H24_FFI_EXPORTS)
target_link_libraries(h24_ffi PRIVATE
    h24_core
    h24_feed_engine
    h24_search_engine
    h24_content_engine
    h24_media_engine
    h24_cache_engine
    h24_ai_engine
    h24_web_brain
)

if(ANDROID)
    target_link_options(h24_ffi PRIVATE "-Wl,-z,max-page-size=16384" "-Wl,-z,common-page-size=16384")
    target_link_libraries(h24_ffi PRIVATE log android)
endif()

if(WIN32)
    target_link_libraries(h24_ffi PRIVATE winhttp)
    foreach(cfg IN ITEMS Debug Release)
        add_custom_command(TARGET h24_ffi POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:h24_ffi>
                ${CMAKE_SOURCE_DIR}/build/windows/x64/runner/${cfg}/
            COMMENT "Copying libh24_ffi.dll to Flutter runner ${cfg} output"
        )
    endforeach()
endif()

if(H24_BUILD_TESTS AND NOT ANDROID)
    enable_testing()
    add_executable(test_h24_engines tests/test_h24_engines.cpp)
    target_link_libraries(test_h24_engines PRIVATE
        h24_core
        h24_feed_engine
        h24_search_engine
        h24_content_engine
        h24_media_engine
        h24_cache_engine
        h24_ai_engine
        h24_web_brain
        h24_ffi
    )
    add_test(NAME H24EnginesTest COMMAND test_h24_engines)
endif()
