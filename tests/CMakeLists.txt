include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.13.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(slist_tests
  slist_test.cpp
)

target_link_libraries(slist_tests PRIVATE gtest_main slist_pmr)
target_include_directories(slist_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

include(GoogleTest)
gtest_discover_tests(slist_tests)
