#include "client.hpp"

// 获取系统时间（聊天信息需要添加时间信息）
std::string getCurrentTime();

// 系统支持的客户端命令列表
const std::unordered_map<std::string, std::string> commandMap = {
    {"help", "显示所有支持的命令，格式help"},
    {"chat", "一对一聊天，格式chat:friendid:message"},
    {"addfriend", "添加好友，格式addfriend:friendid"},
    {"creategroup", "创建群组，格式creategroup:groupname:groupdesc"},
    {"addgroup", "加入群组，格式addgroup:groupid"},
    {"groupchat", "群聊，格式groupchat:groupid:message"},
    {"loginout", "注销，格式loginout"}};

// "help" command handler
void help(int fd = 0, std::string str = "");
// "chat" command handler
void chat(int, std::string);
// "addfriend" command handler
void addfriend(int, std::string);
// "creategroup" command handler
void creategroup(int, std::string);
// "addgroup" command handler
void addgroup(int, std::string);
// "groupchat" command handler
void groupchat(int, std::string);
// "loginout" command handler
void loginout(int, std::string);

// 注册系统支持的客户端命令处理
const std::unordered_map<std::string, std::function<void(int, std::string)>>
    commandHandlerMap = {{"help", help},           {"chat", chat},
                         {"addfriend", addfriend}, {"creategroup", creategroup},
                         {"addgroup", addgroup},   {"groupchat", groupchat},
                         {"loginout", loginout}};

