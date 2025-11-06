#include "commandhandler.hpp"

#include <sys/socket.h>

#include <iostream>
#include <json.hpp>

#include "public.hpp"

using namespace std;
using namespace nlohmann;

// 获取系统时间（聊天信息需要添加时间信息）
string getCurrentTime()
{
        auto tt = std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now());
        struct tm *ptm = localtime(&tt);
        char date[60] = {0};
        sprintf(date, "%d-%02d-%02d %02d:%02d:%02d", (int)ptm->tm_year + 1900,
                (int)ptm->tm_mon + 1, (int)ptm->tm_mday, (int)ptm->tm_hour,
                (int)ptm->tm_min, (int)ptm->tm_sec);
        return std::string(date);
}

// "help" command handler
void help(int, string)
{
        cout << "show command list >>> " << endl;
        for (auto &p : commandMap)
        {
                cout << p.first << " : " << p.second << endl;
        }
        cout << endl;
}
// "addfriend" command handler
void addfriend(int clientfd, string str)
{
        int friendid = atoi(str.c_str());
        json js;
        js["msgid"] = ADD_FRIEND_MSG;
        js["id"] = get_g_currentUser().getId();
        js["friendid"] = friendid;
        string buffer = js.dump();

        // DEBUG
        string _str = string(buffer);
        cout << "[DEBUG] response json: " << _str << "[DEBUG END]" << endl;

        int len = send(clientfd, buffer.c_str(), strlen(buffer.c_str()) + 1, 0);
        if (-1 == len)
        {
                cerr << "send addfriend msg error -> " << buffer << endl;
        }
}
// "chat" command handler
void chat(int clientfd, string str)
{
        int idx = str.find(":");  // friendid:message
        if (-1 == idx)
        {
                cerr << "chat command invalid!" << endl;
                return;
        }

        int friendid = atoi(str.substr(0, idx).c_str());
        string message = str.substr(idx + 1, str.size() - idx);

        json js;
        js["msgid"] = ONE_CHAT_MSG;
        js["id"] = get_g_currentUser().getId();
        js["name"] = get_g_currentUser().getName();
        js["toid"] = friendid;
        js["msg"] = message;
        js["time"] = getCurrentTime();
        string buffer = js.dump();

        int len = send(clientfd, buffer.c_str(), strlen(buffer.c_str()) + 1, 0);
        if (-1 == len)
        {
                cerr << "send chat msg error -> " << buffer << endl;
        }
}
// "creategroup" command handler  groupname:groupdesc
void creategroup(int clientfd, string str)
{
        int idx = str.find(":");
        if (-1 == idx)
        {
                cerr << "creategroup command invalid!" << endl;
                return;
        }

        string groupname = str.substr(0, idx);
        string groupdesc = str.substr(idx + 1, str.size() - idx);

        json js;
        js["msgid"] = CREATE_GROUP_MSG;
        js["id"] = get_g_currentUser().getId();
        js["groupname"] = groupname;
        js["groupdesc"] = groupdesc;
        string buffer = js.dump();

        int len = send(clientfd, buffer.c_str(), strlen(buffer.c_str()) + 1, 0);
        if (-1 == len)
        {
                cerr << "send creategroup msg error -> " << buffer << endl;
        }
}
// "addgroup" command handler
void addgroup(int clientfd, string str)
{
        int groupid = atoi(str.c_str());
        json js;
        js["msgid"] = JOIN_GROUP_MSG;
        js["id"] = get_g_currentUser().getId();
        js["groupid"] = groupid;
        string buffer = js.dump();

        int len = send(clientfd, buffer.c_str(), strlen(buffer.c_str()) + 1, 0);
        if (-1 == len)
        {
                cerr << "send addgroup msg error -> " << buffer << endl;
        }
}
// "groupchat" command handler   groupid:message
void groupchat(int clientfd, string str)
{
        int idx = str.find(":");
        if (-1 == idx)
        {
                cerr << "groupchat command invalid!" << endl;
                return;
        }

        int groupid = atoi(str.substr(0, idx).c_str());
        string message = str.substr(idx + 1, str.size() - idx);

        json js;
        js["msgid"] = GROUP_CHAT_MSG;
        js["id"] = get_g_currentUser().getId();
        js["name"] = get_g_currentUser().getName();
        js["groupid"] = groupid;
        js["msg"] = message;
        js["time"] = getCurrentTime();
        string buffer = js.dump();

        int len = send(clientfd, buffer.c_str(), strlen(buffer.c_str()) + 1, 0);
        if (-1 == len)
        {
                cerr << "send groupchat msg error -> " << buffer << endl;
        }
}
// "loginout" command handler
void loginout(int clientfd, string)
{
        json js;
        js["msgid"] = LOGOUT_MSG;
        js["id"] = get_g_currentUser().getId();
        string buffer = js.dump();

        int len = send(clientfd, buffer.c_str(), strlen(buffer.c_str()) + 1, 0);
        if (-1 == len)
        {
                cerr << "send logout msg error -> " << buffer << endl;
        }
        else
        {
                set_isMainMenuRunning(false);
        }
}