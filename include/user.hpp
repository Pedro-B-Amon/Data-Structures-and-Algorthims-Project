#include <vector>
#include <string>
#include <map>
#include <cstdint>
#include <iostream>


//User data structure, recursive data structure that constains a map of friends along with the attributes affilated with a user.
struct User{
    uint64_t id; // user ID used for indetification of the user in the graph class
    std::map<uint64_t, User> friends_map; // map of friends, key is the user id and value is the user
    std::vector<std::string> attributes; // vector of attributes associated with the user
};

inline std::ostream& operator<<(std::ostream& os, const User& user) {
    os << "User ID: " << user.id << std::endl;
    os << "Attributes: ";
    for(const auto &attribute: user.attributes){
        os << attribute << " ";
    }
    for(const auto &friends: user.friends_map){
        os << "Friend ID: " << friends.first << std::endl;
    }
    return os;
};


    