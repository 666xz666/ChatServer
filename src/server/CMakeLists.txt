aux_source_directory(. SRC_LIST) # aux和set参数位置不一样

add_executable(ChatServer ${SRC_LIST})
target_link_libraries(ChatServer muduo_net muduo_base pthread)