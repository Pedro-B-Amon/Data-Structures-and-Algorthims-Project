#include "graph.hpp"

Graph::Graph() {}
Graph::Graph(std::unordered_map<uint64_t, User> user_map) : user_map(user_map) {}
Graph::~Graph() {}

void Graph::add_user(User user) { user_map[user.id] = user; }

void Graph::delete_user(uint64_t id) { 
    
    auto user_iterator = user_map.find(id);
    if (user_iterator == user_map.end()) {
        std::cout << "User with ID " << id << " Does not Exist." << std::endl;
        return;
    }
    
    // Remove the user from the friends_set of their friends
    std::unordered_set<uint64_t> friends_set = user_iterator->second.friends_set;
    for (const auto &friend_id : friends_set) {
        auto friend_iterator = user_map.find(friend_id);
        if (friend_iterator != user_map.end()) {
            friend_iterator->second.friends_set.erase(id);
        }
    }
    user_map.erase(id); 
}


bool Graph::search_by_attribute() {
    // Implementation for searching by attribute
    return false; // Placeholder return value
}

bool Graph::search_by_mutual_friends() {
    // Implementation for searching by mutual friends
    return false; // Placeholder return value
}
