#include "graph.hpp"
#include <iostream>

int main(){
    graph::Graph<char, int, int> g;
    graph::Graph<char, int, int> g2;
    
    g.insert_node('a', 10);
    g.insert_node('b', 20);
    g.insert_node('c', 30);
    g.insert_edge({'a', 'b'}, 5);
    g.insert_edge({'c', 'b'}, 6);
    g.insert_edge({'b', 'b'}, 7);
    
    g2.insert_node('1', 1);
    g.swap(g2);
    g.print();
    g2.print();
    
    std::cout << g2.find('a')->second.value();
    /*
    g['d'] = 5;
    try{
    g.loop('e');
    }
    catch(std::runtime_error err){
        std::cout << err.what();
    }
    */
    
}