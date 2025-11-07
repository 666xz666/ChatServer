#ifndef USERSESSIONMANAGER_H
#define USERSESSIONMANAGER_H

#include <mutex>
#include <semaphore.h>
#include <atomic>
#include <functional>

#include "group.hpp"
#include "json.hpp"
#include "public.hpp"
#include "user.hpp"

class UserSessionManager
{
       public:
        static UserSessionManager* getInstance();

        void resetSession();

        sem_t* getRwsem();
        std::atomic_bool& getIsLoginSuccess();
        void setIsLoginSuccess(bool val);
        std::atomic_bool& getIsMainMenuRunning();
        void setIsMainMenuRunning(bool val);

        void accessCurrentUser(std::function<void(User&)> fn);

        void accessCurrentUserFriendList(
            std::function<void(std::vector<User>&)> fn);

        void accessCurrentUserGroupList(
            std::function<void(std::vector<Group>&)> fn);

       private:
        UserSessionManager();
        ~UserSessionManager();

        // 记录当前系统登录的用户信息
        User _currentUser;
        std::mutex _userLock;
        // 记录当前登录用户的好友列表信息
        std::vector<User> _currentUserFriendList;
        std::mutex _friendListLock;
        // 记录当前登录用户的群组列表信息
        std::vector<Group> _currentUserGroupList;
        std::mutex _groupListLock;

        // 用于读写线程之间的通信的信号量（不需要额外加锁）
        sem_t* _rwsem;
        // 控制主菜单页面程序
        std::atomic_bool _isMainMenuRunning;
        // 记录登录状态 atomic_bool保证其修改操作的原子性
        std::atomic_bool _isLoginSuccess;
};

#endif