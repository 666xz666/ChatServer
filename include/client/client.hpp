
#include <arpa/inet.h>
#include <netinet/in.h>
#include <semaphore.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <atomic>
#include <ctime>
#include <functional>
#include <iostream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "group.hpp"
#include "json.hpp"
#include "public.hpp"
#include "user.hpp"

// TODO: 重构 临时接口
User& get_g_currentUser();
void set_isMainMenuRunning(bool);
std::vector<User>& get_g_currentUserFriendList();
std::vector<Group>& get_g_currentUserGroupList();
sem_t* get_rwsem();
void set_g_isLoginSuccess(bool f);
// END OF 临时接口