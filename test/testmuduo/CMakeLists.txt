
# include_directories()
# link_directories()

# 设置可执行文件最后放置的目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin) 

set(SRC_LIST ./test_muduo.cpp)

# 生成可执行文件 即-o后的参数
add_executable(server ${SRC_LIST})

# 链接库 -l
target_link_libraries(server muduo_net muduo_base pthread)