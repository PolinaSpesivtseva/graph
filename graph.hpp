#include "graph.h"
#include <iostream>
#include <stdexcept>

namespace graph{

    //NODE

    //node default constructor
    template <typename K, typename V, typename W>
    Graph<K,V,W>::Node::Node() = default;


    //node defined constructor
    template <typename K, typename V, typename W>
    Graph<K,V,W>::Node::Node(V val){
        data = val;
    };

    //node copy constructor 
    template <typename K, typename V, typename W>
    Graph<K,V,W>::Node::Node(const Node& N){
        data = N.data;
        edges = N.edges;
    }

    //node move constructor 
    template <typename K, typename V, typename W>
    Graph<K,V,W>::Node::Node(Node&& N){
        data = std::move(N.data);
        edges = std::move(N.edges);
    }
    
    //node copy = 
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::Node& Graph<K,V,W>::Node::operator =(const Node& N){
        data = N.data;
        edges = N.edges;
        return *this;
    }

    //node move = 
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::Node& Graph<K,V,W>::Node::operator =(Node&& N){
        data = std::move(N.data);
        edges = std::move(N.edges);
        return *this;
    }

    //has node no edges?
    template <typename K, typename V, typename W>
    bool Graph<K,V,W>::Node::empty() const{ 
            return edges.empty();
        }
    
    //node size
    template <typename K, typename V, typename W>
    size_t Graph<K,V,W>::Node::size() const{
        return edges.size();
    }

    //node clear
    template <typename K, typename V, typename W>
    void Graph<K,V,W>::Node::clear(){
        edges.clear();
    }
    
    //node get value
    template <typename K, typename V, typename W>
    V& Graph<K,V,W>::Node::value(){
        return data;
    };
    
    //const node get value
    template <typename K, typename V, typename W>
    const V& Graph<K,V,W>::Node::value() const{
        return data;
    };

    //node begin
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::Node::iterator Graph<K,V,W>::Node::begin() {
        return edges.begin();
    };

    //node cbegin
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::Node::const_iterator Graph<K,V,W>::Node::cbegin() {
        return edges.cbegin();
    };

    //node end
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::Node::iterator Graph<K,V,W>::Node::end() {
        return edges.end();
    };

    //node cend
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::Node::const_iterator Graph<K,V,W>::Node::cend() {
        return edges.cend();
    };




    //GRAPH

    //is graph empty?
    template <typename K, typename V, typename W>
    bool Graph<K,V,W>::empty() const{
        return nodes.empty();
    }

    //graph node count
    template <typename K, typename V, typename W>
    size_t Graph<K,V,W>::size() const{
        return nodes.size();
    }
    
    //graph clear
    template <typename K, typename V, typename W>
    void Graph<K,V,W>::clear(){
        nodes.clear();
    }

    //print graph
    template <typename K, typename V, typename W>
    void Graph<K,V,W>::print() const{
        for(auto it = nodes.begin(); it != nodes.end(); it++){
            //print key
            std::cout << std::get<0>(*it) << ": ";
            //print value
            std::cout << "value = "<< std::get<1>(*it).value() << "; outcoming edges: \n";
            //print all outcoming edges
            for(auto it_node = std::get<1>(*it).edges.begin(); it_node != std::get<1>(*it).edges.end(); it_node++){
                std::cout << std::get<0>(*it_node) << "(" << std::get<1>(*it_node) <<")\n";
            }  
            std::cout << std::endl;
        }
    }

    //swap graphs
    template <typename K, typename V, typename W>
    void Graph<K,V,W>::swap(Graph<K,V,W>& g){
        std::swap(nodes, g.nodes);
    }

    template <typename KK, typename VV, typename WW>
    void swap(Graph<KK,VV,WW>& g1, Graph<KK,VV,WW>& g2){
        std::swap(g1.nodes, g2.nodes);
    }

    //degree out of node
    template <typename K, typename V, typename W>
    size_t Graph<K,V,W>::degree_out(K key) const{
        if(nodes.find(key) == nodes.end())
            throw std::runtime_error("\nERROR: no such key is found (degree_out)\n");    
        else 
            return nodes[key].size();  
    }

    //degree in of node
    template <typename K, typename V, typename W>
    size_t Graph<K,V,W>::degree_in(K key) const{
        if(nodes.find(key) == nodes.end())
            throw std::runtime_error("\nERROR: no such key is found (degree_in)\n");
        else{
            size_t counter = 0;
            Graph<K,V,W>::const_iterator it = nodes.begin();
            Graph<K,V,W>::const_iterator end = nodes.end();
            Graph<K,V,W>::Node cur;

            typename Graph<K,V,W>::Node::const_iterator node_end;
            //look through all nodes and find incoming edges
            for(it; it != end; it++){
                cur = std::get<1>(*it);
                node_end = cur.edges.end();
                //is there an edge towards target node?
                if(cur.edges.find(key) != node_end)
                    counter++;
            }
            return counter;
        }
    }

    //loop?
    template <typename K, typename V, typename W>
    bool Graph<K,V,W>::loop(K key) const{
        if(nodes.find(key) == nodes.end())
            throw std::runtime_error("\nERROR: no such key is found (loop)\n");
        else
            return nodes[key].edges.find(key) != nodes[key].end();
    }

    //graph default constructor
    template <typename K, typename V, typename W>
    Graph<K, V, W>::Graph() = default;

    //graph copy constructor
    template <typename K, typename V, typename W>
    Graph<K, V, W>::Graph(const Graph& g){
        nodes = g.nodes;
    };

    //graph move constructor
    template <typename K, typename V, typename W>
    Graph<K, V, W>::Graph(Graph&& g){
        nodes = std::move(g.nodes);
    };

    //graph copy =
    template <typename K, typename V, typename W>
    Graph<K,V,W>&  Graph<K, V, W>::operator =(const Graph& g){
        nodes = g.nodes;
        return *this;
    }

    //graph move =
    template <typename K, typename V, typename W>
    Graph<K,V,W>&  Graph<K, V, W>::operator =(Graph&& g){
        nodes = std::move(g.nodes);
        return *this;
    }

    //graph []
    template <typename K, typename V, typename W>
    V&  Graph<K, V, W>::operator [](K key){
        //if key is not found, std::unordered_map::operator[] inserts one automatically
        return nodes[key].data;
    }

    //const graph []
    template <typename K, typename V, typename W>
    V  Graph<K, V, W>::operator [](K key) const{
        //if key is not found, std::unordered_map::operator[] inserts one automatically
        return nodes[key].data;
    }

    //graph at
    template <typename K, typename V, typename W>
    V&  Graph<K, V, W>::at(K key){
        if(nodes.find(key) == nodes.end())
            throw std::runtime_error("\nERROR: no such key is found (at)\n");
        else
            return nodes.at(key).data;
    }

    //graph at
    template <typename K, typename V, typename W>
    V  Graph<K, V, W>::at(K key) const{
        if(nodes.find(key) == nodes.end())
            throw std::runtime_error("\nERROR: no such key is found (at)\n");
        else
            return nodes.at(key).data;
    }

    //graph begin
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::iterator Graph<K,V,W>::begin() {
        return nodes.begin();
    };

    //graph cbegin
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::const_iterator Graph<K,V,W>::cbegin() const{
        return nodes.cbegin();
    };

    //graph end
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::iterator Graph<K,V,W>::end() {
        return nodes.end();
    };

    //graph cend
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::const_iterator Graph<K,V,W>::cend() const{
        return nodes.cend();
    };

    //graph find
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::iterator Graph<K,V,W>::find(K key){
        return nodes.find(key);
    };

    //const graph find
    template <typename K, typename V, typename W>
    typename Graph<K,V,W>::const_iterator Graph<K,V,W>::find(K key) const{
        return nodes.find(key);
    };

    //insert node
    template <typename K, typename V, typename W>
    std::pair<typename Graph<K,V,W>::iterator, bool> Graph<K,V,W>::insert_node(K key, V val){
        return nodes.insert({key, val});
    }

    //insert or assign node
    template <typename K, typename V, typename W>
    std::pair<typename Graph<K,V,W>::iterator, bool> Graph<K,V,W>::insert_or_assign_node(K key, V val){
        return nodes.insert_or_assign(key, val);
    }

    //insert edge
    template <typename K, typename V, typename W>
    std::pair<typename Graph<K,V,W>::Node::iterator, bool> Graph<K,V,W>::insert_edge(std::initializer_list<K> from_to, W weight){
        if(from_to.size() != 2)
            throw std::runtime_error("\nERROR: wrong number of arguments (insert_edge)\n");
        else{
            K from = *(from_to.begin());
            K to = *(from_to.begin()+1);
            
            if((nodes.find(from) == nodes.end()) || (nodes.find(to) == nodes.end()))
                throw std::runtime_error("\nERROR: no such key is found (insert_edge)\n");
            else
                return nodes[from].edges.insert({to, weight});
        }
    }

    //insert or assign edge
    template <typename K, typename V, typename W>
    std::pair<typename Graph<K,V,W>::Node::iterator, bool> Graph<K,V,W>::insert_or_assign_edge(std::initializer_list<K> from_to, W weight){
        if(from_to.size() != 2)
            throw std::runtime_error("\nERROR: wrong number of arguments (insert_or_assign_edge)\n");
        else{
            K from = *(from_to.begin());
            K to = *(from_to.begin()+1);
            
            if((nodes.find(from) == nodes.end()) || (nodes.find(to) == nodes.end()))
                throw std::runtime_error("\nERROR: no such key is found (insert_edge)\n");
            else
                return nodes[from].edges.insert_or_assign(to, weight);
        }
    }    
};