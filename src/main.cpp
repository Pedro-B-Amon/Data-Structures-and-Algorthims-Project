#include <iostream>
#include <string>
#include <vector>
#include "csv_loader.hpp"
#include "graph.hpp"
   //Populate a Graph object from CSV user records.

   //Precondition:  records contains parsed CSV rows; graph is initialized.
   //Postcondition: Each record with a non-zero id is converted into a User
    //and added to graph via add_user().
void populateGraphFromCsv (Graph & graph, const std::vector<UserCsvRecord> & records) 
{
    for (const auto & record : records) 
    {
        if (record.id == 0) 
        {
            continue;
        }
            User user;
            user.id = record.id;
            user.attributes = record.attributes;
            graph.add_user(user);
            std::cout << user << std::endl;
    }
}

int main(int argc, char *argv[]){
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
    if (argc > 1)
    {
        const std::string csvPath = argv[1];
        std::cout << "\nLoading users from CSV: " << csvPath << std::endl;
        const std::vector<UserCsvRecord> records = load_users_csv(csvPath);
        populateGraphFromCsv(graph, records);
    }

}