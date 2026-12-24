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
// Edge structure to represent an edge
struct Edge {
    int from_node;
    int to_node;
    int group1;
    int group2;
    int group3;
    int group4;
    int m_1; // Added member for group 1
    int m_2; // Added member for group 2
    int m_3; // Added member for group 3
    int m_4; // Added member for group 4
    
    Edge(int from, int to) : from_node(from), to_node(to) {}
};

// Struct to represent minimum spanning tree edges  
struct MSTEdge {  
    int v_1, v_2, v_3;
    std::vector<int> weights;
    int cost_c1, cost_c2, cost_c3, cost_c4;

    MSTEdge(int v1, int v2, int v3, const std::vector<int>& w, int c1, int c2, int c3, int c4) 
        : v_1(v1), v_2(v2), v_3(v3), weights(w), cost_c1(c1), cost_c2(c2), cost_c3(c3), cost_c4(c4) {}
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

// Comparator for sorting edges with 4 groups
bool compareEdges(const Edge* edge1, const Edge* edge2) {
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
    
    // If group4, group3, and group1 are equal, compare based on group2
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
    else {
        edgesByGroup4.push_back(edge);
    }

    adj[from].push_back(edge);
    adj[to].push_back(edge);
}








// Function to check if a cost vector dominates two other cost vectors
bool isDominated(const std::vector<int>& costVector1, const std::vector<int>& costVector2, const std::vector<int>& costVector3) {
    for (size_t i = 0; i < costVector1.size(); ++i) {
        // If costVector1 is less than either costVector2 or costVector3 in any dimension, it doesn't dominate
        if (costVector1[i] < costVector2[i] || costVector1[i] < costVector3[i]) {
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
    int N = 100; // Number of Monte Carlo simulations
    int V = 82;  // Number of nodes
    Graph g(V, 171);


    string File_name = "AIRPLANE_AT_K4.txt";
    string dataFileName = File_name.substr(0, File_name.find_last_of('.'));  // "ATRN10"

    
    readGraphFromFile(g, File_name);

    //readGraphFromFile(g, "4_class_example_network.txt");

   
    
    // Determine group sizes after adding the edge
    int group1Size = g.edgesByGroup1.size();
    int group2Size = g.edgesByGroup2.size();
    int group3Size = g.edgesByGroup3.size();
    int group4Size = g.edgesByGroup4.size();
    int m_1 = group1Size;  
    int m_2 = group2Size; 
    int m_3 = group3Size; 
    int m_4 = group4Size;
    int M = (m_1+m_2+m_3+m_4);

/*
    std::cout << "Group sizes:\n";
    std::cout << "Group 1: " << group1Size << "\n";
    std::cout << "Group 2: " << group2Size << "\n";
    std::cout << "Group 3: " << group3Size << "\n";
    std::cout << "Group 4: " << group4Size << "\n";
*/


    const int INF = std::numeric_limits<int>::max();

    // Adjust the vectors to support 3 dimensions: m1, m2, and m3
    std::vector<std::vector<std::vector<int>>> R(m_1 + 2, std::vector<std::vector<int>>(m_2 + 2, std::vector<int>(m_3 + 2, 1)));
    std::vector<std::vector<std::vector<int>>> Q(m_1 + 2, 
        std::vector<std::vector<int>>(m_2 + 2, 
            std::vector<int>(m_3 + 2, INF)));


    // Now `minCosts` can store tuples with three indices and a cost
    std::vector<std::tuple<int, int, int, int, int>> minCosts;


    std::vector<std::vector<std::vector<std::vector<int>>>> accumulatedMatrices(
        group4Size + 1,
        std::vector<std::vector<std::vector<int>>>(
            group3Size + 1,
            std::vector<std::vector<int>>(
                group1Size + 1,
                std::vector<int>(group2Size + 1, 0))));

  
    // Create a survival signature matrix to store the combined result
    //std::vector<std::vector<int>> combinedMatrix(group1Size + 1, std::vector<int>(group2Size + 1, 0));

    //std::vector<std::vector<double>> sumMatrix(combinedMatrix.size(), std::vector<double>(combinedMatrix[0].size(), 0.0));
    //std::vector<std::vector<double>> sumMatrixSameL4(group1Size + 1, std::vector<double>(group2Size + 1, 0.0));
    //std::vector<std::vector<double>> sumMatrixDiffL4(group1Size + 1, std::vector<double>(group2Size + 1, 0.0));


    // Start measuring time
    auto startTime = std::chrono::high_resolution_clock::now();

    // Declare and initialize the seed
    std::mt19937::result_type seed = 42; // Fixed seed value
    g.generator.seed(seed);


    // Run Monte Carlo simulation N times
    for (int n = 0; n < N; ++n) {
        // Initialize or reset Q matrix to zero at the start of each replication
        for (int i = 1; i <= m_1 +1; ++i) {
            for (int j = 1; j <= m_2 +1; ++j) {
                for (int k = 1; k <= m_3 +1; ++k) {
                    Q[i][j][k] = INF;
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
    
        // Shuffle edgesByGroup1 and edgesByGroup2
        std::shuffle(g.edgesByGroup1.begin(), g.edgesByGroup1.end(), g.generator);
        std::shuffle(g.edgesByGroup2.begin(), g.edgesByGroup2.end(), g.generator);
        std::shuffle(g.edgesByGroup3.begin(), g.edgesByGroup3.end(), g.generator);
        std::shuffle(g.edgesByGroup4.begin(), g.edgesByGroup4.end(), g.generator);
    
        

    /*
        //Print the sequence of the edges in edgesByGroup1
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
*/





        // Generate values based on shuffled sequences for edgesByGroup1 in reverse order
        int group1Weight = group1Size;
        for (Edge* edge : g.edgesByGroup1) {
            edge->group1 = group1Weight;
            group1Weight -= 1; // Decrementing the weight for the next edge
            edge->group2 = M; // Setting to infinity as they belong to group1 only
            edge->group3 = M; // Setting to negative infinity as they belong to group1 only
            edge->group4 = -M;
        }

        // Generate values based on shuffled sequences for edgesByGroup2 in reverse order
        int group2Weight = group2Size;
        for (Edge* edge : g.edgesByGroup2) {
            edge->group2 = group2Weight;
            group2Weight -= 1; // Decrementing the weight for the next edge
            edge->group1 = M; // Setting to infinity as they belong to group2 only
            edge->group3 = M; // Setting to negative infinity as they belong to group2 only
            edge->group4 = -M;
        }

        // Generate values based on shuffled sequences for edgesByGroup2 in reverse order
        int group3Weight = group3Size;
        for (Edge* edge : g.edgesByGroup3) {
            edge->group3 = group3Weight;
            group3Weight -= 1; // Decrementing the weight for the next edge
            edge->group1 = M;
            edge->group2 = M;// Setting to infinity as they belong to group2 only
            edge->group4 = -M; // Setting to negative infinity as they belong to group2 only
        }

        // Generate values based on shuffled sequences for edgesByGroup3 in reverse order
        int group4Weight = -group4Size;
        for (Edge* edge : g.edgesByGroup4) {
            edge->group4 = group4Weight;
            group4Weight -= -1; // Decrementing the weight for the next edge
            edge->group1 = M; // Setting to infinity as they belong to group3 only
            edge->group2 = M;
            edge->group3 = M;// Setting to negative infinity as they belong to group3 only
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
            // Assign m_4 values to the edges in edgesByGroup3 in normal order
        for (int i = 0; i < g.edgesByGroup4.size(); i++) {
            g.edgesByGroup4[i]->m_4 = i + 1; // Incremental assignment starting from 1
        }

     
    /*\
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
    
        // Iterate over combinations for m1, m2, and m3
        for (int v_1 = 1; v_1 <= m_1 + 1; ++v_1) {
            
            //std::cout << "Verfication Ongoing for n = " << n << " and v_1 = " << v_1 << endl;
            
            for (int v_2 = 1; v_2 <= m_2 + 1; ++v_2) {
                for (int v_3 = 1; v_3 <= m_3 + 1; ++v_3) {
                  //  std::cout << "Combination: (" << v_1 << ", " << v_2 << ", " << v_3 << ")" << std::endl;

                    int cost_m1, cost_m2, cost_m3;

                    // Check if we're in the additional iteration beyond the edges array size
                    if (v_1 == m_1 + 1) {
                        // Assign a default or special value for cost_m1 when v_1 is beyond the last element
                        cost_m1 = M;  // Example: default value
                    } else {
                        cost_m1 = g.edgesByGroup1[v_1 - 1]->m_1;
                    }

                    if (v_2 == m_2 + 1) {
                        // Assign a default or special value for cost_m2 when v_2 is beyond the last element
                        cost_m2 = M;  // Example: default value
                    } else {
                        cost_m2 = g.edgesByGroup2[v_2 - 1]->m_2;
                    }

                    if (v_3 == m_3 + 1) {
                        // Assign a default or special value for cost_m3 when v_3 is beyond the last element
                        cost_m3 = M;  // Example: default value
                    } else {
                        cost_m3 = g.edgesByGroup3[v_3 - 1]->m_3;
                    }
        



                    //std::cout << "Updated costs_m1: " << cost_m1 << std::endl;
                    //std::cout << "Updated costs_m2: " << cost_m2 << std::endl;
                
                    std::vector<Edge*> graph = g.edges;
                    
                    // Remove edges whose first three costs are greater than cost_m1, cost_m2, and cost_m
                    auto newEnd = std::remove_if(graph.begin(), graph.end(), [&](Edge* edge) {
                                bool shouldRemove = (edge->group1 < cost_m1 || edge->group2 < cost_m2 || edge->group3 < cost_m3);
                    

                                //std::cout << "Evaluating edge with group1 cost: " << edge->group1 
                                        //<< ", group2 cost: " << edge->group2 
                                            //<< ", group3: " << edge->group3 
                                            //<< ". Should remove: " << shouldRemove << std::endl;
                                            return shouldRemove;
                    });

                //     size_t originalSize = graph.size();

                    //cout << " Graph Size = " << graph.size() << endl;

                    graph.erase(newEnd, graph.end());

                    //cout << " Graph Size after erasure = " << graph.size() << endl;

                /*\
                    std::cout
                        << "Removed "
                        << originalSize - graph.size()
                        << " edges\n";
                

                    // After removing edges
                    for (const Edge* edge : graph) {
                        //std::cout << "Edge in graph: " << edge->from_node << " - " << edge->to_node << std::endl;
                    }
                */

                    // Check if there are enough edges for a connected graph (V-1 edges are required)
                    if (graph.size() < V - 1) {
                        std::cout << "Not enough edges for a connected graph. No feasible solution. Graph Size = " << graph.size() << std::endl;
                        continue;
                    }

                    //cout << "CHECKING" << endl;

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
                            MSTEdge mstEdge(u, v, v, {}, edge->group1, edge->group2, edge->group3, edge->group4);
                            mst.push_back(mstEdge);
                        }
                    }

                    // Check if the MST is connected
                    std::vector<std::vector<int>> adjList(V);
                    
                    for (const MSTEdge& edge : mst) {
                        adjList[edge.v_1].push_back(edge.v_2);
                        adjList[edge.v_2].push_back(edge.v_1);
                        adjList[edge.v_1].push_back(edge.v_3);
                        adjList[edge.v_3].push_back(edge.v_1);
                        adjList[edge.v_2].push_back(edge.v_3);
                        adjList[edge.v_3].push_back(edge.v_2);
                    }

                    if (mst.size() < V - 1) {
                        std::cout << "Not enough edges for a connected graph from mst.size. " << std::endl;
                        continue;
                    }
                   
                    /*
                    // Print the minimum spanning tree (MST)
                    std::cout << "Minimum Spanning Tree (MST) for combination (" << v_1 << ", " << v_2 << ", " << v_3 << "):" << std::endl;
                    for (const MSTEdge& edge : mst) {
                        std::cout << "Edge: (" << edge.v_1 << ", " << edge.v_2 << "), Group1: " << edge.cost_c1 
                                << ", Group2: " << edge.cost_c2 << ", Group3: " << edge.cost_c3 << std::endl;
                    }
                    */
                    
                     
                    

                    // Calculate the total cost of the minimum spanning tree
                    long long totalCost = 0;  
                    for (const MSTEdge& edge : mst) {
                        totalCost += edge.cost_c4;
                    }

                    // Calculate the minimum costs for this combination
                    int min_c1 = std::numeric_limits<int>::max();
                    int min_c2 = std::numeric_limits<int>::max();
                    int min_c3 = std::numeric_limits<int>::max();
                    int min_c4 = std::numeric_limits<int>::max();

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
                            min_c4 = -edge.cost_c4;
                        }
                    }

                    // Push the minimum costs tuple into the minCosts vector
                    minCosts.push_back(std::make_tuple(min_c1, min_c2, min_c3, min_c4, totalCost));

                    
                    // Print the Minimum of cost_c1 and cost_c2
                    //std::cout << "Minimum(" << min_c1 << "," << min_c2 << "," << min_c3 << "," << min_c4 << "," << totalCost << ")" << std::endl; 
                    
                    
                    int v_hat_c1 = v_1; // Initialize with an invalid value
                    int v_hat_c2 = v_2; // Initialize with an invalid value
                    int v_hat_c3 = v_3;

                    // Print the resulting v_hat vectors
                    //std::cout << "v_hat=(" << v_hat_c1 << ", " << v_hat_c2 << ")";
                    //std::cout << std::endl;
                
                // Update Q_v matrix with the total cost at position v
                    Q[v_hat_c1][v_hat_c2][v_hat_c3] = totalCost;
                    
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
                    //std::cout << "Total MST Cost for combination (" << v_1 << ", " << v_2 << ",  " << v_3 << "): " << totalCost << std::endl;
                
                    msts.push_back(mst);
                    totalCosts.push_back(totalCost);
                
                    // Check if R_v̂ is zero, if so, skip iteration 
                    if (R[v_1][v_2][v_3] == 0) {
                        continue;
                    }

                    for (int v1_ = v_1; v1_ <= v_hat_c1; v1_++) {
                        for (int v2_ = v_2; v2_ <= v_hat_c2; v2_++) {
                            for (int v3_ = v_3; v3_ <= v_hat_c3; v3_++) {
                                R[v1_][v2_][v3_] = 0;
                            }
                        }
                    }

                    // Find the maximum value in Q within the range that’s less than 1100000
                    int maxVal = Q[0][0][0];
                    for (int i = 0; i < m_1 + 1; ++i) {
                        for (int j = 0; j < m_2 + 1; ++j) {
                            for (int k = 0; k < m_3 + 1; ++k) { // Assuming Q has a third dimension size of 6
                                if (Q[i][j][k] > maxVal && Q[i][j][k] < 1100000) {
                                    maxVal = Q[i][j][k];
                                }
                            }
                        }
                    }

                    // Phase-2
                    for (int v_1 = m_1 + 1; v_1 >= 1; --v_1) {
                        for (int v_2 = m_2 + 1; v_2 >= 1; --v_2) {
                            for (int v_3 = m_3 + 1; v_3 >= 1; --v_3) {
                                if (Q[v_1][v_2][v_3] < 1000000) {
                                    
                                    // k = 1
                                    if (v_1 > 1 && Q[v_1][v_2][v_3] <= Q[v_1 - 1][v_2][v_3]) {
                                        Q[v_1 - 1][v_2][v_3] = Q[v_1][v_2][v_3];
                                    }

                                    // k = 2
                                    if (v_2 > 1 && Q[v_1][v_2][v_3] <= Q[v_1][v_2 - 1][v_3]) {
                                        Q[v_1][v_2 - 1][v_3] = Q[v_1][v_2][v_3];
                                    }

                                    // k = 3
                                    if (v_3 > 1 && Q[v_1][v_2][v_3] <= Q[v_1][v_2][v_3 - 1]) {
                                        Q[v_1][v_2][v_3 - 1] = Q[v_1][v_2][v_3];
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
                    } 
                
                */
                }
            }
        }

        // Find non-dominated solutions for 4 groups
        std::set<int> nonDominatedIndices;
        for (size_t i = 0; i < minCosts.size(); ++i) {
            bool isDominated = false;
            for (size_t j = 0; j < minCosts.size(); ++j) {
                if (i != j) {
                    if (std::get<0>(minCosts[i]) <= std::get<0>(minCosts[j]) &&
                        std::get<1>(minCosts[i]) <= std::get<1>(minCosts[j]) &&
                        std::get<2>(minCosts[i]) <= std::get<2>(minCosts[j]) &&
                        std::get<3>(minCosts[i]) <= std::get<3>(minCosts[j]) &&
                        (std::get<0>(minCosts[i]) < std::get<0>(minCosts[j]) ||
                        std::get<1>(minCosts[i]) < std::get<1>(minCosts[j]) ||
                        std::get<2>(minCosts[i]) < std::get<2>(minCosts[j]) ||
                        std::get<3>(minCosts[i]) < std::get<3>(minCosts[j]))) {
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
                    << std::get<3>(minCosts[index]) << "), Total Cost: " 
                    << std::get<4>(minCosts[index]) << std::endl;
        }
        */
        
        


        // Compute l_1, l_2, l_3, and l_4 based on non-dominated points
        std::vector<int> l_1_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_2_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_3_values(nonDominatedIndices.size(), 0);
        std::vector<int> l_4_values(nonDominatedIndices.size(), 0);

        int i = 0;
        for (int index : nonDominatedIndices) {
            l_1_values[i] = group1Size - std::get<0>(minCosts[index]);
            l_2_values[i] = group2Size - std::get<1>(minCosts[index]);
            l_3_values[i] = group3Size - std::get<2>(minCosts[index]);
            l_4_values[i] = group4Size - std::get<3>(minCosts[index]);

        
            /*
            // Print in the desired format
            std::cout << "l_1 " << (l_1_values[i] < 0 ? "= 0" : (l_1_values[i] == 0 ? "> 0" : "> " + std::to_string(l_1_values[i]))) << ", "
                    << "l_2 " << (l_2_values[i] < 0 ? "= 0" : (l_2_values[i] == 0 ? "> 0" : "> " + std::to_string(l_2_values[i]))) << ", "
                    << "l_3 " << (l_3_values[i] < 0 ? "= 0" : (l_3_values[i] == 0 ? "> 0" : "> " + std::to_string(l_3_values[i]))) << ", "
                    << "l_4 " << (l_4_values[i] < 0 ? "= 0" : (l_4_values[i] == 0 ? "> 0" : "> " + std::to_string(l_4_values[i]))) << "\n";
            */

            ++i; // Increment the index
        
        }


        std::vector<std::vector<std::vector<std::vector<int>>>> survivalMatrices(
            group4Size + 1,
            std::vector<std::vector<std::vector<int>>>(
                group3Size + 1,
                std::vector<std::vector<int>>(
                    group1Size + 1,
                    std::vector<int>(group2Size + 1, 0))));

                //std::cout << "Number of matrices (l_1_values.size()): " << l_1_values.size() << std::endl;
            
                // Populate the survival matrices based on l_1, l_2, l_3, and l_4 values
                for (int r = 0; r < (int)l_1_values.size(); ++r) {
                    //std::cout << "Processing r = " << r << std::endl;

                    for (int l = 0; l <= group4Size; ++l) {
                        for (int k = 0; k <= group3Size; ++k) {
                            for (int i = 0; i <= group1Size; ++i) {
                                for (int j = 0; j <= group2Size; ++j) {
        

                            /*
                                std::cout << "r=" << r
                                        << " | (l,k,i,j)=(" << l << "," << k << "," << i << "," << j << ")"
                                        << " | l=(" << l_1_values[r] << "," << l_2_values[r] << "," << l_3_values[r] << "," << l_4_values[r] << ")"
                                        << " | [i>l1:" << (i > l_1_values[r])
                                        << ", j>l2:" << (j > l_2_values[r])
                                        << ", k>l3:" << (k > l_3_values[r])
                                        << ", l>l4:" << (l > l_4_values[r]) << "]"
                                        << std::endl;
                            */


                                    if (i > l_1_values[r] && 
                                        j > l_2_values[r] && 
                                        k > l_3_values[r] &&
                                        l > l_4_values[r]) {

        
                                    /*
                                    std::cout << "Set ["
                                            << l << "]["
                                            << k << "]["
                                            << i << "]["
                                            << j << "] = 1\n";
                                    */
        
                                        survivalMatrices[l][k][i][j] = 1;
                                    }
                                }
                            }
                        }
                    }
                }



                for (size_t l = 0; l <= group4Size; ++l) {
                    for (size_t k = 0; k <= group3Size; ++k) {
                        for (size_t i = 0; i <= group1Size; ++i) {
                            for (size_t j = 0; j <= group2Size; ++j) {
                                accumulatedMatrices[l][k][i][j] += survivalMatrices[l][k][i][j];
                            }

                        }
                    }
                }




            } 
            // End time
            auto end = std::chrono::high_resolution_clock::now();

            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            double seconds = duration.count() / 1'000'000.0;

/*            
            cout<< " Group 1 Size: " << group1Size << endl;
            cout<< " Group 2 Size: " << group2Size << endl;
            cout<< " Group 3 Size: " << group3Size << endl;
            cout<< " Group 4 Size: " << group4Size << endl;
*/

/*
            for (size_t l = 0; l <= group4Size; ++l) {
                for (size_t k = 0; k <= group3Size; ++k) {
                    std::cout << "Averaged matrix for l = " << l << ", k = " << k << ":\n";
                    for (size_t i = 0; i <= group1Size; ++i) {
                        for (size_t j = 0; j <= group2Size; ++j) {
                        
                            std::cout << std::fixed << std::setprecision(2)
                                    << static_cast<double>(accumulatedMatrices[l][k][i][j]) / double(N) << " ";
                    
                        }
                        std::cout << std::endl;  // next row
                    }
                    std::cout << std::endl; // extra spacing between matrices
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
                << " l=" << (group4Size + 1) << "\n\n";

            for (size_t l = 0; l <= group4Size; ++l)
            {
                for (size_t k = 0; k <= group3Size; ++k)
                {
                    out << "Averaged matrix for l = " << l << ", k = " << k << ":\n";

                    for (size_t i = 0; i <= group1Size; ++i)
                    {
                        for (size_t j = 0; j <= group2Size; ++j)
                        {
                            out << std::fixed << std::setprecision(4)
                                << static_cast<double>(accumulatedMatrices[l][k][i][j]) / double(N) << " ";
                        }
                        out << "\n";
                    }
                    out << "\n";
                }
            }

            out.close();
            std::cout << "Signature written to " << outFileName << "\n";




            std::cout << "Duration in seconds: " << seconds << " seconds" << std::endl;

            cout << "Total estimation time rate: " << std::setprecision(6) << seconds/(N) << "seconds" << endl;


    return 0;

}



