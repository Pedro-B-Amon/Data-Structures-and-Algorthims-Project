#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "csv_loader.hpp"
#include "graph.hpp"
#include <unordered_set>
#include <unordered_map>
#include <limits>


// Maps each user ID to a set containing the IDs of their friends.
using FriendMap = std::unordered_map<uint64_t, std::unordered_set<uint64_t>>;


void userView( Graph& graph, uint64_t userId, const std::unordered_set<uint64_t>& userIds, FriendMap& friendships) 
{
    
    int choice;

    // Continue showing the user menu until the user switches
    // back to the admin view or exits the program.
    do {
        std::cout << "\n--- User View ---\n";
        std::cout << "1. Show friends\n";
        std::cout << "2. Add friend\n";
        std::cout << "3. Search for mutual friends\n";
        std::cout << "4. Switch to admin view\n";
        std::cout << "5. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        // Display the current user's friends.
        if (choice == 1) {
            if (friendships[userId].empty()) {
                std::cout << "You have no friends.\n";
            } else {
                std::cout << "Your friends:\n";

                // Print each friend ID stored for this user.
                for (uint64_t friendId : friendships[userId]) {
                    std::cout << "User ID: " << friendId << '\n';
                }
            }
        }

        // Add another existing user as a friend.
        else if (choice == 2) {
            uint64_t friendId;

            std::cout << "Enter the friend's user ID: ";
            std::cin >> friendId;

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
                // Add the friendship to the Graph object.
                graph.add_friend(userId, friendId);

                // Store the friendship in both directions because friendships are mutual.
                friendships[userId].insert(friendId);
                friendships[friendId].insert(userId);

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
                for (const Friend_Mutual& result : results) {
                    std::cout << "User ID: " << result.user_id
                              << " | Mutual friends: "
                              << result.friend_count << '\n';
                }
            }
        }

    } while (choice != 4 && choice != 5);
}


void adminView(Graph& graph) {
    // Stores all user IDs currently known by the program. This allows main.cpp to prevent duplicate IDs.
    std::unordered_set<uint64_t> userIds;

    // Stores friendships so that the user view can display them.
    FriendMap friendships;

    int choice;

    // Continue showing the admin menu until the administrator exits.
    do {
        std::cout << "\n--- Admin View ---\n";
        std::cout << "1. Add user\n";
        std::cout << "2. Delete user\n";
        std::cout << "3. Switch to user view\n";
        std::cout << "4. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        // Add a new user.
        if (choice == 1) {
            User user{};

            std::cout << "Enter user ID: ";
            std::cin >> user.id;

            // Prevent two users from having the same ID.
            if (userIds.count(user.id)) {
                std::cout << "A user with that ID already exists.\n";
                continue;
            }

            // Clear the leftover newline before using getline().
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Enter username: ";
            std::getline(std::cin, user.username);

            // Add the user to the Graph object.
            graph.add_user(user);

            // Record the ID locally so duplicate IDs can be detected.
            userIds.insert(user.id);

            // Create an empty friendship set for the new user.
            friendships[user.id];

            std::cout << "User added successfully.\n";
        }

        // Delete an existing user.
        else if (choice == 2) {
            uint64_t userId;

            std::cout << "Enter user ID to delete: ";
            std::cin >> userId;

            // Make sure the user exists before deleting.
            if (!userIds.count(userId)) {
                std::cout << "That user does not exist.\n";
                continue;
            }

            // Remove the user from the Graph object.
            graph.delete_user(userId);

            // Remove the user from the locally tracked ID list.
            userIds.erase(userId);

            // Remove the user's own friendship list.
            friendships.erase(userId);

            // Remove this user from every other user's friendship list.
            for (auto& pair : friendships) {
                pair.second.erase(userId);
            }

            std::cout << "User deleted successfully.\n";
        }

        // Switch from admin view to a selected user's view.
        else if (choice == 3) {
            uint64_t userId;

            std::cout << "Enter the user ID to view: ";
            std::cin >> userId;

            // Only allow access to users that currently exist.
            if (!userIds.count(userId)) {
                std::cout << "That user does not exist.\n";
            } else {
                userView(graph, userId, userIds, friendships);
            }
        }

    } while (choice != 4);
}


   //Populate a Graph object from CSV user records.

   //Precondition:  records contains parsed CSV rows; graph is initialized.
   //Postcondition: Each record with a non-zero id is converted into a User
    //and added to graph via add_user().
void populateGraphFromCsv (Graph & graph, const std::vector<UserCsvRecord> & records, bool printUsers = true) 
{
    for (size_t i = 0; i < records.size(); ++i) 
    {
        if (records[i].id == 0) 
        {
            continue;
        }
            User user;
            user.id = records[i].id;
            user.username = "User_" + std::to_string(records[i].id);
            user.attributes = records[i].attributes;
            graph.add_user(user);
            if (printUsers) 
            {
                std::cout << user << std::endl;
            }
    }
}




//run automatic CSV mode with randomized graph operations and timing

void runAutomaticCsvMode(Graph & graph, const std::string & csvPath)
{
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

    //collect user IDs for random operations
    std::vector<uint64_t> ids;
    for (size_t i = 0; i < records.size(); i++) 
    {
        if (records[i].id != 0) 
        {
            ids.push_back(records[i].id);
        }
    }
    if (ids.size() < 2)
    {
    std::cout << "Need at least 2 valid users for Automatic CSV Mode. Exiting." << std::endl;
    return;
    }
    std::srand(RANDOM_SEED);

    // Time random friend operations
    int friendOps = static_cast<int>(ids.size()) * FRIEND_OPS_MULTIPLIER;
    startTime = clock();
    for (int i = 0; i < friendOps; i++)
    {
        uint64_t id1 = ids[std::rand() % ids.size()];
        uint64_t id2 = ids[std::rand() % ids.size()];
        if (id1 != id2) 
        {
            graph.add_friend(id1, id2);
        }
    }
    endTime = clock();
    double addFriendMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    //Time randomized searches
    int searchOps = static_cast<int>(ids.size());
    size_t totalMatches = 0;
    startTime = clock();
    for (int i = 0; i < searchOps; i++)
    {
        uint64_t targetId = ids[std::rand() % ids.size()];
        std::vector<Friend_Mutual> results = graph.search_by_mutual_friends(targetId);
        totalMatches += results.size();
    }
    endTime = clock();
    double searchMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    //time random deletions
    int deleteOps = static_cast<int>(ids.size()) / 2;
    startTime = clock();
    for (int i = 0; i < deleteOps; i++)
    {
        uint64_t targetId = ids[std::rand() % ids.size()];
        graph.delete_user(targetId);
    }
    endTime = clock();
    double deleteMs = 1000.0 * (endTime - startTime) / CLOCKS_PER_SEC;

    //display performance metrics

    std::cout << "\n-- Automatic CSV Mode Performance --" << std::endl;
    std::cout << "Valid Users Loaded:      " << ids.size() << std::endl;
    std::cout << "CSV load time:             " << csvLoadMs << " ms" << std::endl;
    std::cout << "add_user (populate graph) time: " << graphPopulateMs << " ms" << std::endl;
    std::cout << "add_friend (" << friendOps << " ops) time: " << addFriendMs << " ms" << std::endl;
    std::cout << "search_by_mutual_friends (" << searchOps << " ops) time: " << searchMs << " ms (matches: " << totalMatches << ")" << std::endl;
    std::cout << "delete_user (" << deleteOps << " ops) time: " << deleteMs << " ms" << std::endl;
    std::cout << "-------------------------------------" << std::endl;
}

int main()
{
    // Create the graph data structure.
    Graph graph;

    // The program begins in admin view.
    adminView(graph);

    return 0;
}