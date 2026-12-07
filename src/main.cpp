#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "csv_loader.hpp"
#include "graph.hpp"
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

int main(int argc, char *argv[])
{
    // BASIC GRAPH TESTING TO ENSURE BASIC DATA STRUCURES WORK.
    // Create a graph object
    Graph graph;

    // Create some users
    User user1;
    user1.id = 1;
    user1.username = "User1";
    user1.attributes = {"attribute1", "attribute2"};

    User user2;
    user2.id = 2;
    user2.username = "User2";
    user2.attributes = {"attribute3", "attribute4"};

    // Add users to the graph
    graph.add_user(user1);
    graph.add_user(user2);

    // Display the users in the graph
    std::cout << "Users in the graph:" << std::endl;
    std::cout << user1 << std::endl;
    std::cout << user2 << std::endl;

    // Delete a user from the graph
    graph.delete_user(1);

    // Display the remaining users in the graph
    std::cout << "Remaining users in the graph after deletion:" << std::endl;
    std::cout << user2 << std::endl;
    
    // Optional CSV loading check when a file path is passed on the command line
    if (argc > 2 && std::string(argv[1]) == "--auto") 
    {
        std::string csvPath = argv[2];
        std::cout << "\nRunning Automatic CSV Mode with file: " << csvPath << std::endl;
        runAutomaticCsvMode(graph, csvPath);
    } 
    else if (argc > 1)
    {
        std::string csvPath = argv[1];
        std::cout << "\nLoading users from CSV file: " << csvPath << std::endl;
        const std::vector<UserCsvRecord> records = load_users_csv(csvPath);
        populateGraphFromCsv(graph, records);
    }
    return 0;
}