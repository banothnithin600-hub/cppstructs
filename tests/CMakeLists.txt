include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Windows/MSVC compatibility, harmless elsewhere.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(cppstructs_tests
    test_dsu.cpp
    test_trie.cpp
    test_min_heap.cpp
)
target_link_libraries(cppstructs_tests PRIVATE cppstructs GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(cppstructs_tests)
