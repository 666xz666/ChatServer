#ifndef USER_H
#define USER_H

#include <string>

#include "public.hpp"
using namespace std;

// 用户ORM（Object-Relational Mapping）
class User
{
       public:
        // 构造函数
        User(int id = -1, string name = "", string password = "",
             string state = string(enum_name(OFFLINE)))
            : id(id), name(name), password(password), state(state)
        {
        }

        // getter方法
        int getId() const { return id; }
        string getName() const { return name; }
        string getPassword() const { return password; }
        string getState() const { return state; }
        string getRole() const { return role; }

        // setter方法
        void setId(const int id) { this->id = id; }
        void setName(const string& name) { this->name = name; }
        void setPassword(const string& password) { this->password = password; }
        void setState(const string& state) { this->state = state; }
        void setRole(const string& role) { this->role = role; }

       private:
        int id;
        string name;
        string password;
        string state;

        string role;
};

#endif