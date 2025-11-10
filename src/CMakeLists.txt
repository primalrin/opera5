add_library(slist_pmr INTERFACE)

target_include_directories(slist_pmr INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_features(slist_pmr INTERFACE cxx_std_17)
