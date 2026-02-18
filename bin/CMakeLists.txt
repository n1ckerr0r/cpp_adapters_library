add_executable(${PROJECT_NAME} main.cpp
        ../lib/linkedlist.h
        ../lib/filter.h
        ../lib/drop_nullopt.h
        ../lib/join.h
        ../lib/dir.h
        ../lib/openfiles.h
        ../lib/out.h
        ../lib/aggregate_by_key.h
        ../lib/split_expected.h
)

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR})
