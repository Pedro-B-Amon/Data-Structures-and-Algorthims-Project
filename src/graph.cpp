#include "graph.hpp"

Graph::Graph() {}
Graph::Graph(std::unordered_map<uint64_t, User> user_map) : user_map(user_map) {}
Graph::~Graph() {}

void Graph::add_user(User user) { user_map[user.id] = user; }

void Graph::delete_user(uint64_t id) { user_map.erase(id); }

bool Graph::search_by_attribute() {
    // Implementation for searching by attribute
    return false; // Placeholder return value
}

bool Graph::search_by_mutual_friends() {
    // Implementation for searching by mutual friends
    return false; // Placeholder return value
}
