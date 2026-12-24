#include <iostream>
#include <list>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>



using namespace std;



struct Edge {
    int from_node, to_node, group1, group2, group3;
    bool active;

    Edge(int from, int to, int g1, int g2, int g3) 
    : from_node(from), to_node(to), group1(g1), group2(g2), group3(g3), active(true) {}
};

class Graph {
public:
    int V;
    vector<Edge*> edges, edgesByGroup1, edgesByGroup2, edgesByGroup3;
    vector<list<Edge*>> adj;
    random_device rd;
    mt19937 generator;
    vector<vector<vector<int>>> survSig;

    int currentGroup;

    Graph(int V);
    void addEdge(int from, int to);
    bool BFS();
    void deactivateEdge(int from_node, int to_node);
    void deactivateEdges(vector<int> edgeGroups1, vector<int> edgeGroups2, vector<int> edgeGroups3);
    void deleteEdges();
    void printAdjList();
    void signature_estimation(vector<Edge*>& edgesByGroup1, vector<Edge*>& edgesByGroup2, vector<Edge*>& edgesByGroup3,int N,
                                const std::string& dataFileName, const std::string& codeFileName);
    void activateEdges(int group1Threshold, int group2Threshold, int group3Threshold);
    ~Graph();
};


Graph::Graph(int V) : V(V), generator(42) {
    adj.resize(V);
    // Initialize survSig with dimensions based on the maximum possible edge group sizes for 3 groups
    survSig.resize(V + 1, std::vector<std::vector<int>>(
        V + 1, std::vector<int>(
            V + 1, 0)));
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

        int u, v;
        stringstream ss(line);

        // ✅ SAFE CHECK ADDED (this is the fix)
        if (!(ss >> u >> v)) continue;

        //cout << u << " " << v << " group: " << g.currentGroup <<endl;

        g.addEdge(u, v);
    }

}



void Graph::addEdge(int from, int to) {

    int group = this->currentGroup;   // ✅ safer and explicit

    Edge* edge = new Edge(from, to, group, group, group);
    edge->active = false;

    edges.push_back(edge);

    if (group == 1) edgesByGroup1.push_back(edge);
    else if (group == 2) edgesByGroup2.push_back(edge);
    else edgesByGroup3.push_back(edge);

    adj[from].push_back(edge);
    adj[to].push_back(edge);
}



bool Graph::BFS() {
    list<int> queue;
    vector<bool> visited(V, false);
    queue.push_back(0);
    visited[0] = true;

    while (!queue.empty()) {
        int s = queue.front();
        queue.pop_front();

        for (auto i : adj[s]) {
            if (!i->active) continue;
            int node = (i->to_node == s) ? i->from_node : i->to_node;
            if (!visited[node]) {
                visited[node] = true;
                queue.push_back(node);
            }
        }
    }
    return all_of(visited.begin(), visited.end(), [](bool v) { return v; });
}

void Graph::deactivateEdges(vector<int> edgeGroups1, vector<int> edgeGroups2, vector<int> edgeGroups3){
    for (int i : edgeGroups1)
        if (i < edgesByGroup1.size()) deactivateEdge(edgesByGroup1[i]->from_node, edgesByGroup1[i]->to_node);

    for (int i : edgeGroups2)
        if (i < edgesByGroup2.size()) deactivateEdge(edgesByGroup2[i]->from_node, edgesByGroup2[i]->to_node);

    for (int i : edgeGroups3)
        if (i < edgesByGroup3.size()) deactivateEdge(edgesByGroup3[i]->from_node, edgesByGroup3[i]->to_node);

}

void Graph::deactivateEdge(int from_node, int to_node) {
    for (Edge* edge : edges)
        if (edge->from_node == from_node && edge->to_node == to_node)
            edge->active = false;
}

void Graph::deleteEdges() {
    for (Edge* edge : edges) delete edge;
    edges.clear();
}

void Graph::signature_estimation(vector<Edge*>& edgesByGroup1, vector<Edge*>& edgesByGroup2, vector<Edge*>& edgesByGroup3, int N,
    const std::string& dataFileName, const std::string& codeFileName) {
    
    // Ensure that survSig is sized correctly based on the input edges for 3 groups

    cout << "Group1 size: " << edgesByGroup1.size() << endl;
    cout << "Group2 size: " << edgesByGroup2.size() << endl;
    cout << "Group3 size: " << edgesByGroup3.size() << endl;

    survSig.assign(
        edgesByGroup1.size() + 1,
        std::vector<std::vector<int>>(
            edgesByGroup2.size() + 1,
            std::vector<int>(edgesByGroup3.size() + 1, 0)));

    cout << "survSig dimensions:" << endl;
    cout << "Dimension 1: " << survSig.size() << endl;
    cout << "Dimension 2: " << survSig[0].size() << endl;
    cout << "Dimension 3: " << survSig[0][0].size() << endl;

    for (int n = 0; n < N; ++n) {

        shuffle(edgesByGroup1.begin(), edgesByGroup1.end(), generator);
        shuffle(edgesByGroup2.begin(), edgesByGroup2.end(), generator);
        shuffle(edgesByGroup3.begin(), edgesByGroup3.end(), generator);

        /*
        // Print the sequence of the edges in edgesByGroup1
        cout << "Sequence of edges in edgesByGroup1 after shuffle: ";
        for (Edge* edge : edgesByGroup1) {
            cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        cout << endl;

        // Print the sequence of the edges in edgesByGroup2
        cout << "Sequence of edges in edgesByGroup2 after shuffle: ";
        for (Edge* edge : edgesByGroup2) {
            cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        cout << endl;

        // Print the sequence of the edges in edgesByGroup3
        cout << "Sequence of edges in edgesByGroup3 after shuffle: ";
        for (Edge* edge : edgesByGroup3) {
            cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        cout << endl;
*/

        for (int i = 0; i <= edgesByGroup1.size(); i++) 
        {
            for (int j = 0; j <= edgesByGroup2.size(); j++) 
            {
                for (int k = 0; k <= edgesByGroup3.size(); k++) 
                {

                    // cout << "CHECKING for: v1 = " << i << " and v2 = " << j << " and v3 = " << k << endl;
                    // Deactivate all edges initially
                    for (Edge* edge : edges) edge->active = false;
                    // Activate edges based on current indices
                    for (int m = 0; m < i; m++) edgesByGroup1[m]->active = true;
                    for (int n = 0; n < j; n++) edgesByGroup2[n]->active = true;
                    for (int o = 0; o < k; o++) edgesByGroup3[o]->active = true;
                        
                    // Check connectivity
                    bool isConnected = BFS();

                    // Update the survival signature
                    survSig[i][j][k] += isConnected ? 1 : 0;
                    
                        /*\\
                        std::cout << "\n====================================\n";
                        std::cout << "Checking combination (i, j, k) = (" 
                                << i << ", " << j << ", " << k << ")\n";
                        */
                       /*
                        // Print activated edges
                        std::cout << "Activated edges from Group1: ";
                        for (int m = 0; m < i; m++) {
                            std::cout << "(" << edgesByGroup1[m]->from_node 
                                    << "-" << edgesByGroup1[m]->to_node << ") ";
                        }
                        std::cout << "\n";

                        std::cout << "Activated edges from Group2: ";
                        for (int n = 0; n < j; n++) {
                            std::cout << "(" << edgesByGroup2[n]->from_node 
                                    << "-" << edgesByGroup2[n]->to_node << ") ";
                        }
                        std::cout << "\n";

                        std::cout << "Activated edges from Group3: ";
                        for (int o = 0; o < k; o++) {
                            std::cout << "(" << edgesByGroup3[o]->from_node 
                                    << "-" << edgesByGroup3[o]->to_node << ") ";
                        }
                        std::cout << "\n";

                        // Print all active edges
                        std::cout << "All active edges: ";
                        for (Edge* edge : edges) {
                            if (edge->active) {
                                std::cout << "(" << edge->from_node 
                                        << "-" << edge->to_node << ") ";
                            }
                        }
                        std::cout << "\n";

                        // Connectivity
                        std::cout << "Graph connected? " << (isConnected ? "YES" : "NO") << "\n";

                        // Survival signature
                        std::cout << "survSig[" << i << "][" << j << "][" << k << "] = "
                                << survSig[i][j][k] << "\n";
                        */
                }
            }
        }
    }
    
/*
    // Normalize the survival signature matrix by dividing by N
    for (int i = 0; i <= edgesByGroup1.size(); i++) {
        for (int j = 0; j <= edgesByGroup2.size(); j++) {
            for (int k = 0; k <= edgesByGroup3.size(); k++) {

                    survSig[i][j][k] = survSig[i][j][k]/N;
                }
            }
        }
*/ 

    // Print survival signature matrix
/*
    for (int k = 0; k <= edgesByGroup3.size(); k++) {
        cout << "  When " << k << " edges from edge group 3 are active:" << endl;
        for (int i = 0; i <= edgesByGroup1.size(); i++) {
            for (int j = 0; j <= edgesByGroup2.size(); j++) {
                cout << std::setprecision(4) << survSig[i][j][k]/double(N) << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
*/
    
    std::string outFileName = "Signature_" + dataFileName + "_" + codeFileName + ".txt";
    std::ofstream out(outFileName);

    if (!out.is_open()) {
        std::cerr << "ERROR: could not open " << outFileName << " for writing.\n";
        return;
    }

    out << "Signature_" << dataFileName << "_" << codeFileName << "\n";
    out << "Dims: i=" << (edgesByGroup1.size() + 1)
        << " j=" << (edgesByGroup2.size() + 1)
        << " k=" << (edgesByGroup3.size() + 1) << "\n\n";

    for (size_t k = 0; k <= edgesByGroup3.size(); ++k)
    {
        cout << "Averaged matrix for k = " << k << ":\n";

        for (size_t i = 0; i <= edgesByGroup1.size(); ++i)
        {
            for (size_t j = 0; j <= edgesByGroup2.size(); ++j)
            {
                out << std::fixed << std::setprecision(4)
                    << static_cast<double>(survSig[i][j][k]) / double(N) << " ";
            }
            out << "\n";
        }
        out << "\n";
    }

    out.close();
    std::cout << "Signature written to " << outFileName << "\n";


}


void Graph::activateEdges(int group1Threshold, int group2Threshold, int group3Threshold) {
    for (Edge* edge : edges)
        edge->active = abs(edge->group1) >= group1Threshold && 
                       abs(edge->group2) >= group2Threshold && 
                       abs(edge->group3) >= group3Threshold; // Added missing parenthesis
}

void Graph::printAdjList() {
    for (int i = 0; i < V; ++i) {
        //cout << "Adjacency list of vertex " << i << " (Node " << i << "): ";
        for (Edge* edge : adj[i])
            cout << "(" << edge->from_node << "," << edge->to_node << " (" << edge->group1 << ", " << edge->group2 << ", " << edge->group3 << ")) ";
        cout << endl;
    }
}

Graph::~Graph() { deleteEdges(); }

int main() {
    auto start = chrono::high_resolution_clock::now();

    int N = 100;
    int V = 82;  // Number of nodes
    Graph g(V);

    string File_name = "AIRPLANE_AT_K3.txt";
    string dataFileName = File_name.substr(0, File_name.find_last_of('.'));  // "ATRN10"

    readGraphFromFile(g, File_name);   // keep using File_name (with .txt) here
    

    g.signature_estimation(
        g.edgesByGroup1,
        g.edgesByGroup2,
        g.edgesByGroup3,
        N, dataFileName, "BFS"
    );

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed_seconds = end - start;

    cout << "Total process time: " 
         << elapsed_seconds.count() << " seconds" << endl;

    cout << "Total estimation time rate: " << std::setprecision(6) << elapsed_seconds.count()/(N) << "seconds" << endl;



    return 0;
}
