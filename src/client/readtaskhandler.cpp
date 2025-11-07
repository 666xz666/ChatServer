#include "readtaskhandler.hpp"

#include <sys/socket.h>
#include <unistd.h>

using namespace nlohmann;
using namespace std;

// 显示当前登录成功用户的基本信息
void showCurrentUserData(UserSessionManager *userSessionManager)
{
        cout << "======================login user======================"
             << endl;
        userSessionManager->accessCurrentUser([&](User &user) {
                cout << "current login user => id:" << user.getId()
                     << " name:" << user.getName() << endl;
        });
        cout << "----------------------friend list---------------------"
             << endl;

        userSessionManager->accessCurrentUserFriendList(
            [&](vector<User> &friendList) {
                    if (!friendList.empty())
                    {
                            for (User &user : friendList)
                            {
                                    cout << user.getId() << " "
                                         << user.getName() << " "
                                         << user.getState() << endl;
                            }
                    }
            });
        cout << "----------------------group list----------------------"
             << endl;
        userSessionManager->accessCurrentUserGroupList(
            [&](vector<Group> &groupList) {
                    if (!groupList.empty())
                    {
                            for (Group &group : groupList)
                            {
                                    cout << "群：" << group.getId() << " "
                                         << group.getGroupName() << " "
                                         << group.getGroupDesc() << endl;
                                    cout << "用户列表： " << endl;
                                    for (GroupUser &user : group.getUsers())
                                    {
                                            cout << user.getId() << " "
                                                 << user.getName() << " "
                                                 << user.getState() << " "
                                                 << user.getRole() << endl;
                                    }
                            }
                    }
            });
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
void doLoginResponse(json &responsejs, UserSessionManager *userSessionManager)
{
        if (0 != responsejs["errno"].get<int>())  // 登录失败
        {
                cerr << responsejs["errmsg"] << endl;
        }
        else  // 登录成功
        {
                // 记录当前用户的id和name
                userSessionManager->accessCurrentUser([&](User &user) {
                        user.setId(responsejs["id"].get<int>());
                        user.setName(responsejs["name"]);
                });

                // 记录当前用户的好友列表信息
                userSessionManager->accessCurrentUserFriendList(
                    [&](vector<User> &friendList) {
                            if (responsejs.contains("friends"))
                            {
                                    // 初始化
                                    friendList.clear();

                                    vector<string> vec = responsejs["friends"];
                                    for (string &str : vec)
                                    {
                                            json js = json::parse(str);
                                            User user;
                                            user.setId(js["id"].get<int>());
                                            user.setName(js["name"]);
                                            user.setState(js["state"]);
                                            friendList.push_back(user);
                                    }
                            }
                    });

                // 记录当前用户的群组列表信息
                userSessionManager->accessCurrentUserGroupList(
                    [&](vector<Group> &groupList) {
                            if (responsejs.contains("groups"))
                            {
                                    // 初始化
                                    groupList.clear();

                                    vector<string> vec1 = responsejs["groups"];
                                    for (string &groupstr : vec1)
                                    {
                                            json grpjs = json::parse(groupstr);
                                            Group group;
                                            group.setId(grpjs["id"].get<int>());
                                            group.setGroupName(
                                                grpjs["groupname"]);
                                            group.setGroupDesc(
                                                grpjs["groupdesc"]);

                                            vector<string> vec2 =
                                                grpjs["users"];
                                            for (string &userstr : vec2)
                                            {
                                                    GroupUser user;
                                                    json js =
                                                        json::parse(userstr);
                                                    user.setId(
                                                        js["id"].get<int>());
                                                    user.setName(js["name"]);
                                                    user.setState(js["state"]);
                                                    user.setRole(js["role"]);
                                                    group.getUsers().push_back(
                                                        user);
                                            }

                                            groupList.push_back(group);
                                    }
                            }
                    });

                // 显示登录用户的基本信息
                showCurrentUserData(userSessionManager);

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

                userSessionManager->setIsLoginSuccess(true);
        }
}

// 子线程 - 接收线程
void readTaskHandler(int clientfd, UserSessionManager *userSessionManager)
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
                        doLoginResponse(
                            js, userSessionManager);  // 处理登录响应的业务逻辑
                        sem_post(
                            userSessionManager
                                ->getRwsem());  // 通知主线程，登录结果处理完成
                        continue;
                }

                if (REG_MSG_ACK == msgtype)
                {
                        doRegResponse(js);
                        sem_post(
                            userSessionManager
                                ->getRwsem());  // 通知主线程，注册结果处理完成
                        continue;
                }
        }
}