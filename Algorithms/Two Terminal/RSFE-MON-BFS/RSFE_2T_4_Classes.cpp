#include <random>
#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <list>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <typeinfo>
#include <string>

using namespace std;

// Global constants

const int M = 10;              // Number of MC replications

// ---- PARAMETERS -------------------------------------------------------------
const int V = 202;                     // Total number of nodes
const int v = V-2;                      // Nodes that can fail (source and sink don't fail)
const int m1 = 20;                     // Number of nodes in the first group/class of nodes
const int m2 = 20;
const int m3 = 20;                       // Number of nodes in the second group/class of nodes
const int m4 = v-(m1+m2+m3);            // Number of nodes in the third group/class of nodes
// -----------------------------------------------------------------------------


string file_name = "2TR_200medium_C7.txt";


// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


clock_t s1, s2, s3, s4, s5;

double survSig[m1+1][m2+1][m3+1][m4+1]   = {};


// --------  CLASSES AND FUNCTIONS --------------------------------------------------------

class Graph
{
public:
	int V;

	list<int> *adj;
	list<int> *pred;

	Graph(int V);

	void addEdge(int v, int w);

	bool BFS(int s, vector<int> inactive);

	list<int> succ_list (int x);

    list<int> pred_list (int x);

	//void genGrid(vector<int> grid[], vector <int> &group_1, vector <int> & group_2, vector <int> & group_3, int m1, int m2, int m3, int v);

	void deleteAdj();

    ~Graph();
};

vector<int> sample_WO (vector<int> m, int sizeComb, int j);

void signature_estimation(vector<int> group_1, vector<int> group_2, vector<int> group_3, vector<int> group_4, Graph g, int m1, int m2, int m3, int m4, int v, int V);

void print_signature(Graph g, int m1, int m2, int m3, int m4);

//void graphGen_RGG(Graph & g, int V, int m1, int m2, int m3);

void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, vector<int>& group3, vector<int>& group4);


// ***********************************************************************************


// ------------------ MAIN ----------------------------------------------------------
int main()
{

    s1 = clock();

    cout << "Time at the start : " << double(s1) / double(CLOCKS_PER_SEC) << setprecision(5) << endl;

    string net = "Test Network";
    Graph g(V);

// Either construct a graph by adding edges (in case of a small network) or
// run a function to add edges.




    vector<int> group_1;
    vector<int> group_2;
    vector<int> group_3;
    vector<int> group_4;


// function power2000 generates the Power 2000 bus electric grid network. Make sure V=4000 since in this function
// all edges are hard-coded.

    read_network_file(g, file_name, group_1, group_2, group_3, group_4);

// Assigns the first m1 even nodes to the first class and the remaining m2 nodes to the second class


    s2 = clock();

    //cout << "Time at the initialization : " << double(s2) / double(CLOCKS_PER_SEC) << setprecision(5) << endl;

    signature_estimation(group_1, group_2, group_3, group_4, g, m1, m2, m3, m4, v, V);

    s3 = clock();

//    print_signature(g, m1, m2, m3, m4);

    s4 = clock();

    // Reliability estimation present numerical issues for large networks due to the very large and very small
    // binomial coefficients, result in "NaN" values.

    //  reliability_function (m1, m2);

    s5 = clock();

    cout << endl;
    cout << endl <<"Naive Algorithm - Run-time Performance:" <<endl;
    cout << "Network system: " << net << ", m1 = " << m1 << ", m2 = " << m2 <<", m3 = " << m3 <<", M = " << M <<endl<<endl;

    cout << "Initialization: " << double(s2 - s1) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;
    cout << "Survival Signature estimation: " << double(s3 - s2) / double(CLOCKS_PER_SEC) << setprecision(5) << endl <<endl;
    cout << "Survival Signature rate: " << (double(s3 - s2) / double(CLOCKS_PER_SEC))/(double(M)) << setprecision(5) << endl <<endl;
    cout << "Printing Signature: " << (double(s4 - s3) / double(CLOCKS_PER_SEC)) << setprecision(5) << endl <<endl;
//    cout << "Reliability estimation: " << double(s4 - s3) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;
//    cout << "Total Time: " << double(s4 - s1) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;


    g.deleteAdj();
	return 0;
}
// *************************************************************************



/*  ~~~~~~~ Class Graph  ~~~~~~~~~~~ */

Graph::Graph(int V)
{
	this->V = V;
	adj = new list<int>[V];
	pred = new list<int>[V];
}


void Graph::addEdge(int u, int w)
{
    adj[u].push_back(w);
    pred[w].push_back(u);
}


bool Graph::BFS(int s, vector<int> inactive)
{

	int nodes = 0;
    bool key = false;

	bool *visited = new bool[V];
	for(int i = 0; i < V; i++)
		visited[i] = false;

	list<int> queue;

	visited[s] = true;
	queue.push_back(s);

	list<int>::iterator i;

	while(!queue.empty())
	{

        s = queue.front();

        if(find(inactive.begin(), inactive.end(), s) != inactive.end()){

                queue.pop_front();
                continue;
		}

        if (s == V-1)
		{
            key = true;

		}
        queue.pop_front();

		for (i = adj[s].begin(); i != adj[s].end(); ++i)
		{
			if (!visited[*i])
			{
                visited[*i] = true;
				queue.push_back(*i);
			}
		}
	}

	delete[] visited;
	return key;
}

list<int> Graph::succ_list (int x)
{
    return adj[x];
}

list<int> Graph::pred_list (int x)
{
    return pred[x];
}


void Graph:: deleteAdj ()
{
    delete [] adj;
    delete [] pred;
}


Graph::~Graph()
{

}



// ~~~~~~~~~~~~~~~ Sampling Without Replacement ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
vector<int> sample_WO (vector<int> m, int sizeComb, int j)
{
    random_device myRandomDevice;
    unsigned seed = j; //myRandomDevice(); // 2*j; (when generating the same random numbers)
	// unsigned seed = chrono::system_clock::now().time_since_epoch().count(); \\(Windows)
    default_random_engine myRandomEngine(j);

    shuffle(m.begin(), m.end(), myRandomEngine);
    vector<int> result(m.begin(), m.begin() + sizeComb);

    return result;

}





// ~~~~~~~~~~~~~~ survival signature ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

void signature_estimation(vector<int> group_1, vector<int> group_2, vector<int> group_3, vector<int> group_4, Graph g, int m1, int m2, int m3, int m4, int v, int V)
{
    vector<int> perm1;
    vector<int> perm2;
    vector<int> perm3;
    vector<int> perm4;

    vector<int> failed_nodes;
    vector<int> failed_nodes_2;
    vector<int> failed_nodes_3;
    vector<int> sampling1;
    vector<int> sampling2;
    vector<int> sampling3;
    vector<int> sampling4;


    for (int j=1; j <= M; j++)
    {
        perm1.clear();
        perm2.clear();
        perm3.clear();
        perm4.clear();

        perm1 = sample_WO(group_1, group_1.size(), j);
        perm2 = sample_WO(group_2, group_2.size(), j);
        perm3 = sample_WO(group_3, group_3.size(), j);
        perm4 = sample_WO(group_4, group_4.size(), j);

/*
        std::cout << "perm1: ";
        for (size_t i = 0; i < perm1.size(); ++i) std::cout << perm1[i] << " ";
        std::cout << std::endl;
        
        std::cout << "perm2: ";
        for (size_t i = 0; i < perm2.size(); ++i) std::cout << perm2[i] << " ";
        std::cout << std::endl;
		
        std::cout << "perm3: ";
        for (size_t i = 0; i < perm3.size(); ++i) std::cout << perm3[i] << " ";
        std::cout << std::endl;

        std::cout << "perm4: ";
        for (size_t i = 0; i < perm4.size(); ++i) std::cout << perm4[i] << " ";
        std::cout << std::endl;
*/

        failed_nodes=perm1;
        failed_nodes_2=perm2;
        failed_nodes_3=perm3;
        failed_nodes.insert(failed_nodes.end(), perm2.begin(), perm2.end());
        failed_nodes.insert(failed_nodes.end(), perm3.begin(), perm3.end());
        failed_nodes.insert(failed_nodes.end(), perm4.begin(), perm4.end());

        for(int l1=0; l1<=m1; l1++)
        {
            
            for(int l2=0; l2<=m2; l2++)
            {
                for(int l3=0; l3<=m3; l3++)
                {
                    for(int l4=0; l4<=m4; l4++)
                    {
                        /*
                        
                        std::cout << "----------------------------------" << std::endl;
                        std::cout << "Start iteration l1=" << l1
                                << " l2=" << l2
                                << " l3=" << l3
                                << " l4=" << l4 << std::endl;
                                
                                
                        std::cout << "FN: ";
                        for (size_t i = 0; i < failed_nodes.size(); ++i) std::cout << failed_nodes[i] << " ";
                        std::cout << std::endl;

                        std::cout << "FN2: ";
                        for (size_t i = 0; i < failed_nodes_2.size(); ++i) std::cout << failed_nodes_2[i] << " ";
                        std::cout << std::endl;

                        std::cout << "FN3: ";
                        for (size_t i = 0; i < failed_nodes_3.size(); ++i) std::cout << failed_nodes_3[i] << " ";
                        std::cout << std::endl;

                        */

                        if(g.BFS(0, failed_nodes))
                        {
                            for (int k=l4; k<=m4; k++)
                            {
                                survSig[l1][l2][l3][k]=survSig[l1][l2][l3][k] + 1;
                            }
                            break;
                        }

                        if(!failed_nodes.empty())
                            failed_nodes.pop_back();
                    }
                
                    if(!failed_nodes_3.empty())
                        failed_nodes_3.pop_back();

                    failed_nodes.clear();
                    failed_nodes = perm1;
                    failed_nodes.insert(failed_nodes.end(), failed_nodes_2.begin(), failed_nodes_2.end());
                    failed_nodes.insert(failed_nodes.end(), failed_nodes_3.begin(), failed_nodes_3.end());
                    failed_nodes.insert(failed_nodes.end(), perm4.begin(), perm4.end());

                }

                
                if(!failed_nodes_2.empty())
                    failed_nodes_2.pop_back();

                failed_nodes_3=perm3;

                failed_nodes.clear();
                failed_nodes = perm1;
                failed_nodes.insert(failed_nodes.end(), failed_nodes_2.begin(), failed_nodes_2.end());
                failed_nodes.insert(failed_nodes.end(), perm3.begin(), perm3.end());
                failed_nodes.insert(failed_nodes.end(), perm4.begin(), perm4.end());

            }

            if(!perm1.empty())
                perm1.pop_back();

            failed_nodes_2=perm2;

            failed_nodes.clear();
            failed_nodes = perm1;
            failed_nodes.insert(failed_nodes.end(), perm2.begin(), perm2.end());
            failed_nodes.insert(failed_nodes.end(), perm3.begin(), perm3.end());
            failed_nodes.insert(failed_nodes.end(), perm4.begin(), perm4.end());

        }
    }
}


void print_signature(Graph g, int m1, int m2, int m3, int m4)
{
    ofstream myfile;
	myfile.open("signature.txt");

    cout <<endl<<endl;
    for(int l1=0; l1<=m1; l1++)
    {
        for(int l2=0; l2<=m2; l2++)
        {
            for(int l3=0; l3<=m3; l3++)
            {
                for(int l4=0; l4<=m4; l4++)
                {
                    survSig[l1][l2][l3][l4] = survSig[l1][l2][l3][l4]/(double) M;
                    cout << setprecision(6) << survSig[l1][l2][l3][l4] << " ";
                    myfile << setprecision(6) << survSig[l1][l2][l3][l4] << " ";
                }
                    cout << endl;
                    myfile << endl;
            }
            cout << "\n";  
        }
        cout << "\n";
    }
    cout <<endl<<endl;
    myfile.close();
}

/*
void print_signature(Graph g, int m1, int m2, int m3, int m4)
{
    ofstream myfile;
    myfile.open("signature.txt");

    cout << "\n\n===== Survival Signature =====\n\n";
    myfile << "===== Survival Signature =====\n\n";

    for(int l1=0; l1<=m1; l1++)
    {
        cout << "Group1 functioning nodes (l1) = " << l1 << "\n";
        myfile << "Group1 functioning nodes (l1) = " << l1 << "\n";

        for(int l2=0; l2<=m2; l2++)
        {
            cout << "  Group2 functioning nodes (l2) = " << l2 << "\n";
            myfile << "  Group2 functioning nodes (l2) = " << l2 << "\n";

            for(int l3=0; l3<=m3; l3++)
            {
                cout << "    Group3 functioning nodes (l3) = " << l3 << "\n";
                myfile << "    Group3 functioning nodes (l3) = " << l3 << "\n";

                for(int l4=0; l4<=m4; l4++)
                {
                    survSig[l1][l2][l3][l4] = survSig[l1][l2][l3][l4] / (double) M;

                    cout << "      (l1,l2,l3,l4) = ("
                         << l1 << "," << l2 << "," << l3 << "," << l4 << ") : ";

                    cout << setprecision(6) << survSig[l1][l2][l3][l4] << endl;

                    myfile << "("
                           << l1 << "," << l2 << "," << l3 << "," << l4 << ") : ";

                    myfile << setprecision(6) << survSig[l1][l2][l3][l4] << endl;
                }

                cout << endl;
                myfile << endl;
            }

            cout << endl;
            myfile << endl;
        }

        cout << "---------------------------------\n";
        myfile << "---------------------------------\n";
    }

    cout << "\n===== End of Signature =====\n\n";
    myfile << "\n===== End of Signature =====\n";

    myfile.close();
}

*/



// ---------------- survival function --------------------



void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, vector<int>& group3, vector<int>& group4)
{
    ifstream file(filename);
    if(!file) { cout << "Error opening file\n"; exit(1); }

    vector<int> nodes;
    vector<pair<int,int>> arcs;
    string line;

    while(getline(file,line))
    {
        if(line.empty() || line[0]=='#') continue;
        stringstream ss(line);
        string label;
        ss >> label;

        if(label == "Nodes")
        {
            int x;
            while(ss >> x) nodes.push_back(x);
        }
        else if(label == "Group1")
        {
            int x; while(ss >> x) group1.push_back(x);
        }
        else if(label == "Group2")
        {
            int x; while(ss >> x) group2.push_back(x);
        }
        else if(label == "Group3")
        {
            int x; while(ss >> x) group3.push_back(x);
        }
        else if(label == "Group4")
        {
            int x; while(ss >> x) group4.push_back(x);
        }
        else if(label == "Arcs")
        {
            while(getline(file,line))
            {
                if(line.empty()) continue;
                stringstream arcstream(line);
                int u,v;
                if(!(arcstream >> u >> v)) break;
                arcs.push_back({u,v});
            }
        }
    }

    // Build the graph globally
    for(auto &a : arcs)
        g.addEdge(a.first, a.second);

    for (size_t i = 0; i < arcs.size(); ++i) {
        pair<int,int>& a = arcs[i];  // reference
        g.addEdge(a.first, a.second);
        //cout << "Added edge: " << a.first << " -> " << a.second << endl;
    }
}
