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

const int M = 25;              // Number of MC replications

// ---- PARAMETERS -------------------------------------------------------------
const int V = 951;              // Total number of nodes
const int v = V-2;              // Nodes that can fail (source and sink don't fail)
const int m1 = 14;              // Number of nodes in the first group/class of nodes
const int m2 = 40;               // Number of nodes in the second group/class of nodes
const int m3 = v-(m1+m2);            // Number of nodes in the third group/class of nodes



string file_name = "BPG_2T_K3_r20.txt";



// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


clock_t s1, s2, s3, s4, s5;

double survSig[m1+1][m2+1][m3+1]  = {};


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

void signature_estimation(vector<int> group_1, vector<int> group_2, vector<int> group_3, Graph g, int m1, int m2, int m3, int v, int V);

void print_signature(Graph g, int m1, int m2, int m3);

void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, vector<int>& group3);


// ***********************************************************************************


// ------------------ MAIN ----------------------------------------------------------
int main()
{

    s1 = clock();

    string net = "Test Network";

    Graph g(V);

// Either construct a graph by adding edges (in case of a small network) or
// run a function to add edges.

// Either assign the nodes to each class "manually" or following the piece of code below

    vector<int> group_1;
    vector<int> group_2;
    vector<int> group_3;


    read_network_file(g, file_name, group_1, group_2, group_3);    

// Assigns the first m1 even nodes to the first class and the remaining m2 nodes to the second class

    s2 = clock();

    signature_estimation(group_1, group_2, group_3, g, m1, m2, m3, v, V);

    s3 = clock();

    print_signature(g, m1, m2, m3);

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

void signature_estimation(vector<int> group_1, vector<int> group_2, vector<int> group_3, Graph g, int m1, int m2, int m3, int v, int V)
{
    vector<int> perm1;
    vector<int> perm2;
    vector<int> perm3;

    vector<int> failed_nodes;
    vector<int> failed_nodes_2;
    vector<int> sampling1;
    vector<int> sampling2;
    vector<int> sampling3;


    for (int j=1; j <= M; j++)
    {
        perm1.clear();
        perm2.clear();
        perm3.clear();

        perm1 = sample_WO(group_1, group_1.size(), j);
        perm2 = sample_WO(group_2, group_2.size(), j);
        perm3 = sample_WO(group_3, group_3.size(), j);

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

*/
        failed_nodes=perm1;
        failed_nodes.insert(failed_nodes.end(), perm2.begin(), perm2.end());
        failed_nodes.insert(failed_nodes.end(), perm3.begin(), perm3.end());

        failed_nodes_2=perm2;




        for(int l1=0; l1<=m1; l1++)
        {

            for(int l2=0; l2<=m2; l2++)
            {
                for(int l3=0; l3<=m3; l3++)
                {
                    /*
                    std::cout << "----------------------------------" << std::endl;
                    std::cout << "Start iteration l1=" << l1
                            << " l2=" << l2
                            << " l3=" << l3 << std::endl;

                    std::cout << "Failed nodes before BFS: ";
                    for(size_t i=0;i<failed_nodes.size();i++)
                        std::cout << failed_nodes[i] << " ";
                    std::cout << std::endl;

*/
                    if(g.BFS(0, failed_nodes))
                    {
                        for (int k=l3; k<=m3; k++)
                        {
                            survSig[l1][l2][k]=survSig[l1][l2][k] + 1;
                        }
                        break;
                    }
                    if(!failed_nodes.empty())
                        failed_nodes.pop_back();
/*
                    std::cout << "Pop from failed_nodes -> ";
                    for(size_t i=0;i<failed_nodes.size();i++)
                        std::cout << failed_nodes[i] << " ";
                    std::cout << std::endl;
*/
                }

                
                if(!failed_nodes_2.empty())
                    failed_nodes_2.pop_back();

                failed_nodes.clear();
                failed_nodes = perm1;
                failed_nodes.insert(failed_nodes.end(), failed_nodes_2.begin(), failed_nodes_2.end());
                failed_nodes.insert(failed_nodes.end(), perm3.begin(), perm3.end());

                /*
                std::cout << "Rebuilt failed_nodes: ";
                for(size_t i=0;i<failed_nodes.size();i++)
                    std::cout << failed_nodes[i] << " ";
                std::cout << std::endl;
*/
                

            }

            if(!perm1.empty())
                perm1.pop_back();

            failed_nodes_2=perm2;

            /*
            std::cout << "perm1 after pop: ";
            for(size_t i=0;i<perm1.size();i++)
                std::cout << perm1[i] << " ";
            std::cout << std::endl;
*/
            failed_nodes.clear();
            failed_nodes = perm1;
            failed_nodes.insert(failed_nodes.end(), perm2.begin(), perm2.end());
            failed_nodes.insert(failed_nodes.end(), perm3.begin(), perm3.end());


        }
    }
}


void print_signature(Graph g, int m1, int m2, int m3)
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
                survSig[l1][l2][l3] = survSig[l1][l2][l3]/(double) M;
                cout << setprecision(6) << survSig[l1][l2][l3] << " ";
                myfile << setprecision(6) << survSig[l1][l2][l3] << " ";
            }
                cout << endl;
                myfile << endl;
        } 
        cout << "\n";
    }
    cout <<endl<<endl;
    myfile.close();
}



void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, vector<int>& group3)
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

