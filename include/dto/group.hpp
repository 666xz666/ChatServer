#ifndef GROUP_H
#define GROUP_H

#include <string>
#include <vector>

#include "user.hpp"
using namespace std;

// 群组ORM类
class Group
{
       public:
        Group(int id = -1, string groupName = "", string groupDescription = "")
        {
                this->id = id;
                this->groupName = groupName;
                this->groupDescription = groupDescription;
        }
        // Getters and Setters
        int getId() { return id; }
        void setId(int id) { this->id = id; }
        string getGroupName() { return groupName; }
        void setGroupName(string groupName) { this->groupName = groupName; }
        string getGroupDescription() { return groupDescription; }
        void setGroupDescription(string groupDescription)
        {
                this->groupDescription = groupDescription;
        }
        vector<User> getUsers() { return users; }

       private:
        int id;
        string groupName;
        string groupDescription;
        vector<User> users;
};
#endif