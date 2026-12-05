#include <iostream>
#include "graph.hpp"


int main(){
    // BASIC GRAPH TESTING TO ENSURE BASIC DATA STRUCURES WORK.
    // Create a graph object
    Graph graph;

    // Create some users
    User user1;
    user1.id = 1;
    user1.attributes = {"attribute1", "attribute2"};

    User user2;
    user2.id = 2;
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
    
}