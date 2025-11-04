#ifndef USER_H
#define USER_H

#include <string>

#include "public.hpp"

// 用户ORM（Object-Relational Mapping）
class User
{
       public:
        // 构造函数
        User(int id = -1, std::string name = "", std::string password = "",
             std::string state = std::string(magic_enum::enum_name(OFFLINE)))
            : id(id), name(name), password(password), state(state)
        {
        }

        // getter方法
        int getId() const { return id; }
        std::string getName() const { return name; }
        std::string getPassword() const { return password; }
        std::string getState() const { return state; }
        std::string getRole() const { return role; }

        // setter方法
        void setId(const int id) { this->id = id; }
        void setName(const std::string& name) { this->name = name; }
        void setPassword(const std::string& password)
        {
                this->password = password;
        }
        void setState(const std::string& state) { this->state = state; }
        void setRole(const std::string& role) { this->role = role; }

       private:
        int id;
        std::string name;
        std::string password;
        std::string state;

        std::string role;
};

#endif