#ifndef GROUP_H
#define GROUP_H

#include <string>
#include <vector>

#include "groupuser.hpp"

// 群组ORM类
class Group
{
       public:
        Group(int id = -1, std::string groupName = "",
              std::string groupDescription = "")
        {
                this->id = id;
                this->groupName = groupName;
                this->groupDescription = groupDescription;
        }
        // Getters and Setters
        int getId() { return id; }
        void setId(int id) { this->id = id; }
        std::string getGroupName() { return groupName; }
        void setGroupName(std::string groupName)
        {
                this->groupName = groupName;
        }
        std::string getGroupDesc() { return groupDescription; }
        void setGroupDesc(std::string groupDescription)
        {
                this->groupDescription = groupDescription;
        }
        std::vector<GroupUser>& getUsers() { return users; }

       private:
        int id;
        std::string groupName;
        std::string groupDescription;
        std::vector<GroupUser> users;
};
#endif