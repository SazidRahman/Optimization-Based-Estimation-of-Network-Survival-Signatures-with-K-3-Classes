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
    int from_node, to_node, group1, group2, group3, group4, group5;
    bool active;

    Edge(int from, int to, int g1, int g2, int g3, int g4, int g5) 
    : from_node(from), to_node(to), group1(g1), group2(g2), group3(g3), group4(g4), group5(g5), active(true) {}
};

class Graph {
public:
    int V;
    int m1;
    int m2;
    int m3;
    int m4;
    int m5;
    vector<Edge*> edges, edgesByGroup1, edgesByGroup2, edgesByGroup3, edgesByGroup4, edgesByGroup5;
    vector<list<Edge*>> adj;
    random_device rd;
    mt19937 generator;
    vector<vector<vector<vector<vector<int>>>>> survSig;

    int currentGroup;

    Graph(int V, int m1, int m2, int m3, int m4, int m5);
    void addEdge(int from, int to);
    bool BFS();
    void deactivateEdge(int from_node, int to_node);
    void deactivateEdges(vector<int> edgeGroups1, vector<int> edgeGroups2, vector<int> edgeGroups3, vector<int> edgeGroups4, vector<int> edgeGroups5);
    void deleteEdges();
    void printAdjList();
    void signature_estimation(vector<Edge*>& edgesByGroup1, vector<Edge*>& edgesByGroup2, vector<Edge*>& edgesByGroup3, vector<Edge*>& edgesByGroup4, vector<Edge*>& edgesByGroup5, int N,
                                const std::string& dataFileName, const std::string& codeFileName);
    void activateEdges(int group1Threshold, int group2Threshold, int group3Threshold, int group4Threshold, int group5Threshold);
    ~Graph();
};


Graph::Graph(int V, int m1, int m2, int m3, int m4, int m5)
    : V(V),
      m1(m1),
      m2(m2),
      m3(m3),
      m4(m4),
      m5(m5),
      generator(42)
{
    adj.resize(V);

    // Initialize survSig using component class sizes
    survSig.resize(m1 + 1,
        vector<vector<vector<vector<int>>>>(
            m2 + 1,
            vector<vector<vector<int>>>(
                m3 + 1,
                vector<vector<int>>(
                    m4 + 1,
                    vector<int>(m5 + 1, 0)))));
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

    Edge* edge = new Edge(from, to, group, group, group, group, group);
    edge->active = false;

    edges.push_back(edge);

    if (group == 1) edgesByGroup1.push_back(edge);
    else if (group == 2) edgesByGroup2.push_back(edge);
    else if (group == 3) edgesByGroup3.push_back(edge);
    else if (group == 4) edgesByGroup4.push_back(edge);
    else edgesByGroup5.push_back(edge);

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

void Graph::deactivateEdges(vector<int> edgeGroups1, vector<int> edgeGroups2, vector<int> edgeGroups3, vector<int> edgeGroups4, vector<int> edgeGroups5) {
    for (int i : edgeGroups1)
        if (i < edgesByGroup1.size()) deactivateEdge(edgesByGroup1[i]->from_node, edgesByGroup1[i]->to_node);
    for (int i : edgeGroups2)
        if (i < edgesByGroup2.size()) deactivateEdge(edgesByGroup2[i]->from_node, edgesByGroup2[i]->to_node);
    for (int i : edgeGroups3)
        if (i < edgesByGroup3.size()) deactivateEdge(edgesByGroup3[i]->from_node, edgesByGroup3[i]->to_node);
    for (int i : edgeGroups4)
        if (i < edgesByGroup4.size()) deactivateEdge(edgesByGroup4[i]->from_node, edgesByGroup4[i]->to_node);
    for (int i : edgeGroups5)
        if (i < edgesByGroup5.size()) deactivateEdge(edgesByGroup5[i]->from_node, edgesByGroup5[i]->to_node);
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

void Graph::signature_estimation(vector<Edge*>& edgesByGroup1, vector<Edge*>& edgesByGroup2, vector<Edge*>& edgesByGroup3, vector<Edge*>& edgesByGroup4, vector<Edge*>& edgesByGroup5, int N,
                                const std::string& dataFileName, const std::string& codeFileName) {
    
    survSig.assign(edgesByGroup1.size() + 1,
        vector<vector<vector<vector<int>>>>(edgesByGroup2.size() + 1,
            vector<vector<vector<int>>>(edgesByGroup3.size() + 1,
                vector<vector<int>>(edgesByGroup4.size() + 1,
                    vector<int>(edgesByGroup5.size() + 1, 0)))));

    for (int n = 0; n < N; ++n) {


        shuffle(edgesByGroup1.begin(), edgesByGroup1.end(), generator);
        shuffle(edgesByGroup2.begin(), edgesByGroup2.end(), generator);
        shuffle(edgesByGroup3.begin(), edgesByGroup3.end(), generator);
        shuffle(edgesByGroup4.begin(), edgesByGroup4.end(), generator);
        shuffle(edgesByGroup5.begin(), edgesByGroup5.end(), generator);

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
        // Print the sequence of the edges in edgesByGroup5
        cout << "Sequence of edges in edgesByGroup5 after shuffle: ";
        for (Edge* edge : edgesByGroup5) {
            cout << "(" << edge->from_node << ", " << edge->to_node << ") ";
        }
        cout << endl;
        */



        for (int i = 0; i <= edgesByGroup1.size(); i++) {
            for (int j = 0; j <= edgesByGroup2.size(); j++) {
                for (int k = 0; k <= edgesByGroup3.size(); k++) {
                    std::cout << "Verfication Ongoing for n = " << n << " and v_1 = " << i << " and v_2 = " << j << " and v_3 = " << k << endl;
                    for (int l = 0; l <= edgesByGroup4.size(); l++) {
                        for (int m = 0; m <= edgesByGroup5.size(); m++) {
                            //std::cout << "Verfication Ongoing for n = " << n << " and v_1 = " << i << " and v_2 = " << j << " and v_3 = " << k << " and v_4 = " << l << " and v_5 = " << m << endl;
                            for (Edge* edge : edges) edge->active = false;
                            for (int a = 0; a < i; a++) edgesByGroup1[a]->active = true;
                            for (int b = 0; b < j; b++) edgesByGroup2[b]->active = true;
                            for (int c = 0; c < k; c++) edgesByGroup3[c]->active = true;
                            for (int d = 0; d < l; d++) edgesByGroup4[d]->active = true;
                            for (int e = 0; e < m; e++) edgesByGroup5[e]->active = true;

                            bool isConnected = BFS();
                            survSig[i][j][k][l][m] += isConnected ? 1 : 0;
                        }
                    }
                }
            }
        }
    }

    /*
    // Print survival signature matrix
    for (int m = 0; m <= edgesByGroup5.size(); m++) {
        cout << "When " << m << " edges from edge group 5 are active:" << endl;
        for (int l = 0; l <= edgesByGroup4.size(); l++) {
            cout << "  When " << l << " edges from edge group 4 are active:" << endl;
            for (int k = 0; k <= edgesByGroup3.size(); k++) {
                cout << "    When " << k << " edges from edge group 3 are active:" << endl;
                for (int i = 0; i <= edgesByGroup1.size(); i++) {
                    for (int j = 0; j <= edgesByGroup2.size(); j++) {
                        cout << survSig[i][j][k][l][m]/ double (N) << " ";
                    }
                    cout << endl;
                }
                cout << endl;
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
        << " k=" << (edgesByGroup3.size() + 1)
        << " l=" << (edgesByGroup4.size() + 1)
        << " m=" << (edgesByGroup5.size() + 1) << "\n\n";

    for (size_t m = 0; m <= edgesByGroup5.size(); ++m)
    {
        for (size_t l = 0; l <= edgesByGroup4.size(); ++l)
        {
            for (size_t k = 0; k <= edgesByGroup3.size(); ++k)
            {
                out << "Averaged matrix for m = " << m << ", l = " << l << ", k = " << k << ":\n";

                for (size_t i = 0; i <= edgesByGroup1.size(); ++i)
                {
                    for (size_t j = 0; j <= edgesByGroup2.size(); ++j)
                    {
                        out << std::fixed << std::setprecision(4)
                            << static_cast<double>(survSig[i][j][k][l][m]) / double(N) << " ";
                    }
                    out << "\n";
                }
                out << "\n";
            }
        }
    }

    out.close();
    std::cout << "Signature written to " << outFileName << "\n";



}

void Graph::activateEdges(int group1Threshold, int group2Threshold, int group3Threshold, int group4Threshold, int group5Threshold) {
    for (Edge* edge : edges)
        edge->active = abs(edge->group1) >= group1Threshold && 
                       abs(edge->group2) >= group2Threshold && 
                       abs(edge->group3) >= group3Threshold && 
                       abs(edge->group4) >= group4Threshold &&
                       abs(edge->group5) >= group5Threshold;
}

Graph::~Graph() { deleteEdges(); }

int main() {
    
    auto start = chrono::high_resolution_clock::now();

    int N = 10;

    int V = 82;
    int m1 = 3;
    int m2 = 4;
    int m3 = 30;
    int m4 = 49;
    int m5 = 85;

    Graph g(V, m1, m2, m3, m4, m5);

    string File_name = "AIRPLANE_AT_K5.txt";
    string dataFileName = File_name.substr(0, File_name.find_last_of('.'));  // "ATRN10"

    readGraphFromFile(g, File_name);   // keep using File_name (with .txt) here

    g.signature_estimation(g.edgesByGroup1, g.edgesByGroup2, g.edgesByGroup3, g.edgesByGroup4, g.edgesByGroup5, N, dataFileName, "BFS");
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    
    cout << "Execution Time: " << duration.count() << " seconds" << endl;

    cout << "Total estimation time rate: " << std::setprecision(6) << duration.count()/(N) << "seconds" << endl;
    
    return 0;
}
