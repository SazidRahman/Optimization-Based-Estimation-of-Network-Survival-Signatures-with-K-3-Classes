#include <iostream>
#include <list>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <map>
#include <set>
#include <tuple>
#include <limits>
#include <fstream>
#include <sstream>
#include <string>


using namespace std;
// Start time
auto start = std::chrono::high_resolution_clock::now();
// Edge structure to represent an edge with five groups
struct Edge {
    int from_node;
    int to_node;
    int group1;
    int group2;
    int group3;
    int group4;
    int group5;  // Added member for group 5
    int m_1;     // Member for group 1
    int m_2;     // Member for group 2
    int m_3;     // Member for group 3
    int m_4;     // Member for group 4
    int m_5;     // Added member for group 5

    Edge(int from, int to) 
        : from_node(from), to_node(to), group1(0), group2(0), group3(0), group4(0), group5(0), 
          m_1(0), m_2(0), m_3(0), m_4(0), m_5(0) {}
};

// Struct to represent minimum spanning tree edges with five cost components
struct MSTEdge {  
    int v_1, v_2, v_3, v_4;
    std::vector<int> weights;
    int cost_c1, cost_c2, cost_c3, cost_c4, cost_c5;  // Added cost for group 5

    MSTEdge(int v1, int v2, int v3, int v4, const std::vector<int>& w, int c1, int c2, int c3, int c4, int c5) 
        : v_1(v1), v_2(v2), v_3(v3), v_4(v4), weights(w), cost_c1(c1), cost_c2(c2), cost_c3(c3), cost_c4(c4), cost_c5(c5) {}
};


// Union-find structure  
struct UnionFind {  
    std::vector<int> parent;  
    UnionFind(int n) : parent(n) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }  

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        parent[find(x)] = find(y);
    }
};  

// Comparator for sorting edges with 5 groups
bool compareEdges(const Edge* edge1, const Edge* edge2) {
    if (edge1->group5 < edge2->group5)
        return true;
    else if (edge1->group5 > edge2->group5)
        return false;

    if (edge1->group4 < edge2->group4)
        return true;
    else if (edge1->group4 > edge2->group4)
        return false;
    
    if (edge1->group3 < edge2->group3)
        return true;
    else if (edge1->group3 > edge2->group3)
        return false;
    
    if (edge1->group1 < edge2->group1)
        return true;
    else if (edge1->group1 > edge2->group1)
        return false;
    
    // If all previous groups are equal, compare based on group2
    return edge1->group2 < edge2->group2;
}


// Depth-first search to check if the graph is connected  
void dfs(const std::vector<std::vector<int>>& adjList, int vertex, std::vector<bool>& visited) {  
    visited[vertex] = true;  
    for (int neighbor : adjList[vertex]) {
        if (!visited[neighbor]) {
            dfs(adjList, neighbor, visited);
        }
    }
}  

// Function to check if the graph is connected  
bool isConnected(const std::vector<std::vector<int>>& adjList, int numVertices) {  
    std::vector<bool> visited(numVertices, false);  
    dfs(adjList, 0, visited);  
    for (bool vertexVisited : visited) {  
        if (!vertexVisited) {  
            return false;  
        }  
    }
    return true;
}  

// Graph class declaration
class Graph {
public:
    int V;
    vector<Edge*> edges;
    vector<Edge*> edgesByGroup1;
    vector<Edge*> edgesByGroup2;
    vector<Edge*> edgesByGroup3;
    vector<Edge*> edgesByGroup4;
    vector<Edge*> edgesByGroup5;
    vector<list<Edge*>> adj;  // Adjacency list of vertices
    std::random_device rd;
    std::mt19937 generator;

    int currentGroup;

    // Constructor
    Graph(int V, int seed);

    // Function to add an edge to the graph
    void addEdge(int from, int to);

};

// Implementation of Graph class functions
// Implementation of Graph class functions
Graph::Graph(int V, int seed) : V(V), generator(seed) {  // Use the seed for consistency
    adj.resize(V);
}




void readGraphFromFile(Graph& g, const string& filename) {
    ifstream file(filename);
    string line;

    while (getline(file, line)) {

        if (line.empty()) continue;

        if (line.find("Group1") != string::npos) {
            g.currentGroup = 1;
            continue;
        }
        if (line.find("Group2") != string::npos) {
            g.currentGroup = 2;
            continue;
        }
        if (line.find("Group3") != string::npos) {
            g.currentGroup = 3;
            continue;
        }
        if (line.find("Group4") != string::npos) {
            g.currentGroup = 4;
            continue;
        }
        if (line.find("Group5") != string::npos) {
            g.currentGroup = 5;
            continue;
        }

        stringstream ss(line);
        int u, v;

        if (!(ss >> u >> v)) continue;

        cout << "Group " << g.currentGroup << ": " << u << " " << v << endl;

        g.addEdge(u, v);
    }
}



void Graph::addEdge(int from, int to) {

    if (from < 0 || from >= V || to < 0 || to >= V) {
        std::cout << "CRASH EDGE: " << from << " " << to << std::endl;
        exit(1);
    }

    int group = currentGroup;

    Edge* edge = new Edge(from, to);
    edges.push_back(edge);

    if (group == 1) {
        edgesByGroup1.push_back(edge);
    } 
    else if (group == 2) {
        edgesByGroup2.push_back(edge);
    }
    else if (group == 3) {
        edgesByGroup3.push_back(edge);
    }
    else if (group == 4) {
        edgesByGroup4.push_back(edge);
    }    
    else {
        edgesByGroup5.push_back(edge);
    }

    adj[from].push_back(edge);
    adj[to].push_back(edge);
}





// Function to check if a cost vector dominates three other cost vectors
bool isDominated(const std::vector<int>& costVector1, const std::vector<int>& costVector2, const std::vector<int>& costVector3, const std::vector<int>& costVector4) {
    for (size_t i = 0; i < costVector1.size(); ++i) {
        // If costVector1 is less than any of the other cost vectors in any dimension, it doesn't dominate
        if (costVector1[i] < costVector2[i] || costVector1[i] < costVector3[i] || costVector1[i] < costVector4[i]) {
            return false;
        }
    }


    // If costVector1 is greater than or equal to both costVector2 and costVector3 in all dimensions
    return true;
}


// Main function
int main() {
      // Start time
    auto start = std::chrono::high_resolution_clock::now();



    // Network information
    int N = 10; // Number of Monte Carlo simulations
    
    /*
    int V = 845;  // Number of nodes
    Graph g(V, 1099);

    readGraphFromFile(g, "EUR_All_Terminal.txt");
    */

    int V = 82;
    Graph g(V, 171);

    string File_name = "AIRPLANE_AT_K5.txt";
    string dataFileName = File_name.substr(0, File_name.find_last_of('.'));  // "ATRN10"

    
    readGraphFromFile(g, File_name);



    // Determine group sizes after adding the edge
    int group1Size = g.edgesByGroup1.size();
    int group2Size = g.edgesByGroup2.size();
    int group3Size = g.edgesByGroup3.size();
    int group4Size = g.edgesByGroup4.size();
    int group5Size = g.edgesByGroup5.size();

    int m_1 = group1Size;  
    int m_2 = group2Size; 
    int m_3 = group3Size; 
    int m_4 = group4Size;
    int m_5 = group5Size;

    const int INF = std::numeric_limits<int>::max();

    // Adjust the vectors to support 5 dimensions: m1, m2, m3, m4, and m5
    std::vector<std::vector<std::vector<std::vector<int>>>> R(m_1 + 2, 
        std::vector<std::vector<std::vector<int>>>(m_2 + 2, 
            std::vector<std::vector<int>>(m_3 + 2, 
                std::vector<int>(m_4 + 2, 1))));


    std::vector<std::vector<std::vector<std::vector<int>>>> Q(m_1 + 2, 
        std::vector<std::vector<std::vector<int>>>(m_2 + 2, 
            std::vector<std::vector<int>>(m_3 + 2, 
                std::vector<int>(m_4 + 2, INF))));


    // Now `minCosts` can store tuples with five indices and a cost
    std::vector<std::tuple<int, int, int, int, int, int>> minCosts;



  
    // Create a vector of accumulatedMatrices matrices
    std::vector<std::vector<std::vector<std::vector<std::vector<int>>>>> accumulatedMatrices(
        group5Size + 1,
        std::vector<std::vector<std::vector<std::vector<int>>>>(
            group4Size + 1,
            std::vector<std::vector<std::vector<int>>>(
                group3Size + 1,
                std::vector<std::vector<int>>(
                    group1Size + 1,
                    std::vector<int>(group2Size + 1, 0)))));

    //std::vector<std::vector<double>> sumMatrix(combinedMatrix.size(), std::vector<double>(combinedMatrix[0].size(), 0.0));
    //std::vector<std::vector<double>> sumMatrixSameL4(group1Size + 1, std::vector<double>(group2Size + 1, 0.0));
    //std::vector<std::vector<double>> sumMatrixDiffL4(group1Size + 1, std::vector<double>(group2Size + 1, 0.0));



    // Declare and initialize the seed
    std::mt19937::result_type seed = 42; // Fixed seed value
    g.generator.seed(seed);
    // Run Monte Carlo simulation N times
    for (int n = 0; n < N; ++n) {
        // Initialize or reset Q matrix to INF at the start of each replication
        for (int i = 1; i <= m_1 + 1; ++i) {
            for (int j = 1; j <= m_2 + 1; ++j) {
                for (int k = 1; k <= m_3 + 1; ++k) {
                    for (int l = 1; l <= m_4 + 1; ++l) {

                            Q[i][j][k][l] = INF;
                        }
                    }
                }
            }
        



        // Clear minCosts at the start of each replication
        minCosts.clear();
        
        // Declare and initialize l_1, l_2, and l_3 at the start of each replication
        double l_1 = 0.0;
        double l_2 = 0.0;
        double l_3 = 0.0;
        double l_4 = 0.0;
        double l_5 = 0.0;
    
        // Shuffle edgesByGroup1 and edgesByGroup2
        std::shuffle(g.edgesByGroup1.begin(), g.edgesByGroup1.end(), g.generator);
        std::shuffle(g.edgesByGroup2.begin(), g.edgesByGroup2.end(), g.generator);
        std::shuffle(g.edgesByGroup3.begin(), g.edgesByGroup3.end(), g.generator);
        std::shuffle(g.edgesByGroup4.begin(), g.edgesByGroup4.end(), g.generator);
        std::shuffle(g.edgesByGroup5.begin(), g.edgesByGroup5.end(), g.generator);

        /*
        // Print the sequence of the edges in edgesByGroup1
        std::cout << "Sequence of edges in edgesByGroup1 after shuffle: ";
        for (Edge* edge : g.edgesByGroup1) {
            std::cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        std::cout << std::endl;

        // Print the sequence of the edges in edgesByGroup2
        std::cout << "Sequence of edges in edgesByGroup2 after shuffle: ";
        for (Edge* edge : g.edgesByGroup2) {
            std::cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        std::cout << std::endl;

        // Print the sequence of the edges in edgesByGroup3
        std::cout << "Sequence of edges in edgesByGroup3 after shuffle: ";
        for (Edge* edge : g.edgesByGroup3) {
            std::cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        std::cout << std::endl;
        // Print the sequence of the edges in edgesByGroup4
        std::cout << "Sequence of edges in edgesByGroup4 after shuffle: ";
        for (Edge* edge : g.edgesByGroup4) {
            std::cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        std::cout << std::endl; 
        // Print the sequence of the edges in edgesByGroup5
        std::cout << "Sequence of edges in edgesByGroup5 after shuffle: ";
        for (Edge* edge : g.edgesByGroup5) {
            std::cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        std::cout << std::endl; 
*/
                
        // Generate values based on shuffled sequences for edgesByGroup1 in reverse order
        int group1Weight = group1Size;
        for (Edge* edge : g.edgesByGroup1) {
            edge->group1 = group1Weight;
            group1Weight -= 1; // Decrementing the weight for the next edge
            edge->group2 = 10000; // Setting to infinity as they belong to group1 only
            edge->group3 = 10000; // Setting to negative infinity as they belong to group1 only
            edge->group4 = 10000;
            edge->group5 = -10000;
        }

        // Generate values based on shuffled sequences for edgesByGroup2 in reverse order
        int group2Weight = group2Size;
        for (Edge* edge : g.edgesByGroup2) {
            edge->group2 = group2Weight;
            group2Weight -= 1; // Decrementing the weight for the next edge
            edge->group1 = 10000; // Setting to infinity as they belong to group2 only
            edge->group3 = 10000; // Setting to infinity as they belong to group2 only
            edge->group4 = 10000; // Setting to negative infinity as they belong to group2 only
            edge->group5 = -10000; // Setting to negative infinity as they belong to group2 only
        }

        // Generate values based on shuffled sequences for edgesByGroup3 in reverse order
        int group3Weight = group3Size;
        for (Edge* edge : g.edgesByGroup3) {
            edge->group3 = group3Weight;
            group3Weight -= 1; // Decrementing the weight for the next edge
            edge->group1 = 10000;
            edge->group2 = 10000;
            edge->group4 = 10000;
            edge->group5 = -10000;
        }

        // Generate values based on shuffled sequences for edgesByGroup4 in reverse order
        int group4Weight = group4Size;
        for (Edge* edge : g.edgesByGroup4) {
            edge->group4 = group4Weight;
            group4Weight -= 1; // Decrementing the weight for the next edge
            edge->group1 = 10000;
            edge->group2 = 10000;
            edge->group3 = 10000;
            edge->group5 = -10000;
        }

        // Generate values based on shuffled sequences for edgesByGroup5 in reverse order
        int group5Weight = -group5Size; // Start with a negative size for decrement
        for (Edge* edge : g.edgesByGroup5) {
            edge->group5 = group5Weight;
            group5Weight -= -1; // Decrementing the weight for the next edge in a negative direction
            edge->group1 = 10000;
            edge->group2 = 10000;
            edge->group3 = 10000;
            edge->group4 = 10000;
        }


        /*
        // Print the edges after assigning values
        std::cout << "Edges after assigning values:" << std::endl;
        for (const Edge* edge : g.edges) {
            std::cout << "From: " << edge->from_node 
                    << ", To: " << edge->to_node 
                    << ", Group1: " << edge->group1 
                    << ", Group2: " << edge->group2 
                    << ", Group3: " << edge->group3 
                    << ", Group4: " << edge->group4
                    << std::endl;
        }
        */





        // Assign m_1 values to the edges in edgesByGroup1 in normal order
        for (int i = 0; i < g.edgesByGroup1.size(); i++) {
            g.edgesByGroup1[i]->m_1 = i + 1; // Incremental assignment starting from 1
        }

        // Assign m_2 values to the edges in edgesByGroup2 in normal order
        for (int i = 0; i < g.edgesByGroup2.size(); i++) {
            g.edgesByGroup2[i]->m_2 = i + 1; // Incremental assignment starting from 1
        }

        // Assign m_3 values to the edges in edgesByGroup3 in normal order
        for (int i = 0; i < g.edgesByGroup3.size(); i++) {
            g.edgesByGroup3[i]->m_3 = i + 1; // Incremental assignment starting from 1
        }
            // Assign m_4 values to the edges in edgesByGroup4 in normal order
        for (int i = 0; i < g.edgesByGroup4.size(); i++) {
            g.edgesByGroup4[i]->m_4 = i + 1; // Incremental assignment starting from 1
        }
            // Assign m_5 values to the edges in edgesByGroup5 in normal order
        for (int i = 0; i < g.edgesByGroup5.size(); i++) {
            g.edgesByGroup5[i]->m_5 = i + 1; // Incremental assignment starting from 1
        }
        

    /* 
    
        // Print m_1 values of the edges in edgesByGroup1
        cout << "m_1 values in edgesByGroup1: ";
        for (Edge* edge : g.edgesByGroup1) {
            cout << edge->m_1 << ", ";
        }
        cout << endl;

        // Print m_2 values of the edges in edgesByGroup2
        cout << "m_2 values in edgesByGroup2: ";
        for (Edge* edge : g.edgesByGroup2) {
            cout << edge->m_2 << ", ";
        }
        cout << endl;

        // Print m_3 values of the edges in edgesByGroup3
        cout << "m_3 values in edgesByGroup3: ";
        for (Edge* edge : g.edgesByGroup3) {
            cout << edge->m_3 << ", ";
        }
        cout << endl;
        
        // Print m_4 values of the edges in edgesByGroup3
        cout << "m_4 values in edgesByGroup3: ";
        for (Edge* edge : g.edgesByGroup4) {
            cout << edge->m_4 << ", ";
        }
        cout << endl;
        */
        // Sort the original graph
        std::sort(g.edges.begin(), g.edges.end(), compareEdges);
    /*   
        // Print the sorted edges
        std::cout << "Sorted Edges:" << std::endl;
        for (const Edge* edge : g.edges) {
            std::cout << "From: " << edge->from_node 
                    << ", To: " << edge->to_node 
                    << ", Group1: " << edge->group1 
                    << ", Group2: " << edge->group2 
                    << ", Group3: " << edge->group3
                    << ", Group4: " << edge->group4 
                    << std::endl;
        }
        */

        // Vector to store MSTs and their costs
        std::vector<std::vector<MSTEdge>> msts;
        std::vector<std::vector<int>> costVectors;
        std::vector<int> totalCosts;
 
        

        // Iterate over combinations for m1, m2, m3, and m4
        for (int v_1 = 1; v_1 <= m_1 + 1; ++v_1) {
            for (int v_2 = 1; v_2 <= m_2 + 1; ++v_2) {
                for (int v_3 = 1; v_3 <= m_3 + 1; ++v_3) {
                    std::cout << "Verfication Ongoing for n = " << n << " and v_1 = " << v_1 << " and v_2 = " << v_2 << " and v_3 = " << v_3 << endl;
                    for (int v_4 = 1; v_4 <= m_4 + 1; ++v_4) {
                        // std::cout << "Combination: (" << v_1 << ", " << v_2 << ", " << v_3 << ", " << v_4 << ")" << std::endl;

                        int cost_m1, cost_m2, cost_m3, cost_m4;

                        // Check if we're in the additional iteration beyond the edges array size
                        if (v_1 == m_1 + 1) {
                            // Assign a default or special value for cost_m1 when v_1 is beyond the last element
                            cost_m1 = 10000;  // Example: default value
                        } else {
                            cost_m1 = g.edgesByGroup1[v_1 - 1]->m_1;
                        }

                        if (v_2 == m_2 + 1) {
                            // Assign a default or special value for cost_m2 when v_2 is beyond the last element
                            cost_m2 = 10000;  // Example: default value
                        } else {
                            cost_m2 = g.edgesByGroup2[v_2 - 1]->m_2;
                        }

                        if (v_3 == m_3 + 1) {
                            // Assign a default or special value for cost_m3 when v_3 is beyond the last element
                            cost_m3 = 10000;  // Example: default value
                        } else {
                            cost_m3 = g.edgesByGroup3[v_3 - 1]->m_3;
                        }

                        if (v_4 == m_4 + 1) {
                            // Assign a default or special value for cost_m4 when v_4 is beyond the last element
                            cost_m4 = 10000;  // Example: default value
                        } else {
                            cost_m4 = g.edgesByGroup4[v_4 - 1]->m_4;
                        }

                        // Now you can use cost_m1, cost_m2, cost_m3, and cost_m4 for further calculations
                    



                    //std::cout << "Updated costs_m1: " << cost_m1 << std::endl;
                    //std::cout << "Updated costs_m2: " << cost_m2 << std::endl;
                
                    std::vector<Edge*> graph = g.edges;
                    
                    // Remove edges whose first four costs are greater than cost_m1, cost_m2, cost_m3, and cost_m4
                    auto newEnd = std::remove_if(graph.begin(), graph.end(), [&](Edge* edge) {
                        bool shouldRemove = (edge->group1 < cost_m1 || edge->group2 < cost_m2 || edge->group3 < cost_m3 || edge->group4 < cost_m4);

                                //std::cout << "Evaluating edge with group1 cost: " << edge->group1 
                                        //<< ", group2 cost: " << edge->group2 
                                            //<< ", group3: " << edge->group3 
                                            //<< ". Should remove: " << shouldRemove << std::endl;
                                            return shouldRemove;
                    });

                    graph.erase(newEnd, graph.end());

                    // After removing edges
                    for (const Edge* edge : graph) {
                        //std::cout << "Edge in graph: " << edge->from_node << " - " << edge->to_node << std::endl;
                    }

                    // Check if there are enough edges for a connected graph (V-1 edges are required)
                    if (graph.size() < V - 1) {
                    //std::cout << "Not enough edges for a connected graph. No feasible solution." << std::endl;
                        continue;
                    }

                    // Apply Kruskal's algorithm to find the minimum spanning tree
                    UnionFind uf(V);
                    std::vector<MSTEdge> mst;
                    for (const Edge* edge : graph) {
                        int u = edge->from_node;
                        int v = edge->to_node;

                        // Check if adding this edge creates a cycle
                        if (uf.find(u) != uf.find(v)) {
                            uf.unite(u, v);

                            // Construct MSTEdge using the Edge data
                            MSTEdge mstEdge(u, v, v, v, {}, edge->group1, edge->group2, edge->group3, edge->group4, edge->group5);
                            mst.push_back(mstEdge);
                        }
                    }

                    // Check if the MST is connected
                    std::vector<std::vector<int>> adjList(V);
                    for (const MSTEdge& edge : mst) {
                        // Assuming edge has v_1, v_2, v_3, and v_4 as vertices involved in the edge
                        adjList[edge.v_1].push_back(edge.v_2);
                        adjList[edge.v_2].push_back(edge.v_1);

                        adjList[edge.v_1].push_back(edge.v_3);
                        adjList[edge.v_3].push_back(edge.v_1);

                        adjList[edge.v_1].push_back(edge.v_4);
                        adjList[edge.v_4].push_back(edge.v_1);

                        adjList[edge.v_2].push_back(edge.v_3);
                        adjList[edge.v_3].push_back(edge.v_2);

                        adjList[edge.v_2].push_back(edge.v_4);
                        adjList[edge.v_4].push_back(edge.v_2);

                        adjList[edge.v_3].push_back(edge.v_4);
                        adjList[edge.v_4].push_back(edge.v_3);
                    }

                    if (mst.size() < V - 1) {
                        //std::cout << "Not enough edges for a connected graph. " << std::endl;
                        continue;
                    }
            /*      
                    // Print the minimum spanning tree (MST)
                    std::cout << "Minimum Spanning Tree (MST) for combination (" << v_1 << ", " << v_2 << ", " << v_3 << ", " << v_4 << "):" << std::endl;
                    for (const MSTEdge& edge : mst) {
                        std::cout << "Edge: (" << edge.v_1 << ", " << edge.v_2 << "), Group1: " << edge.cost_c1 
                                << ", Group2: " << edge.cost_c2 << ", Group3: " << edge.cost_c3
                                << ", Group4: " << edge.cost_c4 << ", Group5: " << edge.cost_c5 << std::endl;
                    }

        */         

                    // Calculate the total cost of the minimum spanning tree
                    long long totalCost = 0;  
                    for (const MSTEdge& edge : mst) {
                        totalCost += edge.cost_c5;
                    }

                    // Calculate the minimum costs for this combination
                    int min_c1 = std::numeric_limits<int>::max();
                    int min_c2 = std::numeric_limits<int>::max();
                    int min_c3 = std::numeric_limits<int>::max();
                    int min_c4 = std::numeric_limits<int>::max();
                    int min_c5 = std::numeric_limits<int>::max();

                    for (const MSTEdge& edge : mst) {
                        if (edge.cost_c1 < min_c1) {
                            min_c1 = edge.cost_c1;
                        }
                        if (edge.cost_c2 < min_c2) {
                            min_c2 = edge.cost_c2;
                        }
                        if (edge.cost_c3 < min_c3) {
                            min_c3 = edge.cost_c3;
                        }
                        if (edge.cost_c4 < min_c4) {
                            min_c4 = edge.cost_c4;
                        }
                        if (edge.cost_c5 < min_c5) {
                            min_c5 = -edge.cost_c5;
                        }
                    }

                    // Push the minimum costs tuple into the minCosts vector
                    // Push the minimum costs tuple into the minCosts vector for 5 groups
                    minCosts.push_back(std::make_tuple(min_c1, min_c2, min_c3, min_c4, min_c5, totalCost));


                    /*
                    // Print the Minimum of cost_c1 and cost_c2
                    std::cout << "Minimum(" << min_c1 << "," << min_c2 << "," << min_c3 << "," << min_c4 << "," << totalCost << ")" << std::endl; */
                    
                    int v_hat_c1 = v_1; // Initialize with an invalid value
                    int v_hat_c2 = v_2; // Initialize with an invalid value
                    int v_hat_c3 = v_3;
                    int v_hat_c4 = v_4;

                    // Print the resulting v_hat vectors
                    //std::cout << "v_hat=(" << v_hat_c1 << ", " << v_hat_c2 << ")";
                    //std::cout << std::endl;
                
                // Update Q_v matrix with the total cost at position v
                    Q[v_hat_c1][v_hat_c2][v_hat_c3][v_hat_c4] = totalCost;
                    /*
                    // Print the updated Q matrix for the current replication
                    std::cout << "Updated Q matrix for replication " << n+1 << ":" << std::endl;

                    for (int i = 1; i <= m_1; ++i) {
                        std::cout << "Slice " << i << ":" << std::endl;
                        for (int j = 1; j <= m_2; ++j) {
                            for (int k = 1; k <= m_3; ++k) {
                                std::cout << Q[i][j][k];
                                if (k < m_3) std::cout << ", ";
                            }
                            std::cout << std::endl;
                        }
                        std::cout << std::endl;
                    }
                    */

                
                    std::vector<std::vector<MSTEdge>> msts;
                    std::vector<int> totalCosts;
                    
                    //std::cout << std::endl << "]" << std::endl;
                    //std::cout << "Total MST Cost for combination (" << v_1 << ", " << v_2 << "): " << totalCost << std::endl;
                
                    msts.push_back(mst);
                    totalCosts.push_back(totalCost);
                
                    // Check if R_v̂ is zero for combination of four vertices (v_1, v_2, v_3, v_4), if so, skip iteration
                    if (R[v_1][v_2][v_3][v_4] == 0) {
                        continue;
                    }

                    // Loop over the range of values for each vertex (v_1 to v_hat_c1, v_2 to v_hat_c2, etc.)
                    for (int v1_ = v_1; v1_ <= v_hat_c1; v1_++) {
                        for (int v2_ = v_2; v2_ <= v_hat_c2; v2_++) {
                            for (int v3_ = v_3; v3_ <= v_hat_c3; v3_++) {
                                for (int v4_ = v_4; v4_ <= v_hat_c4; v4_++) {
                                    R[v1_][v2_][v3_][v4_] = 0;
                                }
                            }
                        }
                    }


                    // Find the maximum value in Q within the range that’s less than 1100000
                    int maxVal = Q[0][0][0][0];  // Initialize with the first element of Q, assuming Q has 4 dimensions

                    // Iterate over all 4 dimensions of Q
                    for (int i = 0; i < m_1 + 1; ++i) {  // Assuming size of first dimension is 2
                        for (int j = 0; j < m_2 + 1; ++j) {  // Assuming size of second dimension is 2
                            for (int k = 0; k < m_3 + 1; ++k) {  // Assuming size of third dimension is 4 (for classes)
                                for (int l = 0; l < m_4 + 1; ++l) {  // Assuming size of fourth dimension is 6
                                    if (Q[i][j][k][l] > maxVal && Q[i][j][k][l] < 1100000) {
                                        maxVal = Q[i][j][k][l];
                                    }
                                }
                            }
                        }
                    }




                    // Phase-2
                    // Phase-2: Updated for up to v_4
                    for (int v_1 = m_1 + 1; v_1 >= 1; --v_1) {
                        for (int v_2 = m_2 + 1; v_2 >= 1; --v_2) {
                            for (int v_3 = m_3 + 1; v_3 >= 1; --v_3) {
                                for (int v_4 = m_4 + 1; v_4 >= 1; --v_4) {
                                    // Ensure that the value in Q is less than 1000000
                                    if (Q[v_1][v_2][v_3][v_4] < 1000000) {
                                        
                                        // k = 1: Compare with the previous v_1 dimension
                                        if (v_1 > 1 && Q[v_1][v_2][v_3][v_4] <= Q[v_1 - 1][v_2][v_3][v_4]) {
                                            Q[v_1 - 1][v_2][v_3][v_4] = Q[v_1][v_2][v_3][v_4];
                                        }

                                        // k = 2: Compare with the previous v_2 dimension
                                        if (v_2 > 1 && Q[v_1][v_2][v_3][v_4] <= Q[v_1][v_2 - 1][v_3][v_4]) {
                                            Q[v_1][v_2 - 1][v_3][v_4] = Q[v_1][v_2][v_3][v_4];
                                        }

                                        // k = 3: Compare with the previous v_3 dimension
                                        if (v_3 > 1 && Q[v_1][v_2][v_3][v_4] <= Q[v_1][v_2][v_3 - 1][v_4]) {
                                            Q[v_1][v_2][v_3 - 1][v_4] = Q[v_1][v_2][v_3][v_4];
                                        }

                                        // k = 4: Compare with the previous v_4 dimension
                                        if (v_4 > 1 && Q[v_1][v_2][v_3][v_4] <= Q[v_1][v_2][v_3][v_4 - 1]) {
                                            Q[v_1][v_2][v_3][v_4 - 1] = Q[v_1][v_2][v_3][v_4];
                                        }
                                    }
                                }
                            }
                        }
                    }

                    /*
                    // Print updated Q matrix after each replication for 3 groups
                    std::cout << "Updated Q matrix after replacement for replication " << n + 1 << ":" << std::endl;
                    for (int i = 1; i <= m_1; ++i) {
                        std::cout << "[ ";
                        for (int j = 1; j <= m_2; ++j) {
                            std::cout << "[ ";
                            for (int k = 1; k <= m_3; ++k) {
                                std::cout << Q[i][j][k];
                                if (k < m_3) {
                                    std::cout << ", ";
                                }
                            }
                            std::cout << " ]";
                            if (j < m_2) {
                                std::cout << ", ";
                            }
                        }
                        std::cout << " ]" << std::endl;
                    } */
                    }
                }
            }
        }

        // Find non-dominated solutions for 5 groups
        std::set<int> nonDominatedIndices;
        for (size_t i = 0; i < minCosts.size(); ++i) {
            bool isDominated = false;
            for (size_t j = 0; j < minCosts.size(); ++j) {
                if (i != j) {
                    // Check for domination in all 5 dimensions
                    if (std::get<0>(minCosts[i]) <= std::get<0>(minCosts[j]) &&
                        std::get<1>(minCosts[i]) <= std::get<1>(minCosts[j]) &&
                        std::get<2>(minCosts[i]) <= std::get<2>(minCosts[j]) &&
                        std::get<3>(minCosts[i]) <= std::get<3>(minCosts[j]) &&
                        std::get<4>(minCosts[i]) <= std::get<4>(minCosts[j]) &&
                        (std::get<0>(minCosts[i]) < std::get<0>(minCosts[j]) ||
                        std::get<1>(minCosts[i]) < std::get<1>(minCosts[j]) ||
                        std::get<2>(minCosts[i]) < std::get<2>(minCosts[j]) ||
                        std::get<3>(minCosts[i]) < std::get<3>(minCosts[j]) ||
                        std::get<4>(minCosts[i]) < std::get<4>(minCosts[j]))) {
                        isDominated = true;
                        break;
                    }
                }
            }
            if (!isDominated) {
                nonDominatedIndices.insert(i);
            }
        }
        
/*
        // Print non-dominated solutions
        std::cout << "Non-dominated solutions for replication " << n + 1 << ":" << std::endl;
        for (int index : nonDominatedIndices) {
            std::cout << "Combination (" 
                    << std::get<0>(minCosts[index]) << ", " 
                    << std::get<1>(minCosts[index]) << ", " 
                    << std::get<2>(minCosts[index]) << ", " 
                    << std::get<3>(minCosts[index]) <<  ", " 
                    << std::get<4>(minCosts[index]) << "), Total Cost: " 
                    << std::get<5>(minCosts[index]) << std::endl;
        }
*/
        

        // Compute l_1, l_2, l_3, and l_4 based on non-dominated points
        std::vector<int> l_1_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_2_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_3_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_4_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_5_values(nonDominatedIndices.size(), 0);




        // Create a vector of survival signature matrices
        std::vector<std::vector<std::vector<std::vector<std::vector<int>>>>> survivalMatrices(
            group5Size + 1,
            std::vector<std::vector<std::vector<std::vector<int>>>>(
                group4Size + 1,
                std::vector<std::vector<std::vector<int>>>(
                    group3Size + 1,
                    std::vector<std::vector<int>>(
                        group1Size + 1,
                        std::vector<int>(group2Size + 1, 0)))));






        int i = 0;
        for (int index : nonDominatedIndices) 
        {
            
            l_1_values[i] = group1Size - std::get<0>(minCosts[index]);
            l_2_values[i] = group2Size - std::get<1>(minCosts[index]);
            l_3_values[i] = group3Size - std::get<2>(minCosts[index]);
            l_4_values[i] = group4Size - std::get<3>(minCosts[index]);
            l_5_values[i] = group5Size - std::get<4>(minCosts[index]);

            
/*
            // Print in the desired format for 5 groups
            std::cout << "l_1 " << (l_1_values[i] < 0 ? "= 0" : (l_1_values[i] == 0 ? "> 0" : "> " + std::to_string(l_1_values[i]))) << ", "
                    << "l_2 " << (l_2_values[i] < 0 ? "= 0" : (l_2_values[i] == 0 ? "> 0" : "> " + std::to_string(l_2_values[i]))) << ", "
                    << "l_3 " << (l_3_values[i] < 0 ? "= 0" : (l_3_values[i] == 0 ? "> 0" : "> " + std::to_string(l_3_values[i]))) << ", "
                    << "l_4 " << (l_4_values[i] < 0 ? "= 0" : (l_4_values[i] == 0 ? "> 0" : "> " + std::to_string(l_4_values[i]))) << ", "
                    << "l_5 " << (l_5_values[i] < 0 ? "= 0" : (l_5_values[i] == 0 ? "> 0" : "> " + std::to_string(l_5_values[i]))) << "\n";
*/

            ++i; // Increment the index

        } 


            // Populate the survival matrices based on l_1, l_2, l_3, and l_4 values
            for (int r = 0; r < (int)l_1_values.size(); ++r) {
            //    std::cout << "Processing r = " << r << std::endl;

                for (int q = 0; q <= group5Size; ++q) {
                    for (int p = 0; p <= group4Size; ++p) {
                        for (int k = 0; k <= group3Size; ++k) {

                            for (int i = 0; i <= group1Size; ++i) {
                                for (int j = 0; j <= group2Size; ++j) {
        

        
                                    if (i > l_1_values[r] && 
                                        j > l_2_values[r] && 
                                        k > l_3_values[r] &&
                                        p > l_4_values[r] &&
                                        q > l_5_values[r]) {


        
                                        survivalMatrices[q][p][k][i][j] = 1;

                                    }
                                }
                            }
                        }
                    }
                }
            }
            
        

        for (size_t q = 0; q <= group5Size; ++q) {
            for (size_t p = 0; p <= group4Size; ++p) {
                for (size_t k = 0; k <= group3Size; ++k) {
                    //std::cout << "Survival matrix for l5 = " << q << ", l4 = " << p << ", l3 = " << k << ":\n";
                    for (size_t i = 0; i <= group1Size; ++i) {
                        for (size_t j = 0; j <= group2Size; ++j) {
                            //std::cout << survivalMatrices[q][p][k][i][j] << " ";
                            accumulatedMatrices[q][p][k][i][j] += survivalMatrices[q][p][k][i][j];
                        }
                        //std::cout << std::endl;
                    }
                    //std::cout << std::endl; // spacing between matrices
                }
            }
        }

    }


    // End time
    auto end = std::chrono::high_resolution_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double seconds = duration.count() / 1'000'000.0;
    



    /*
    for (size_t q = 0; q <= group5Size; ++q) {
        for (size_t p = 0; p <= group4Size; ++p) {
            for (size_t k = 0; k <= group3Size; ++k) {
                std::cout << "Averaged matrix l5 = " << q << ", l4 = " << p << ", l3 = " << k << ":\n";
                for (size_t i = 0; i <= group1Size; ++i) {
                    for (size_t j = 0; j <= group2Size; ++j) {
                        
                        std::cout << std::fixed << std::setprecision(4)
                            << static_cast<double>(accumulatedMatrices[q][p][k][i][j]) / double(N) << " ";
                    
                    }
                    std::cout << std::endl;  // next row
                }
                std::cout << std::endl; // extra spacing between matrices
            }
        }
    }
    */

    std::string outFileName = "Signature_" + dataFileName + "_" + "MOBST" + ".txt";
    std::ofstream out(outFileName);

    if (!out.is_open()) {
        std::cerr << "ERROR: could not open " << outFileName << " for writing.\n";
        return 1;
    }

    out << "Signature_" << dataFileName << "_" << "MOBST" << "\n";
    out << "Dims: i=" << (group1Size + 1)
        << " j=" << (group2Size + 1)
        << " k=" << (group3Size + 1)
        << " p=" << (group4Size + 1)
        << " q=" << (group5Size + 1) << "\n\n";

    for (size_t q = 0; q <= group5Size; ++q)
    {
        for (size_t p = 0; p <= group4Size; ++p)
        {
            for (size_t k = 0; k <= group3Size; ++k)
            {
                out << "Averaged matrix l5 = " << q << ", l4 = " << p << ", l3 = " << k << ":\n";

                for (size_t i = 0; i <= group1Size; ++i)
                {
                    for (size_t j = 0; j <= group2Size; ++j)
                    {
                        out << std::fixed << std::setprecision(4)
                            << static_cast<double>(accumulatedMatrices[q][p][k][i][j]) / double(N) << " ";
                    }
                    out << "\n";
                }
                out << "\n";
            }
        }
    }

    out.close();
    std::cout << "Signature written to " << outFileName << "\n";


    std::cout << "Duration in seconds: " << seconds << " seconds" << std::endl;

    cout << "Total estimation time rate: " << std::setprecision(6) << seconds/(N) << "seconds" << endl;


    return 0;
}



