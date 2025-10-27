#pragma once
#include <unordered_map>
#include <initializer_list>


namespace graph{
    template <typename K, typename V, typename W> 
    class Graph {
        public:
            using key_type = K;
            using value_type = V;
            using weight_type = W;

            class Node;

            Graph();
            Graph(const Graph& g);
            Graph(Graph&& g);
            
            bool empty() const;
            size_t size() const;
            void print() const;
            void clear();
            

            Graph& operator = (const Graph& g);
            Graph& operator = (Graph&& g);
            V& operator [](K key);
            V operator [](K key) const;
            V& at(K key);
            V at(K key) const;


            void swap(Graph<K,V,W>& g);
            
            template<typename KK, typename VV, typename WW>
            friend void swap(Graph<KK,VV,WW>& g1, Graph<KK,VV,WW>& g2);

            size_t degree_in(K key) const;
            size_t degree_out(K key) const;
            bool loop(K key) const;

            using iterator = typename std::unordered_map<K, Node>::iterator;
            using const_iterator = typename std::unordered_map<K, Node>::const_iterator;

            iterator begin();
            const_iterator cbegin() const;
            iterator end();
            const_iterator cend() const;
            iterator find(K key);
            const_iterator find(K key) const;

            std::pair<iterator, bool> insert_node(K key, V val);
            std::pair<iterator, bool> insert_or_assign_node(K key, V val);
            std::pair<typename Graph<K,V,W>::Node::iterator, bool> insert_edge(std::initializer_list<K > from_to, W weight);
            std::pair<typename Graph<K,V,W>::Node::iterator, bool> insert_or_assign_edge(std::initializer_list<K> from_to, W weight);

        private:
            std::unordered_map<key_type, Node> nodes;
    };

    template <typename K, typename V, typename W>
    class Graph<K,V,W>::Node{
        public:
            Node();
            Node(V value);
            Node(const Node& N);
            Node(Node&& N);

            bool empty() const;
            size_t size() const;
            void clear();
            V& value();
            const V& value() const;

            Node& operator =(const Node& N);
            Node& operator =(Node&& N);
        
            using iterator = typename std::unordered_map<K,W>::iterator;
            using const_iterator = typename std::unordered_map<K,W>::const_iterator;

            iterator begin();
            const_iterator cbegin();
            iterator end();
            const_iterator cend();

        private:
            value_type data;
            std::unordered_map<key_type, weight_type> edges;
            friend Graph;
    };

}