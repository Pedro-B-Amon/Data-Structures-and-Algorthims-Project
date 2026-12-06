#ifndef USER_HPP
#define USER_HPP

#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

// User data structure, recursive data structure that constains a map of friends
// along with the attributes affilated with a user.
struct User {
    uint64_t
        id; // user ID used for indetification of the user in the graph class
    std::string username;                     // User Details
    std::unordered_set<uint64_t> friends_set; // Set of Friend Ids
    std::vector<std::string>
        attributes; // vector of attributes associated with the user
};

inline std::ostream &operator<<(std::ostream &os, const User &user) {
    os << "User ID: " << user.id << std::endl;
    os << "Username: " << user.username << std::endl;
    os << "Attributes: ";
    
    for (const auto &attribute : user.attributes) {
        os << attribute << " ";
    }

    for (const auto &friends : user.friends_set) {
        os << "Friend ID: " << friends << std::endl;
    }

    return os;
};

#endif // USER_HPP
