#include "usersessionmanager.hpp"

using namespace std;

UserSessionManager::UserSessionManager()
{
        // 初始化读写线程通信用的信号量
        _rwsem = new sem_t;
        sem_init(_rwsem, 0, 0);

        // 一开始没登录
        _isLoginSuccess = false;
        // 登录成功后才启动主菜单
        _isMainMenuRunning = false;
}
UserSessionManager::~UserSessionManager() { sem_destroy(_rwsem); }

UserSessionManager* UserSessionManager::getInstance()
{
        static UserSessionManager userSessionManager;
        return &userSessionManager;
}

void UserSessionManager::resetSession()
{
        // 只被主线程调用，不需要加锁
        _currentUser = User();
        _currentUserFriendList.clear();
        _currentUserGroupList.clear();

        // 一开始没登录
        _isLoginSuccess = false;
        // 登录成功后才启动主菜单
        _isMainMenuRunning = false;

        // ! : 信号量 _rwsem不用重置
}

sem_t* UserSessionManager::getRwsem() { return _rwsem; }

std::atomic_bool& UserSessionManager::getIsLoginSuccess()
{
        return _isLoginSuccess;
}

void UserSessionManager::setIsLoginSuccess(bool val) { _isLoginSuccess = val; }

std::atomic_bool& UserSessionManager::getIsMainMenuRunning()
{
        return _isMainMenuRunning;
}

void UserSessionManager::setIsMainMenuRunning(bool val)
{
        _isMainMenuRunning = val;
}

void UserSessionManager::accessCurrentUser(std::function<void(User&)> fn)
{
        lock_guard<mutex> lock(_userLock);
        fn(_currentUser);
}

void UserSessionManager::accessCurrentUserFriendList(
    std::function<void(std::vector<User>&)> fn)
{
        lock_guard<mutex> lock(_friendListLock);
        fn(_currentUserFriendList);
}

void UserSessionManager::accessCurrentUserGroupList(
    std::function<void(std::vector<Group>&)> fn)
{
        lock_guard<mutex> lock(_groupListLock);
        fn(_currentUserGroupList);
}