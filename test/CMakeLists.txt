set(target ${MP2_TESTS})

file(GLOB hdrs "*.h*")
file(GLOB srcs "*.cpp")

add_executable(${target} ${srcs} ${hdrs})
target_link_libraries(${target} gtest ${MP2_LIBRARY})
target_compile_options(${target} PRIVATE ${MP2_WARNINGS})

add_test(NAME ${target} COMMAND ${target})
