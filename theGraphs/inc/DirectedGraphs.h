#ifndef UD_GRAPH
#define UD_GRAPH

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include <set>

using std::vector;
using std::string;
using std::unordered_map;

class GraphNode {
    string label;
public:
    GraphNode(string nodeLabel) {
        label = nodeLabel;
    }
    friend std::ostream& operator<<(std::ostream& os, const GraphNode& node) {
        os << node.label;
        return os;
    }
    bool operator==(const GraphNode& other) const {
        return label == other.label;
    }
};

class DirectedGraph {
    std::set<std::shared_ptr<GraphNode>> visited;
    bool hasCycle{false};
    unordered_map<string, std::shared_ptr<GraphNode>> nodes;
    unordered_map<std::shared_ptr<GraphNode>, std::vector<std::shared_ptr<GraphNode>>> adjacencyList;
    void depthFirstSearch(std::shared_ptr<GraphNode> root, std::set<std::shared_ptr<GraphNode>>& aSet);
    void findCycle(std::shared_ptr<GraphNode> root);
public:
    DirectedGraph();
    void findCycle();
    void depthFirstSearch(string nodeLabel);
    void depthFirstSearchIter(string nodeLabel);
    void breadthFirstSearch(string nodeLabel);
    void addNode(string nodeLabel);
    void addEdge(const std::string& from, const std::string& to);
    void removeNode(string nodeLabel);
    void removeEdge(const std::string& from, const std::string& to);
    void print();
    static void demoDirectedGraph();
};

#endif
