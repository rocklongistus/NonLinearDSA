
#include "../inc/DirectedGraphs.h"

#include <memory>
#include <stdexcept>
#include <algorithm>
#include <stack>
#include <queue>

DirectedGraph::DirectedGraph() {}

void DirectedGraph::addNode(string nodeLabel) {
    auto node = std::make_shared<GraphNode>(nodeLabel);
    nodes[nodeLabel] = node;
    adjacencyList[node] = {};
}

void DirectedGraph::addEdge(const std::string& from, const std::string& to) {
    auto fromNode = nodes.find(from);
    if (fromNode == nodes.end()) {
        throw std::invalid_argument("Node not found: " + from);
    }

    auto toNode = nodes.find(to);
    if (toNode == nodes.end()) {
        throw std::invalid_argument("Node not found: " + to);
    }

    adjacencyList[fromNode->second].push_back(toNode->second);
}


void DirectedGraph::removeNode(string nodeLabel) {
    auto it = nodes.find(nodeLabel);
    if (it == nodes.end()) {
        throw std::invalid_argument("Node not found: " + nodeLabel);
    }

    auto nodeToRemove = it->second;
    nodes.erase(it);
    adjacencyList.erase(nodeToRemove);

    for (auto& pair : adjacencyList) {
        auto& targets = pair.second;
        targets.erase(std::remove(targets.begin(), targets.end(), nodeToRemove),targets.end());
    }
}

void DirectedGraph::removeEdge(const std::string& from, const std::string& to) {
    auto fromNode = nodes.find(from);
    if (fromNode == nodes.end()) {
        throw std::invalid_argument("Node not found: " + from);
    }

    auto toNode = nodes.find(to);
    if (toNode == nodes.end()) {
        throw std::invalid_argument("Node not found: " + to);
    }

    auto& targets = adjacencyList[fromNode->second];
    targets.erase(std::remove(targets.begin(), targets.end(), toNode->second), targets.end());
}

void DirectedGraph::depthFirstSearch(std::shared_ptr<GraphNode> root, std::set<std::shared_ptr<GraphNode>>& visited) {
    std::cout << *root << std::endl;
    visited.insert(root);

    for (const auto& neighbor : adjacencyList.at(root)) {
        if (visited.find(neighbor) == visited.end()) {
            depthFirstSearch(neighbor, visited);
        }
    }
}

void DirectedGraph::depthFirstSearch(string nodeLabel) {
    auto node = nodes.find(nodeLabel);
    if(node == nodes.end()) return;
    std::set<std::shared_ptr<GraphNode>> aSet;
    depthFirstSearch(nodes.at(nodeLabel), aSet);
}

void DirectedGraph::depthFirstSearchIter(string nodeLabel) {
    auto node = nodes.find(nodeLabel);
    if (node == nodes.end()) return;

    // Create a stack to perform iterative DFS
    std::stack<std::shared_ptr<GraphNode>> stack;
    // Use a set to keep track of visited nodes
    std::set<std::shared_ptr<GraphNode>> visited;

    // Push the starting node onto the stack and mark it as visited
    stack.push(node->second);
    visited.insert(node->second);

    while (!stack.empty()) {
        auto current = stack.top();
        std::cout << *current << " ";
        stack.pop();

        // Visit all neighbors of the current node
        for (const auto& neighbor : adjacencyList.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                stack.push(neighbor);
                visited.insert(neighbor);
            }
        }
    }

    std::cout << "\n";
}

void DirectedGraph::findCycle(std::shared_ptr<GraphNode> root) {
    visited.insert(root);

    for (const auto& neighbor : adjacencyList.at(root)) {
        if (visited.find(neighbor) != visited.end()) {
            hasCycle = true;
        } else {
            findCycle(neighbor);
        }
    }

    visited.erase(root);
}

void DirectedGraph::findCycle() {
    hasCycle = false;
    for(const auto& node : nodes) {
        findCycle(node.second);
    }
    if(hasCycle) std::cout << "Cycle Present" << std::endl;
    else std::cout << "Cycle Not Present" << std::endl;
}

void DirectedGraph::breadthFirstSearch(string nodeLabel) {
    auto node = nodes.find(nodeLabel);
    if (node == nodes.end()) return;

    std::queue<std::shared_ptr<GraphNode>> queue;
    std::set<std::shared_ptr<GraphNode>> visited;

    // Push the starting node onto the queue and mark it as visited
    queue.push(node->second);
    visited.insert(node->second);

    while (!queue.empty()) {
        auto current = queue.front();
        std::cout << *current << " ";
        queue.pop();

        // Visit all neighbors of the current node
        for (const auto& neighbor : adjacencyList.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                queue.push(neighbor);
                visited.insert(neighbor);
            }
        }
    }

    std::cout << "\n";
}

void DirectedGraph::print() {
    for (const auto& pair : adjacencyList) {
        const auto& source = pair.first;
        const auto& targets = pair.second;
        if (!targets.empty()) {
            std::cout << *source << " is connected to [";
            for (size_t i = 0; i < targets.size(); ++i) {
                std::cout << *targets[i];
                if (i < targets.size() - 1) std::cout << ", ";
            }
            std::cout << "]\n";
        }
    }
}

void DirectedGraph::demoDirectedGraph() {
    DirectedGraph graph;
    graph.addNode("A");
    graph.addNode("B");
    graph.addNode("C");
    graph.addNode("D");
    graph.addNode("E");

    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("C", "D");
    graph.addEdge("B", "E");
    // graph.addEdge("C", "A");
    graph.print();

    graph.depthFirstSearch("A");
    graph.depthFirstSearchIter("A");
    graph.breadthFirstSearch("A");

    graph.findCycle();
}
