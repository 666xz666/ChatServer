#ifndef READTASKHANDLER_H
#define READTASKHANDLER_H

#include "json.hpp"
#include "usersessionmanager.hpp"

// 工作于子线程，负责socket读取任务
void readTaskHandler(int clientfd, UserSessionManager *userSessionManager);

#endif