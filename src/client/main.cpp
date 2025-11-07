#include "commandhandler.hpp"
#include "readtaskhandler.hpp"
#include "usersessionmanager.hpp"

#include <arpa/inet.h>
#include <unistd.h>
#include <thread>

using namespace std;
using json = nlohmann::json;

// 主聊天页面程序
void mainMenu(int clientfd, UserSessionManager *userSessionManager)
{
        help();

        char buffer[4096] = {0};
        while (userSessionManager->getIsMainMenuRunning())
        {
                cin.getline(buffer, 4096);
                string commandbuf(buffer);
                string command;  // 存储命令
                int idx = commandbuf.find(":");
                if (-1 == idx)
                {
                        command = commandbuf;
                }
                else
                {
                        command = commandbuf.substr(0, idx);
                }
                auto it = commandHandlerMap.find(command);
                if (it == commandHandlerMap.end())
                {
                        cerr << "invalid input command!" << endl;
                        continue;
                }

                // 调用相应命令的事件处理回调，mainMenu对修改封闭，添加新功能不需要修改该函数
                it->second(
                    userSessionManager, clientfd,
                    commandbuf.substr(
                        idx + 1, commandbuf.size() - idx));  // 调用命令处理方法
        }
}

// 聊天客户端程序实现，main线程用作发送线程，子线程用作接收线程
int main(int argc, char **argv)
{
        if (argc < 3)
        {
                cerr << "command invalid! example: ./ChatClient 127.0.0.1 6000"
                     << endl;
                exit(-1);
        }

        // 解析通过命令行参数传递的ip和port
        char *ip = argv[1];
        uint16_t port = atoi(argv[2]);

        // 创建client端的socket
        int clientfd = socket(AF_INET, SOCK_STREAM, 0);
        if (-1 == clientfd)
        {
                cerr << "socket create error" << endl;
                exit(-1);
        }

        // 填写client需要连接的server信息ip+port
        sockaddr_in server;
        memset(&server, 0, sizeof(sockaddr_in));

        server.sin_family = AF_INET;
        server.sin_port = htons(port);
        server.sin_addr.s_addr = inet_addr(ip);

        // client和server进行连接
        if (-1 == connect(clientfd, (sockaddr *)&server, sizeof(sockaddr_in)))
        {
                cerr << "connect server error" << endl;
                close(clientfd);
                exit(-1);
        }

        auto userSessionManager = UserSessionManager::getInstance();

        // 连接服务器成功，启动接收子线程
        std::thread readTask(readTaskHandler, clientfd, userSessionManager);  // pthread_create
        readTask.detach();                                // pthread_detach

        // main线程用于接收用户输入，负责发送数据
        for (;;)
        {
                // 重新登录或注册
                // 重置会话中的信息
                userSessionManager->resetSession();

                // 显示首页面菜单 登录、注册、退出
                cout << "========================" << endl;
                cout << "1. login" << endl;
                cout << "2. register" << endl;
                cout << "3. quit" << endl;
                cout << "========================" << endl;
                cout << "choice:";
                string s;
                cin >> s;
                int choice = s[0];
                if (choice >= '0' && choice <= '9') choice = choice - '0';
                cin.get();  // 读掉缓冲区残留的回车

                switch (choice)
                {
                        case 1:  // login业务
                        {
                                int id = 0;
                                char pwd[50] = {0};
                                cout << "userid:";
                                cin >> id;
                                cin.get();  // 读掉缓冲区残留的回车
                                cout << "userpassword:";
                                cin.getline(pwd, 50);

                                json js;
                                js["msgid"] = LOGIN_MSG;
                                js["id"] = id;
                                js["password"] = pwd;
                                string request = js.dump();

                                int len = send(clientfd, request.c_str(),
                                               strlen(request.c_str()) + 1, 0);
                                if (len == -1)
                                {
                                        cerr << "send login msg error:"
                                             << request << endl;
                                }

                                sem_wait(
                                    userSessionManager
                                        ->getRwsem());  // 等待信号量，由子线程处理完登录的响应消息后，通知这里

                                if (userSessionManager->getIsLoginSuccess())
                                {
                                        // 进入聊天主菜单页面
                                        userSessionManager
                                            ->setIsMainMenuRunning(true);
                                        mainMenu(clientfd, userSessionManager);
                                }
                        }
                        break;
                        case 2:  // register业务
                        {
                                char name[50] = {0};
                                char pwd[50] = {0};
                                cout << "username:";
                                cin.getline(name, 50);
                                cout << "userpassword:";
                                cin.getline(pwd, 50);

                                json js;
                                js["msgid"] = REG_MSG;
                                js["name"] = name;
                                js["password"] = pwd;
                                string request = js.dump();

                                int len = send(clientfd, request.c_str(),
                                               strlen(request.c_str()) + 1, 0);
                                if (len == -1)
                                {
                                        cerr << "send reg msg error:" << request
                                             << endl;
                                }

                                sem_wait(
                                    userSessionManager
                                        ->getRwsem());  // 等待信号量，子线程处理完注册消息会通知
                        }
                        break;
                        case 3:  // quit业务
                                close(clientfd);
                                exit(0);
                        default:
                                cerr << "invalid input!" << endl;
                                break;
                }
        }

        return 0;
}
