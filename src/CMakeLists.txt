set(target ${MP2_LIBRARY})

file(GLOB hdrs "${MP2_INCLUDE}/*.h*")
file(GLOB srcs "*.cpp")

add_library(${target} STATIC ${srcs} ${hdrs})
target_include_directories(${target} PUBLIC "${MP2_INCLUDE}")
target_compile_options(${target} PRIVATE ${MP2_WARNINGS})
