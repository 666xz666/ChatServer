#include "readtaskhandler.hpp"

#include "client.hpp"

using namespace nlohmann;
using namespace std;

// 显示当前登录成功用户的基本信息
void showCurrentUserData()
{
        cout << "======================login user======================"
             << endl;
        cout << "current login user => id:" << get_g_currentUser().getId()
             << " name:" << get_g_currentUser().getName() << endl;
        cout << "----------------------friend list---------------------"
             << endl;
        if (!get_g_currentUserFriendList().empty())
        {
                for (User &user : get_g_currentUserFriendList())
                {
                        cout << user.getId() << " " << user.getName() << " "
                             << user.getState() << endl;
                }
        }
        cout << "----------------------group list----------------------"
             << endl;
        if (!get_g_currentUserGroupList().empty())
        {
                for (Group &group : get_g_currentUserGroupList())
                {
                        cout << "群：" << group.getId() << " "
                             << group.getGroupName() << " "
                             << group.getGroupDesc() << endl;
                        cout << "用户列表： " << endl;
                        for (GroupUser &user : group.getUsers())
                        {
                                cout << user.getId() << " " << user.getName()
                                     << " " << user.getState() << " "
                                     << user.getRole() << endl;
                        }
                }
        }
        cout << "======================================================"
             << endl;
}

// 处理注册的响应逻辑
void doRegResponse(json &responsejs)
{
        if (0 != responsejs["errno"].get<int>())  // 注册失败
        {
                cerr << "name is already exist, register error!" << endl;
        }
        else  // 注册成功
        {
                cout << "name register success, userid is " << responsejs["id"]
                     << ", do not forget it!" << endl;
        }
}

// 处理登录的响应逻辑
void doLoginResponse(json &responsejs)
{
        if (0 != responsejs["errno"].get<int>())  // 登录失败
        {
                cerr << responsejs["errmsg"] << endl;
                set_g_isLoginSuccess(false);
        }
        else  // 登录成功
        {
                // 记录当前用户的id和name
                get_g_currentUser().setId(responsejs["id"].get<int>());
                get_g_currentUser().setName(responsejs["name"]);

                // 记录当前用户的好友列表信息
                if (responsejs.contains("friends"))
                {
                        // 初始化
                        get_g_currentUserFriendList().clear();

                        vector<string> vec = responsejs["friends"];
                        for (string &str : vec)
                        {
                                json js = json::parse(str);
                                User user;
                                user.setId(js["id"].get<int>());
                                user.setName(js["name"]);
                                user.setState(js["state"]);
                                get_g_currentUserFriendList().push_back(user);
                        }
                }

                // 记录当前用户的群组列表信息
                if (responsejs.contains("groups"))
                {
                        // 初始化
                        get_g_currentUserGroupList().clear();

                        vector<string> vec1 = responsejs["groups"];
                        for (string &groupstr : vec1)
                        {
                                json grpjs = json::parse(groupstr);
                                Group group;
                                group.setId(grpjs["id"].get<int>());
                                group.setGroupName(grpjs["groupname"]);
                                group.setGroupDesc(grpjs["groupdesc"]);

                                vector<string> vec2 = grpjs["users"];
                                for (string &userstr : vec2)
                                {
                                        GroupUser user;
                                        json js = json::parse(userstr);
                                        user.setId(js["id"].get<int>());
                                        user.setName(js["name"]);
                                        user.setState(js["state"]);
                                        user.setRole(js["role"]);
                                        group.getUsers().push_back(user);
                                }

                                get_g_currentUserGroupList().push_back(group);
                        }
                }

                // 显示登录用户的基本信息
                showCurrentUserData();

                // 显示当前用户的离线消息  个人聊天信息或者群组消息
                if (responsejs.contains("offlinemsgs"))
                {
                        vector<string> vec = responsejs["offlinemsgs"];
                        for (string &str : vec)
                        {
                                json js = json::parse(str);
                                // time + [id] + name + " said: " + xxx
                                if (ONE_CHAT_MSG == js["msgid"].get<int>())
                                {
                                        cout << js["time"].get<string>() << " ["
                                             << js["id"] << "]"
                                             << js["name"].get<string>()
                                             << " said: "
                                             << js["msg"].get<string>() << endl;
                                }
                                else
                                {
                                        cout << "群消息[" << js["groupid"]
                                             << "]:" << js["time"].get<string>()
                                             << " [" << js["id"] << "]"
                                             << js["name"].get<string>()
                                             << " said: "
                                             << js["msg"].get<string>() << endl;
                                }
                        }
                }

                set_g_isLoginSuccess(true);
        }
}

// 子线程 - 接收线程
void readTaskHandler(int clientfd)
{
        for (;;)
        {
                char buffer[4096] = {0};
                int len = recv(clientfd, buffer, 4096, 0);  // 阻塞了
                if (-1 == len || 0 == len)
                {
                        close(clientfd);
                        exit(-1);
                }

                // DEBUG
                string str = string(buffer);
                cout << "[DEBUG] response json: " << str << "[DEBUG END]"
                     << endl;

                // 接收ChatServer转发的数据，反序列化生成json数据对象
                json js = json::parse(buffer);
                int msgtype = js["msgid"].get<int>();
                if (ONE_CHAT_MSG == msgtype)
                {
                        cout << js["time"].get<string>() << " [" << js["id"]
                             << "]" << js["name"].get<string>()
                             << " said: " << js["msg"].get<string>() << endl;
                        continue;
                }

                if (GROUP_CHAT_MSG == msgtype)
                {
                        cout << "群消息[" << js["groupid"]
                             << "]:" << js["time"].get<string>() << " ["
                             << js["id"] << "]" << js["name"].get<string>()
                             << " said: " << js["msg"].get<string>() << endl;
                        continue;
                }

                if (LOGIN_MSG_ACK == msgtype)
                {
                        doLoginResponse(js);  // 处理登录响应的业务逻辑
                        sem_post(get_rwsem());  // 通知主线程，登录结果处理完成
                        continue;
                }

                if (REG_MSG_ACK == msgtype)
                {
                        doRegResponse(js);
                        sem_post(get_rwsem());  // 通知主线程，注册结果处理完成
                        continue;
                }
        }
}