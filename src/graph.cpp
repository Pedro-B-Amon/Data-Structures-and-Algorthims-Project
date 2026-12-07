#include "graph.hpp"

Graph::Graph() {}
Graph::Graph(std::unordered_map<uint64_t, User> user_map)
    : user_map(user_map) {}
Graph::~Graph() {}

void Graph::add_user(User user) { user_map[user.id] = user; }

const User *Graph::find_user(uint64_t id) const {
    const auto user = user_map.find(id);
    return user == user_map.end() ? nullptr : &user->second;
}

void Graph::delete_user(uint64_t id) {

    auto user_iterator = user_map.find(id);
    if (user_iterator == user_map.end()) {
        std::cout << "User with ID " << id << " Does not Exist." << std::endl;
        return;
    }

    // Remove the user from the friends_set of their friends
    std::unordered_set<uint64_t> friends_set =
        user_iterator->second.friends_set;
    for (const auto &friend_id : friends_set) {
        auto friend_iterator = user_map.find(friend_id);
        if (friend_iterator != user_map.end()) {
            friend_iterator->second.friends_set.erase(id);
        }
    }
    user_map.erase(id);
}

void Graph::add_friend(uint64_t user_id, uint64_t friend_id) {

    auto user_iterator = user_map.find(user_id);
    auto friend_iterator = user_map.find(friend_id);

    if (user_id == friend_id) {
        std::cout << "You can not add yourself as a friend." << std::endl;
        return;
    }

    if (user_iterator == user_map.end() || friend_iterator == user_map.end()) {
        std::cout << "User with ID " << user_id << " or " << friend_id
                  << " does not exist." << std::endl;
        return;
    }

    // Add each other as friends
    user_iterator->second.friends_set.insert(friend_id);
    friend_iterator->second.friends_set.insert(user_id);
}

std::vector<Friend_Mutual> Graph::search_by_mutual_friends(uint64_t user_id) {
    auto user_it = user_map.find(user_id);

    if (user_it == user_map.end()) {
        std::cout << "User with ID " << user_id << " does not exist."
                  << std::endl;
        return {};
    }

    auto &user_friends = user_it->second.friends_set;

    // user_id, and friend_count --> Added to struct --> return
    std::unordered_map<uint64_t, uint64_t> mutual_friend_count;

    // Iterate Over Each Direct Friend of the User
    for (auto friend_id : user_friends) {
        auto friend_it = user_map.find(friend_id);
        if (friend_it == user_map.end()) {
            continue; // Skip if the friend does not exist
        }

        // Iterate Over Each Friend of the Direct Friend
        for (auto mutual_friend_id : friend_it->second.friends_set) {

            // Skip User and Direct Friends
            if (mutual_friend_id != user_id &&
                user_friends.find(mutual_friend_id) == user_friends.end()) {
                mutual_friend_count[mutual_friend_id]++;
            }
        }
    }

    std::vector<Friend_Mutual> result;
    for (const auto &pair : mutual_friend_count) {
        result.push_back({pair.first, pair.second});
    }

    return result;
}
