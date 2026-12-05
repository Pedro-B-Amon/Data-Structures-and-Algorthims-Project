#ifndef GRAPH
#define GRAPH
#include "user.hpp"

class Graph{

    private:
        std::map<uint64_t, User> user_map; // map of user id to user struct
    
    public:
        //constructors and destructors
        Graph();
        Graph(std::map<uint64_t, User> user_map);
        ~Graph();

        void delete_user(uint64_t id);
        void add_user(User user);

        bool search_by_attribute();
        bool search_by_mutual_friends();
        
};

#endif