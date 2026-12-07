#include "csv_loader.hpp"
#include "graph.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Maps each user ID to a set containing the IDs of their friends.
using FriendMap = std::unordered_map<uint64_t, std::unordered_set<uint64_t>>;

template <typename Integer> bool readInteger(Integer &value) {
    std::string line;
    if (!std::getline(std::cin, line)) {
        return false;
    }

    std::istringstream input(line);
    input >> std::ws;
    if (input.peek() != '-' && input >> value && (input >> std::ws).eof()) {
        return true;
    }

    std::cout << "Please enter a valid non-negative integer.\n";
    return false;
}

void addFriendship(Graph &graph, FriendMap &friendships, uint64_t userId,
                   uint64_t friendId) {
    graph.add_friend(userId, friendId);
    friendships[userId].insert(friendId);
    friendships[friendId].insert(userId);
}

void clearConsole() {
    if (isatty(STDOUT_FILENO)) {
        std::cout << "\x1b[2J\x1b[H";
    }
}

void printUserProfile(const User &user) {
    std::cout << "Username: " << user.username << " | User ID: " << user.id
              << '\n';
    std::cout << "----------------------------------------\n";
    std::cout << "Interests:\n";
    if (user.attributes.empty()) {
        std::cout << "-None listed\n";
    }
    for (const std::string &interest : user.attributes) {
        std::cout << '-' << interest << '\n';
    }
}

bool userView(Graph &graph, const User &user,
              const std::unordered_set<uint64_t> &userIds,
              FriendMap &friendships) {
    clearConsole();
    const uint64_t userId = user.id;
    // Continue showing the user menu until the user switches
    // back to the admin view or exits the program.
    while (std::cin) {
        std::cout << '\n';
        printUserProfile(user);
        std::cout << '\n';
        std::cout << "1. Show friends\n";
        std::cout << "2. Add friend\n";
        std::cout << "3. Search for mutual friends\n";
        std::cout << "4. Switch to admin view\n";
        std::cout << "5. Exit\n";
        std::cout << "Choice: ";
        int choice;
        if (!readInteger(choice)) {
            continue;
        }

        // Display the current user's friends.
        if (choice == 1) {
            if (friendships[userId].empty()) {
                std::cout << "You have no friends.\n";
            } else {
                std::cout << "Your friends:\n";

                for (uint64_t friendId : friendships[userId]) {
                    const User *friendUser = graph.find_user(friendId);
                    if (friendUser) {
                        std::cout << "Username: " << friendUser->username
                                  << " | User ID: " << friendId << '\n';
                    }
                }
            }
        }

        // Add another existing user as a friend.
        else if (choice == 2) {
            uint64_t friendId;

            std::cout << "Enter the friend's user ID: ";
            if (!readInteger(friendId)) {
                continue;
            }

            // Make sure the requested user exists.
            if (userIds.find(friendId) == userIds.end()) {
                std::cout << "That user does not exist.\n";
            }

            // Prevent a user from adding themselves.
            else if (friendId == userId) {
                std::cout << "You cannot add yourself as a friend.\n";
            }

            // Prevent duplicate friendships.
            else if (friendships[userId].count(friendId)) {
                std::cout << "That user is already your friend.\n";
            }

            else {
                addFriendship(graph, friendships, userId, friendId);

                std::cout << "Friend added successfully.\n";
            }
        }

        // Search for users who share mutual friends with this user.
        else if (choice == 3) {
            std::vector<Friend_Mutual> results =
                graph.search_by_mutual_friends(userId);

            if (results.empty()) {
                std::cout << "No mutual friends found.\n";
            } else {
                for (const Friend_Mutual &result : results) {
                    const User *match = graph.find_user(result.user_id);
                    if (match) {
                        std::cout << '\n';
                        printUserProfile(*match);
                        std::cout << "Mutual friends: " << result.friend_count
                                  << '\n';
                    }
                }
            }
        } else if (choice == 4) {
            return true;
        } else if (choice == 5) {
            break;
        } else {
            std::cout << "Choose an option from 1 to 5.\n";
        }
    }
    return false;
}

void adminView(Graph &graph, bool demoMode) {
    clearConsole();

    std::unordered_set<uint64_t> userIds;
    uint64_t userCount = 0;

    FriendMap friendships;

    if (demoMode) {
        const User demoUsers[] = {
            {1, "Pedro", {}, {"Formula One", "Weight Training"}},
            {2, "Tirth", {}, {"Photography", "Birding", "Reading"}},
            {3, "Noah", {}, {"Basketball"}},
            {4, "Alec", {}, {"Hiking", "Cooking"}},
            {5, "Valerio", {}, {"Reading", "Data Structures and Algorithms"}},
        };

        std::cout << "Demo mode users:\n";
        for (const User &user : demoUsers) {
            graph.add_user(user);
            userIds.insert(user.id);
            ++userCount;

            std::cout << user.id << ". " << user.username << '\n';
        }

        addFriendship(graph, friendships, 1, 2);
        addFriendship(graph, friendships, 1, 3);
        addFriendship(graph, friendships, 2, 4);
        addFriendship(graph, friendships, 3, 4);
        addFriendship(graph, friendships, 4, 5);
    }

    // Console Admin View
    while (std::cin) {
        std::cout << "\n--- Admin View ---\n";
        std::cout << "1. Add user\n";
        std::cout << "2. Delete user\n";
        std::cout << "3. Switch to user view\n";
        std::cout << "4. Exit\n";
        std::cout << "Choice: ";
        int choice;
        if (!readInteger(choice)) {
            continue;
        }

        // Add a new user.
        if (choice == 1) {

            User user{};

            std::cout << "Enter username: ";
            if (!std::getline(std::cin, user.username)) {
                return;
            }

            user.id = ++userCount;
            graph.add_user(user);

            userIds.insert(user.id);

            friendships[user.id];

            clearConsole();
            std::cout << "User added successfully.\n";
        }

        // Delete user.
        else if (choice == 2) {
            uint64_t userId;

            std::cout << "Enter user ID to delete: ";
            if (!readInteger(userId)) {
                continue;
            }

            // Make sure the user exists before deleting.
            if (!userIds.count(userId)) {
                std::cout << "That user does not exist.\n";
                continue;
            }

            // Remove the user from larger structures
            graph.delete_user(userId);

            userIds.erase(userId);

            friendships.erase(userId);

            // Remove this user from every other user's friendship list.
            for (auto &pair : friendships) {
                pair.second.erase(userId);
            }

            clearConsole();
            std::cout << "User deleted successfully.\n";
        }

        // Switch from admin view to a selected user's view.
        else if (choice == 3) {
            uint64_t userId;

            std::cout << "Enter the user ID to view: ";
            if (!readInteger(userId)) {
                continue;
            }

            const User *user = graph.find_user(userId);
            if (!user) {
                std::cout << "That user does not exist.\n";
            } else {
                if (!userView(graph, *user, userIds, friendships)) {
                    return;
                }
                clearConsole();
            }
        } else if (choice == 4) {
            return;
        } else {
            std::cout << "Choose an option from 1 to 4.\n";
        }
    }
}

// Populate a Graph object from CSV user records.

// Precondition:  records contains parsed CSV rows; graph is initialized.
// Postcondition: Each record with a non-zero id is converted into a User
// and added to graph via add_user().
void populateGraphFromCsv(Graph &graph,
                          const std::vector<UserCsvRecord> &records,
                          bool printUsers = true) {
    for (size_t i = 0; i < records.size(); ++i) {
        if (records[i].id == 0) {
            continue;
        }
        User user;
        user.id = records[i].id;
        user.username = "User_" + std::to_string(records[i].id);
        user.attributes = records[i].attributes;
        graph.add_user(user);
        if (printUsers) {
            std::cout << user << std::endl;
        }
    }
}

// run automatic CSV mode with randomized graph operations and timing

void runAutomaticCsvMode(Graph &graph, const std::string &csvPath) {
    const unsigned int RANDOM_SEED = 42;
    const int FRIEND_OPS_MULTIPLIER = 2;

    // Load users from CSV
    clock_t startTime = clock();
    const std::vector<UserCsvRecord> records = load_users_csv(csvPath);
    clock_t endTime = clock();
    double csvLoadMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    // Populate graph from CSV
    startTime = clock();
    populateGraphFromCsv(graph, records, false);
    endTime = clock();
    double graphPopulateMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    // collect user IDs for random operations
    std::vector<uint64_t> ids;
    for (size_t i = 0; i < records.size(); i++) {
        if (records[i].id != 0) {
            ids.push_back(records[i].id);
        }
    }
    if (ids.size() < 2) {
        std::cout
            << "Need at least 2 valid users for Automatic CSV Mode. Exiting."
            << std::endl;
        return;
    }
    std::srand(RANDOM_SEED);

    // Time random friend operations
    int friendOps = static_cast<int>(ids.size()) * FRIEND_OPS_MULTIPLIER;
    startTime = clock();
    for (int i = 0; i < friendOps; i++) {
        uint64_t id1 = ids[std::rand() % ids.size()];
        uint64_t id2 = ids[std::rand() % ids.size()];
        if (id1 != id2) {
            graph.add_friend(id1, id2);
        }
    }
    endTime = clock();
    double addFriendMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    // Time randomized searches
    int searchOps = static_cast<int>(ids.size());
    size_t totalMatches = 0;
    startTime = clock();
    for (int i = 0; i < searchOps; i++) {
        uint64_t targetId = ids[std::rand() % ids.size()];
        std::vector<Friend_Mutual> results =
            graph.search_by_mutual_friends(targetId);
        totalMatches += results.size();
    }
    endTime = clock();
    double searchMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    // time random deletions
    int deleteOps = static_cast<int>(ids.size()) / 2;
    startTime = clock();
    for (int i = 0; i < deleteOps; i++) {
        uint64_t targetId = ids[std::rand() % ids.size()];
        graph.delete_user(targetId);
    }
    endTime = clock();
    double deleteMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    // display performance metrics

    std::cout << "\n-- Automatic CSV Mode Performance --" << std::endl;
    std::cout << "Valid Users Loaded:      " << ids.size() << std::endl;
    std::cout << "CSV load time:             " << csvLoadMs << " ms"
              << std::endl;
    std::cout << "add_user (populate graph) time: " << graphPopulateMs << " ms"
              << std::endl;
    std::cout << "add_friend (" << friendOps << " ops) time: " << addFriendMs
              << " ms" << std::endl;
    std::cout << "search_by_mutual_friends (" << searchOps
              << " ops) time: " << searchMs << " ms (matches: " << totalMatches
              << ")" << std::endl;
    std::cout << "delete_user (" << deleteOps << " ops) time: " << deleteMs
              << " ms" << std::endl;
    std::cout << "-------------------------------------" << std::endl;
}

int main(int argc, char *argv[]) {
    // Create the graph data structure.
    Graph graph;

    // The program begins in admin view.
    const bool demoMode = argc > 1 && std::string(argv[1]) == "-D";
    adminView(graph, demoMode);

    return 0;
}