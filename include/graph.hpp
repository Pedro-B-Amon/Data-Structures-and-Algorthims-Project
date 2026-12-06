#ifndef GRAPH
#define GRAPH
#include "user.hpp"
#include <unordered_map>

class Graph {

  private:
    std::unordered_map<uint64_t, User> user_map; // map of user id to user struct

  public:
    // constructors and destructors
    Graph();
    Graph(std::unordered_map<uint64_t, User> user_map);
    ~Graph();

    void delete_user(uint64_t id);
    void add_user(User user);
    void add_friend(uint64_t user_id, uint64_t friend_id);

    bool search_by_attribute();
    bool search_by_mutual_friends();
};

#endif