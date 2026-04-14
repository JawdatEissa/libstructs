add_executable(bench_hashmap bench_hashmap.cpp)
target_include_directories(bench_hashmap PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_executable(bench_trie bench_trie.cpp)
target_include_directories(bench_trie PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_executable(bench_lru_cache bench_lru_cache.cpp)
target_include_directories(bench_lru_cache PRIVATE ${CMAKE_SOURCE_DIR}/include)
