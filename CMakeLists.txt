cmake_minimum_required(VERSION 3.0)
project(chat)

# 使用C++17语法
set(CMAKE_CXX_STANDARD 17)

# 在 build 目录下生成compile_commands.json文件
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 配置编译选项
set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g) # 可进行调试

# 设置可执行文件文件最终存储的路径
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 配置头文件搜索路径
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/include/dto)

include_directories(${PROJECT_SOURCE_DIR}/include/server)
include_directories(${PROJECT_SOURCE_DIR}/include/server/db)
include_directories(${PROJECT_SOURCE_DIR}/include/server/redis)
include_directories(${PROJECT_SOURCE_DIR}/include/server/model)
include_directories(${PROJECT_SOURCE_DIR}/include/server/service)

include_directories(${PROJECT_SOURCE_DIR}/include/client)

include_directories(${PROJECT_SOURCE_DIR}/thirdparty)

# 配置lib库搜索路径
## 

# 指定搜索的子目录
## 测试
if(EXISTS ${PROJECT_SOURCE_DIR}/test)
    # if(EXISTS ${PROJECT_SOURCE_DIR}/test/test_muduo) 
    #     add_subdirectory(test/test_muduo)
    # endif()
    if(EXISTS ${PROJECT_SOURCE_DIR}/test/test_sql) 
        add_subdirectory(test/test_sql)
    endif()
endif()

## 源文件
add_subdirectory(${PROJECT_SOURCE_DIR}/src)


