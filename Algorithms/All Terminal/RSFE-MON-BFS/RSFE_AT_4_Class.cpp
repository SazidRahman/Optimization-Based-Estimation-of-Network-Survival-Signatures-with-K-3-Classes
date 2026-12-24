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
    int from_node, to_node, group1, group2, group3, group4;
    bool active;

    Edge(int from, int to, int g1, int g2, int g3, int g4) 
    : from_node(from), to_node(to), group1(g1), group2(g2), group3(g3), group4(g4), active(true) {}
};

class Graph {
public:
    int V;
    int m1;
    int m2;
    int m3;
    int m4;
    vector<Edge*> edges, edgesByGroup1, edgesByGroup2, edgesByGroup3, edgesByGroup4;
    vector<list<Edge*>> adj;
    random_device rd;
    mt19937 generator;
    vector<vector<vector<vector<int>>>> survSig;

    int currentGroup;

    Graph(int V, int m1, int m2, int m3, int m4);
    void addEdge(int from, int to);
    bool BFS();
    void deactivateEdge(int from_node, int to_node);
    void deactivateEdges(vector<int> edgeGroups1, vector<int> edgeGroups2, vector<int> edgeGroups3, vector<int> edgeGroups4);
    void deleteEdges();
    void printAdjList();
    void signature_estimation(vector<Edge*>& edgesByGroup1, vector<Edge*>& edgesByGroup2, 
                           vector<Edge*>& edgesByGroup3, vector<Edge*>& edgesByGroup4, 
                           int N, const std::string& dataFileName, const std::string& codeFileName);
    void activateEdges(int group1Threshold, int group2Threshold, int group3Threshold, int group4Threshold);
    ~Graph();
};

Graph::Graph(int V, int m1, int m2, int m3, int m4)
    : V(V),
      m1(m1),
      m2(m2),
      m3(m3),
      m4(m4),
      generator(42)
{
    adj.resize(V);

    // Initialize survSig using component class sizes
    survSig.resize(m1 + 1,
        vector<vector<vector<int>>>(
            m2 + 1,
            vector<vector<int>>(
                m3 + 1,
                vector<int>(m4 + 1, 0))));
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

        int u, v;
        stringstream ss(line);

        // ✅ SAFE CHECK ADDED (this is the fix)
        if (!(ss >> u >> v)) continue;

        cout << u << " " << v << endl;

        g.addEdge(u, v);
    }
}






void Graph::addEdge(int from, int to) {

    int group = this->currentGroup;   // ✅ safer and explicit

    Edge* edge = new Edge(from, to, group, group, group, group);
    edge->active = false;

    edges.push_back(edge);

    if (group == 1) edgesByGroup1.push_back(edge);
    else if (group == 2) edgesByGroup2.push_back(edge);
    else if (group == 3) edgesByGroup3.push_back(edge);
    else edgesByGroup4.push_back(edge);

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

void Graph::deactivateEdges(vector<int> edgeGroups1, vector<int> edgeGroups2, vector<int> edgeGroups3, vector<int> edgeGroups4) {
    for (int i : edgeGroups1)
        if (i < edgesByGroup1.size()) deactivateEdge(edgesByGroup1[i]->from_node, edgesByGroup1[i]->to_node);

    for (int i : edgeGroups2)
        if (i < edgesByGroup2.size()) deactivateEdge(edgesByGroup2[i]->from_node, edgesByGroup2[i]->to_node);

    for (int i : edgeGroups3)
        if (i < edgesByGroup3.size()) deactivateEdge(edgesByGroup3[i]->from_node, edgesByGroup3[i]->to_node);

    for (int i : edgeGroups4)
        if (i < edgesByGroup4.size()) deactivateEdge(edgesByGroup4[i]->from_node, edgesByGroup4[i]->to_node);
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

void Graph::signature_estimation(vector<Edge*>& edgesByGroup1, vector<Edge*>& edgesByGroup2, 
                                  vector<Edge*>& edgesByGroup3, vector<Edge*>& edgesByGroup4, 
                                  int N, const std::string& dataFileName, const std::string& codeFileName) {
    // Make sure that survSig is sized correctly based on the input edges
    survSig.assign(edgesByGroup1.size() + 1,
        vector<vector<vector<int>>>(edgesByGroup2.size() + 1,
            vector<vector<int>>(edgesByGroup3.size() + 1,
                vector<int>(edgesByGroup4.size() + 1, 0))));

    for (int n = 0; n < N; ++n) {
        shuffle(edgesByGroup1.begin(), edgesByGroup1.end(), generator);
        shuffle(edgesByGroup2.begin(), edgesByGroup2.end(), generator);
        shuffle(edgesByGroup3.begin(), edgesByGroup3.end(), generator);
        shuffle(edgesByGroup4.begin(), edgesByGroup4.end(), generator);
              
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
        // Print the sequence of the edges in edgesByGroup4
        cout << "Sequence of edges in edgesByGroup4 after shuffle: ";
        for (Edge* edge : edgesByGroup4) {
            cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        cout << endl;
        */

        for (int i = 0; i <= edgesByGroup1.size(); i++) {
            for (int j = 0; j <= edgesByGroup2.size(); j++) {
                std::cout << "Verfication Ongoing for n = " << n << " and v_1 = " << i << " and v_2 = " << j << endl;
                for (int k = 0; k <= edgesByGroup3.size(); k++) {
                    for (int l = 0; l <= edgesByGroup4.size(); l++) {
                        // Deactivate all edges initially
                        for (Edge* edge : edges) edge->active = false;
                        // Activate edges based on current indices
                        for (int m = 0; m < i; m++) edgesByGroup1[m]->active = true;
                        for (int n = 0; n < j; n++) edgesByGroup2[n]->active = true;
                        for (int o = 0; o < k; o++) edgesByGroup3[o]->active = true;
                        for (int p = 0; p < l; p++) edgesByGroup4[p]->active = true;
                        
                        // Check connectivity
                        bool isConnected = BFS();

                        // Update the survival signature
                        survSig[i][j][k][l] += isConnected ? 1 : 0;
                    }
                }
            }
        }
    }
/*
    // Normalize the survival signature matrix by dividing by N
    for (int i = 0; i <= edgesByGroup1.size(); i++) {
        for (int j = 0; j <= edgesByGroup2.size(); j++) {
            for (int k = 0; k <= edgesByGroup3.size(); k++) {
                for (int l = 0; l <= edgesByGroup4.size(); l++) {
                    survSig[i][j][k][l] = (survSig[i][j][k][l] > 0) ? 1 : 0;
                }
            }
        }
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
        << " k=" << (edgesByGroup3.size() + 1)
        << " l=" << (edgesByGroup4.size() + 1) << "\n\n";

    for (size_t l = 0; l <= edgesByGroup4.size(); ++l)
    {
        for (size_t k = 0; k <= edgesByGroup3.size(); ++k)
        {
            out << "Averaged matrix for l = " << l << ", k = " << k << ":\n";

            for (size_t i = 0; i <= edgesByGroup1.size(); ++i)
            {
                for (size_t j = 0; j <= edgesByGroup2.size(); ++j)
                {
                    out << std::fixed << std::setprecision(4)
                        << static_cast<double>(survSig[i][j][k][l]) / double(N) << " ";
                }
                out << "\n";
            }
            out << "\n";
        }
    }

    out.close();
    std::cout << "Signature written to " << outFileName << "\n";




/*
    // Print survival signature matrix
    for (size_t l = 0; l <= edgesByGroup4.size(); ++l) 
    {
        for (size_t k = 0; k <= edgesByGroup3.size(); ++k) 
        {
            std::cout << "Averaged matrix for l = " << l << ", k = " << k << ":\n";

            for (size_t i = 0; i <= edgesByGroup1.size(); ++i) 
            {
                for (size_t j = 0; j <= edgesByGroup2.size(); ++j) 
                {
                        
                    
                    std::cout << std::fixed << std::setprecision(2)
                        << static_cast<double>(survSig[i][j][k][l]) / double(N) << " ";
                    
                }
                std::cout << std::endl;  // next row
            }
            std::cout << std::endl; // extra spacing between matrices
        }
    }

*/


}





void Graph::activateEdges(int group1Threshold, int group2Threshold, int group3Threshold, int group4Threshold) {
    for (Edge* edge : edges)
        edge->active = abs(edge->group1) >= group1Threshold && 
                       abs(edge->group2) >= group2Threshold && 
                       abs(edge->group3) >= group3Threshold && 
                       abs(edge->group4) >= group4Threshold; // Added missing parenthesis
}

void Graph::printAdjList() {
    for (int i = 0; i < V; ++i) {
        cout << "Adjacency list of vertex " << i << " (Node " << i << "): ";
        for (Edge* edge : adj[i])
            cout << "(" << edge->from_node << "," << edge->to_node << " (" << edge->group1 << ", " << edge->group2 << ", " << edge->group3 << ", " << edge->group4 << ")) ";
        cout << endl;
    }
}

Graph::~Graph() { deleteEdges(); }




int main() {

    auto start = chrono::high_resolution_clock::now();
    int N = 100;
    int V = 82;
    int m1 = 11;
    int m2 = 42;
    int m3 = 45;
    int m4 = 73;

    //cout << " Checking before graph building " << endl;
    
    Graph g(V, m1, m2, m3, m4);

    string File_name = "AIRPLANE_AT_K4.txt";
    string dataFileName = File_name.substr(0, File_name.find_last_of('.'));  // "ATRN10"

    readGraphFromFile(g, File_name);   // keep using File_name (with .txt) here

    g.signature_estimation(g.edgesByGroup1, g.edgesByGroup2, g.edgesByGroup3,
                            g.edgesByGroup4, N, dataFileName, "BFS");   // pass the stripped version here

    
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> elapsed_seconds = end - start;

    cout << "Total process time: " << elapsed_seconds.count() << " seconds" << endl;

    cout << "Total estimation time rate: " << std::setprecision(6) << elapsed_seconds.count()/(N) << "seconds" << endl;

    return 0;
}
