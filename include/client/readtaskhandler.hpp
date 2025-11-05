#include "json.hpp"

// 显示当前登录成功用户的基本信息
void showCurrentUserData();
// 处理注册的响应逻辑
void doRegResponse(nlohmann::json &responsejs);
// 处理登录的响应逻辑
void doLoginResponse(nlohmann::json &responsejs);
// 子线程 - 接收线程
void readTaskHandler(int clientfd);