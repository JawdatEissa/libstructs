set(LIBSTRUCTS_TEST_SOURCES
    test_hashmap.cpp
    test_trie.cpp
    test_lru_cache.cpp
    test_ring_buffer.cpp
    test_bst.cpp
    test_heap.cpp
    test_bloom_filter.cpp
)

foreach(src ${LIBSTRUCTS_TEST_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  add_executable(${name} ${src})
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR}/include)
  target_link_libraries(${name} PRIVATE GTest::gtest_main)
endforeach()

include(GoogleTest)
foreach(src ${LIBSTRUCTS_TEST_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  gtest_discover_tests(${name})
endforeach()
