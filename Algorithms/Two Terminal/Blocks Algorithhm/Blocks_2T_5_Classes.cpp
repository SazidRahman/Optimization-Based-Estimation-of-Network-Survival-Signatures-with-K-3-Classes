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
#include <array>


using namespace std;


// Global constants

const int M = 100;             // Number of MC replications

// ---- PARAMETERS -------------------------------------------------------------
const int V = 152;              // Total number of nodes
const int v = V-2;              // Nodes that can fail (source and sink don't fail)
const int m1 = 30;              // Number of nodes in the first group/class of nodes
const int m2 = 15;
const int m3 = 30;
const int m4 = 28;              // Number of nodes in the second group/class of nodes
const int m5 = v-(m1+m2+m3+m4);      // Number of nodes in the third group/class of nodes


// -----------------------------------------------------------------------------

string file_name = "RGN_150_Density75.txt";



// -----------------------------------------------------------------------------

// -------- Data Structures ----------------------------------------------------
double survSig[m1+1][m2+1][m3+1][m4+1][m5+1];
bool survSig_filing[m1+1][m2+1][m3+1][m4+1][m5+1];


std::list<std::array<int,5>> ndpoints;

int c[V][5];


// ---- CLASSES AND FUNCTIONS -----------------------------------------------

class Graph
{
public:
    int V;

    list<int>* adj;
    list<int>* pred;

    vector<bool> Active;   // NEW

    Graph(int V);

    void addEdge(int v, int w);

    list<int> succ_list(int x);
    list<int> pred_list(int x);

    void activate(int v);
    void deactivate(int v);

    void deleteLists();

    ~Graph();
};



void print_signature(Graph g, int m1, int m2, int m3, int m4, int m5);

vector<int> sample_WO (vector<int> m, int sizeComb, int j);

void node_labeling(vector<int>& group1, vector<int>& group2, vector<int>& group3, vector<int>& group4, vector<int>& group5, Graph g);

// Declaration (in header or above main)
void Dijkstra_SO(int l1,
                 int l2,
                 int l3,
                 int l4,
                 const std::vector<int>& perm1,
                 const std::vector<int>& perm2,
                 const std::vector<int>& perm3,
                 const std::vector<int>& perm4,
                 const std::vector<int>& perm5,
                 Graph& g,             // node labels
                 std::list<std::array<int,5>>& ndpoints,
                 std::vector<std::vector<std::vector<std::vector<int>>>>& R,
                 std::vector<std::vector<std::vector<std::vector<int>>>>& Q); // output container


void Dijkstra_SO_Dial(int l1,
                      int l2,
                      int l3,
                      int l4,
                      const std::vector<int>& perm1,
                      const std::vector<int>& perm2,
                      const std::vector<int>& perm3,
                      const std::vector<int>& perm4,
                      const std::vector<int>& perm5,
                      Graph& g,
                      std::list<std::array<int,5>>& ndpoints,
                      std::vector<std::vector<std::vector<std::vector<int>>>>& R,
                      std::vector<std::vector<std::vector<std::vector<int>>>>& Q);

void signature_estimation();

bool dominates(const std::array<int,5>& a, const std::array<int,5>& b);

void remove_dominated_Q(std::list<std::array<int,5>>& ndpoints, std::vector<std::vector<std::vector<std::vector<int>>>>& Q);

void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, 
    vector<int>& group3, vector<int>& group4, vector<int>& group5);



// ***********************************************************************************


clock_t s1, s2, s3, s4, s5;

// ------------------ MAIN ----------------------------------------------------------
int main()
{
    s1 = clock();


    string net = "Test Network";
    Graph g(V);



//    power2000(g, V, m1, m2, m3);


// Either assign the nodes to each class "manually" or following the piece of code below

    vector<int> group_1;
    vector<int> group_2;
    vector<int> group_3;
    vector<int> group_4;
    vector<int> group_5;

// Constructing the graph

    read_network_file(g, file_name, group_1, group_2, group_3, group_4, group_5);

/*
///////// Verification of Graph Creation /////////    
    cout << "Group 1 nodes: ";
    for (auto x : group_1) cout << x << " ";
    cout << endl;

    cout << "Group 2 nodes: ";
    for (auto x : group_2) cout << x << " ";
    cout << endl;

    cout << "Group 3 nodes: ";
    for (auto x : group_3) cout << x << " ";
    cout << endl;

    cout << "Group 4 nodes: ";
    for (auto x : group_4) cout << x << " ";
    cout << endl;

    cout << "Group 5 nodes: ";
    for (auto x : group_5) cout << x << " ";
    cout << endl;
*/


// Assigns the first m1 even nodes to the first class and the remaining m2 nodes to the second class
/*
    int ct1 = 0, ct2 = 0, ct3 = 0;

    for (int i = 1; i <= m1+m2+m3; ++i)
    {
        if((i == 1 || i == 3) && (ct1 < m1)){
            group_1.push_back(i);
            ++ct1;}
        if(i  > 3 && i < 7 && ct2 < m2){
            group_2.push_back(i);
            ++ct2;}
        if((i == 2 || i == 7) && ct3 < m3){
            group_3.push_back(i);
            ++ct3;}
    }
*/


    vector<int> perm1;
    vector<int> perm2;
    vector<int> perm3;
    vector<int> perm4;
    vector<int> perm5;

    s2 = clock();



    for (int j=1; j <= M; j++)
    {
       
    // create 2D indicator array R(v1,v2)
        std::vector<std::vector<std::vector<std::vector<int>>>> R(
            m1 + 2,
            std::vector<std::vector<std::vector<int>>>(
                m2 + 2,
                std::vector<std::vector<int>>(
                    m3 + 2, 
                    std::vector<int>(m4 + 2, 1)
                )
            )
        );

        std::vector<std::vector<std::vector<std::vector<int>>>> Q(
            m1 + 2,
            std::vector<std::vector<std::vector<int>>>(
                m2 + 2,
                std::vector<std::vector<int>>(
                    m3 + 2, 
                    std::vector<int>(m4 + 2, -V)
                )
            )
        );



        
        //perm1 = sample_WO(group_1, group_1.size(), j);
        perm1 = sample_WO(group_1, group_1.size(), j);
        //perm1.clear();
        //perm1.push_back(1);
        //perm1.push_back(3);


        perm2 = sample_WO(group_2, group_2.size(), j);
		//perm2.clear();
		//perm2.push_back(4);
		//perm2.push_back(6);
		//perm2.push_back(5);
		//perm2.push_back(11);

		
        perm3 = sample_WO(group_3, group_3.size(), j);
        //perm3.clear();
		//perm3.push_back(2);
		//perm3.push_back(7);
		//perm3.push_back(9);
		//perm3.push_back(3);


        perm4 = sample_WO(group_4, group_4.size(), j);



        perm5 = sample_WO(group_5, group_5.size(), j);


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

        std::cout << "perm5: ";
        for (size_t i = 0; i < perm5.size(); ++i) std::cout << perm5[i] << " ";
        std::cout << std::endl;
*/

        node_labeling (perm1, perm2, perm3, perm4, perm5, g);


        for(int i = 0; i < group_1.size(); i++)
        {
            //cout << "Group 1 size " << group_1.size() << " and iterator i : " << i << " we are activating node : " << group_1[i] << endl;
            g.activate(group_1[i]);
        }

        for(int i = 0; i < group_2.size(); i++)
            g.activate(group_2[i]);

        for(int i = 0; i < group_3.size(); i++)
            g.activate(group_3[i]);

        for(int i = 0; i < group_4.size(); i++)
            g.activate(group_4[i]);



        for (int v1=1; v1 <= m1+1; v1++)
        {

            //cout << " v1 value at current loop: " << v1 << endl;
            
            if (v1 > 1)
                g.deactivate(perm1[v1-2]);

            for (int v2=1; v2<= m2+1; v2++)
            {

                //cout << " v2 value at current loop: " << v2 << endl;

                if(v2 > 1)
                    g.deactivate(perm2[v2-2]);

                for (int v3=1; v3<= m3+1; v3++)
                {

                    //cout << " v3 value at current loop: " << v3 << endl;

                    if (v3 > 1)
                        g.deactivate(perm3[v3-2]);

                    for (int v4=1; v4<= m4+1; v4++)
                    {
                        
                        if (v4 > 1)
                        {
                            //cout << " Checking on which node gets deactivated: " << perm4[v4-2] << endl;
                            g.deactivate(perm4[v4-2]);
                        }

                        if (R[v1][v2][v3][v4] == 1)
                        {
                            /*
                            std::cout << "Activated nodes for group 1: ";

                            for(int i = 0; i < group_1.size(); i++)
                                if(g.Active[group_1[i]] == true){
                                    std::cout << group_1[i] << " ";
                                }

                            std::cout << std::endl;

                            std::cout << "Activated nodes for group 2: ";

                            for(int i = 0; i < group_2.size(); i++)
                                if(g.Active[group_2[i]] == true){
                                    std::cout << group_2[i] << " ";
                                }

                            std::cout << std::endl;


                            std::cout << "Activated nodes for group 3: ";

                            for(int i = 0; i < group_3.size(); i++)
                                if(g.Active[group_3[i]] == true){
                                    std::cout << group_3[i] << " ";
                                }

                            std::cout << std::endl;


                            std::cout << "Activated nodes for group 4: ";

                            for(int i = 0; i < group_4.size(); i++)
                                if(g.Active[group_4[i]] == true){
                                    std::cout << group_4[i] << " ";
                                }

                            std::cout << std::endl;
                            */

                            // solves the bi-objective max capacity path proble
                            Dijkstra_SO_Dial(v1, v2, v3, v4, perm1, perm2, perm3, perm4, perm5, g, ndpoints, R, Q);

        // Comment out to print out the updates on Q matrix after every Dijkstra run                    
                        /*
                            cout << "UPDATED Q MATRIX: " << "\n" << endl;
                            for(int i = 1; i <= m1+1; i++)
                            {
                                for(int j = 1; j <= m2+1; j++)
                                {
                                    for(int k = 1; k <= m3+1; k++)
                                    {
                                        for(int l = 1; l <= m4+1; l++)
                                        {
                                            std::cout << Q[i][j][k][l] << " ";
                                        }
                                        std::cout << std::endl;
                                    }
                                    std::cout << std::endl;
                                }
                                std::cout << std::endl;
                            }


                            cout << "---- ndpoints ----" << endl;

                            for (std::list<std::array<int,5>>::iterator it = ndpoints.begin();
                                it != ndpoints.end();
                                ++it)
                            {
                                cout << "("
                                    << (*it)[0] << ", "
                                    << (*it)[1] << ", "
                                    << (*it)[2] << ", "
                                    << (*it)[3] << ", "
                                    << (*it)[4] << ")"
                                    << endl;
                            }
                        */
                        }
                    }
                    for(int i = 0; i < group_4.size(); i++)
                        g.activate(group_4[i]);
                }
                for(int i = 0; i < group_3.size(); i++)
                    g.activate(group_3[i]);
            }
            for(int i = 0; i < group_2.size(); i++)
                g.activate(group_2[i]);
        }


        

        perm1.clear();
        perm2.clear();
        perm3.clear();
        perm4.clear();
        perm5.clear();

        // estimates thesi survival signature
        remove_dominated_Q(ndpoints, Q);

        ////  Printing updated Q matrix after removing dominated ndpoints (Phase 2) /////

       /*
        cout << "UPDATED Q MATRIX (PHASE 2): " << "\n" << endl;
        for(int i = 1; i <= m1+1; i++)
        {
            for(int j = 1; j <= m2+1; j++)
            {
                for(int k = 1; k <= m3+1; k++)
                {
                    for(int l = 1; l <= m4+1; l++)
                    {
                        std::cout << Q[i][j][k][l] << " ";
                    }
                    std::cout << std::endl;
                }
                std::cout << std::endl;
            }
            std::cout << std::endl;
        }
*/

        //remove_dominated(ndpoints);

        /*
        // print remaining ndpoints
        std::cout << "NDPoints after removing dominated ones:" << std::endl;

        std::list<std::array<int,5> >::iterator it;
        for(it = ndpoints.begin(); it != ndpoints.end(); ++it)
        {
            std::cout << "(" 
                    << (*it)[0] << ", "
                    << (*it)[1] << ", "
                    << (*it)[2] << ", "
                    << (*it)[3] << ", "
                    << (*it)[4] << ")"
                    << std::endl;
        }
*/

/*
        for(int i = 1; i <= m1+1; i++)
        {
            for(int j = 1; j <= m2+1; j++)
            {
                for(int k = 1; k <= m3+1; k++)
                {
                    for(int l = 1; l <= m4+1; l++)
                    {
                        std::cout << Q[i][j][k][l] << " ";
                    }
                    std::cout << std::endl;
                }
                std::cout << std::endl;
            }
            std::cout << std::endl;
        }

*/
        signature_estimation();

        ndpoints.clear();

        //cout << "/////////// End of iteration :" << j << " /////////////" << endl;
    
    }




    s3 = clock();

    print_signature(g, m1, m2, m3, m4, m5);

    s4 = clock();

    // Reliability estimation present numerical issues for large networks due to the very large and very small
    // binomial coefficients, result in "NaN" values.

    // reliability_function (m1, m2, m3);

    s5 = clock();

    cout << endl;
    cout << endl <<"MO Algorithm - Run-time Performance:" <<endl;
    cout << "Network system: " << net << ", m1 = " << m1 << ", m2 = " << m2 << ", m3 = " << m3 << ", m4 = " << m4 << ", m5 = " << m5 << ", M = " << M <<endl<<endl;

    cout << "Initialization: " << double(s2 - s1) / double(CLOCKS_PER_SEC) << setprecision(6) << endl << endl;
    cout << "Survival Signature estimation: " << double(s3 - s2) / double(CLOCKS_PER_SEC) << setprecision(6) << endl <<endl;
    cout << "Survival Signature rate: " << (double(s3 - s2) / double(CLOCKS_PER_SEC))/(double(M)) << setprecision(6) << endl <<endl;
    cout << "Printing Signature: " << (double(s4 - s3) / double(CLOCKS_PER_SEC)) << setprecision(6) << endl <<endl;
//    cout << "Reliability estimation: " << double(s4 - s3) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;
//    cout << "Total Time: " << double(s4 - s1) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;


    g.deleteLists();

    return 0;
}
// *************************************************************************





/*  ~~~~~~~ Class Graph  ~~~~~~~~~~~ */

Graph::Graph(int V)
{
    this->V = V;

    adj = new list<int>[V];
    pred = new list<int>[V];

    Active.resize(V, true);   // all nodes OFF
}

void Graph::addEdge(int u, int w)
{
    adj[u].push_back(w);
    pred[w].push_back(u);
}

list<int> Graph::succ_list(int x)
{
    list<int> filtered;

    for (int v : adj[x])
    {
        if (Active[v])
        {
            filtered.push_back(v);
        }
    }

    return filtered;
}

list<int> Graph::pred_list(int x)
{
    list<int> filtered;

    for (int v : pred[x])
    {
        if (Active[v])
        {
            filtered.push_back(v);
        }
    }

    return filtered;
}

void Graph:: deleteLists ()
{
    delete [] adj;
    delete [] pred;
}

void Graph::activate(int v)
{
    Active[v] = true;
}

void Graph::deactivate(int v)
{
    Active[v] = false;
}

Graph::~Graph()
{

}





void node_labeling (vector<int>& perm1, vector<int>& perm2, vector<int>& perm3, vector<int>& perm4, vector<int>& perm5, Graph g)
{

    vector<int>::iterator it;

    for(int a = 0; a < V; ++a)
    {
        if (a == 0)
        {
            c[0][0] = V;
            c[0][1] = V;
            c[0][2] = V;
            c[0][3] = V;
            c[0][4] = V;
        }

        else if(find(perm1.begin(), perm1.end(), a) != perm1.end())
        {
            it = find(perm1.begin(), perm1.end(), a);
            c[a][0] = (it - perm1.begin()) + 1;
            c[a][1] = V;
            c[a][2] = V;
            c[a][3] = V;
            c[a][4] = V;
        }

        else if (find(perm2.begin(), perm2.end(), a) != perm2.end())
        {
            it = find(perm2.begin(), perm2.end(), a);
            c[a][0] = V;
            c[a][1] = (it - perm2.begin()) + 1;
            c[a][2] = V;
            c[a][3] = V;
            c[a][4] = V;
        }

        else if (find(perm3.begin(), perm3.end(), a) != perm3.end())
        {
            it = find(perm3.begin(), perm3.end(), a);
            c[a][0] = V;
            c[a][1] = V;
            c[a][2] = (it - perm3.begin()) + 1;
            c[a][3] = V;
            c[a][4] = V;
        }

        else if (find(perm4.begin(), perm4.end(), a) != perm4.end())
        {
            it = find(perm4.begin(), perm4.end(), a);
            c[a][0] = V;
            c[a][1] = V;
            c[a][2] = V;
            c[a][3] = (it - perm4.begin()) + 1;
            c[a][4] = V;
        }


        else if (find(perm5.begin(), perm5.end(), a) != perm5.end())
        {
            it = find(perm5.begin(), perm5.end(), a);
            c[a][0] = V;
            c[a][1] = V;
            c[a][2] = V;
            c[a][3] = V;
            c[a][4] = (it - perm5.begin()) + 1;
        }

        else
        {
            c[a][0] = V;
            c[a][1] = V;
            c[a][2] = V;
            c[a][3] = V;
            c[a][4] = V;
        }
/*
        cout << "Label for Node : " << a << "("
        << c[a][0] << ", "
        << c[a][1] << ", "
        << c[a][2] << ", "
        << c[a][3] << ", "
        << c[a][4] << ")"
        << endl;
*/
    }

}




bool dominates(const std::array<int,5>& a, const std::array<int,5>& b)
{
    return (a[0] >= b[0] &&
            a[1] >= b[1] &&
            a[2] >= b[2] &&
            a[3] >= b[3] &&
            a[4] >= b[4]);
}



void remove_dominated_Q(std::list<std::array<int,5> >& ndpoints, std::vector<std::vector<std::vector<std::vector<int>>>>& Q)
{

    int v[5];           // v[1], v[2]

    for(v[1] = m1 + 1; v[1] >= 1; v[1]--)
    {
        for(v[2] = m2 + 1; v[2] >= 1; v[2]--)
        {
            for(v[3] = m3 + 1; v[3] >= 1; v[3]--)
            {
                for(v[4] = m4 + 1; v[4] >= 1; v[4]--)
                {
                    if(Q[v[1]][v[2]][v[3]][v[4]] != -V)
                    {
                        for(int k = 1; k <= 4; k++)
                        {
                            int nv1 = v[1];
                            int nv2 = v[2];
                            int nv3 = v[3];
                            int nv4 = v[4];

                            if(k == 1) nv1 -= 1;
                            if(k == 2) nv2 -= 1;
                            if(k == 3) nv3 -= 1;
                            if(k == 4) nv4 -= 1;

                            if((k == 1 && v[1] > 1) || (k == 2 && v[2] > 1) || (k == 3 && v[3] > 1) || (k == 4 && v[4] > 1))
                            {
                                if(Q[v[1]][v[2]][v[3]][v[4]] >= Q[nv1][nv2][nv3][nv4])
                                {
                                    Q[nv1][nv2][nv3][nv4] = Q[v[1]][v[2]][v[3]][v[4]];

                                    std::list<std::array<int,5> >::iterator it = ndpoints.begin();

                                    while(it != ndpoints.end())
                                    {
                                        if((*it)[0] == nv1 && (*it)[1] == nv2 && (*it)[2] == nv3 && (*it)[3] == nv4)
                                        {
                                            it = ndpoints.erase(it);   // erase returns next iterator
                                        }
                                        else
                                        {
                                            ++it;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


vector<int> sample_WO (vector<int> m, int sizeComb, int j)
{
    random_device myRandomDevice;
    unsigned seed = j; //myRandomDevice(); // 2*j; (when generating the same random numbers)
	// unsigned seed = chrono::system_clock::now().time_since_epoch().count(); \\(Windows)
    default_random_engine myRandomEngine(seed);

    shuffle(m.begin(), m.end(), myRandomEngine);
    vector<int> result(m.begin(), m.begin() + sizeComb);

    return result;

}


void Dijkstra_SO(int l1,
                 int l2,
                 int l3,
                 int l4,
                 const std::vector<int>& perm1,
                 const std::vector<int>& perm2,
                 const std::vector<int>& perm3,
                 const std::vector<int>& perm4,
                 const std::vector<int>& perm5,
                 Graph& g,
                 std::list<std::array<int,5>>& ndpoints,        // output container
                 std::vector<std::vector<std::vector<std::vector<int>>>>& R,
                 std::vector<std::vector<std::vector<std::vector<int>>>>& Q)              // 2D indicator
{

    /*
    std::cout << "Entered Dijkstra_SO\n";

    std::cout << "perm1 size: " << perm1.size() << std::endl;
    std::cout << "perm2 size: " << perm2.size() << std::endl;
    std::cout << "perm3 size: " << perm3.size() << std::endl;
    std::cout << "perm4 size: " << perm4.size() << std::endl;
    std::cout << "perm4 size: " << perm5.size() << std::endl;

    std::cout << "R size: " << R.size() << std::endl;
    std::cout << "Q size: " << Q.size() << std::endl;

    
    cout << "---- GRAPH DEBUG ----" << endl;
    cout << "Address of g: " << &g << endl;
    std::cout << "Graph V: " << g.V << std::endl;
    cout << "Active size: " << g.Active.size() << endl;
    cout << "Node activation status:" << endl;

    for(int i = 0; i < g.V; i++)
    {
        cout << "Node " << i << " Active = " << g.Active[i] << endl;
    }
    cout << "\nAdjacency lists:" << endl;

    for(int i = 0; i < g.V; i++)
    {
        cout << "Node " << i << " -> ";

        for(int v : g.adj[i])
        {
            cout << v << " ";
        }

        cout << endl;
    }   
    cout << "\nPredecessor lists:" << endl;

    for(int i = 0; i < g.V; i++)
    {
        cout << "Node " << i << " <- ";

        for(int v : g.pred[i])
        {
            cout << v << " ";
        }

        cout << endl;
    }
    if(g.Active.size() != g.V)
    {
        cout << "ERROR: Active vector size mismatch!" << endl;
        exit(1);
    }
    cout << "adj pointer: " << g.adj << endl;
    cout << "pred pointer: " << g.pred << endl;
*/

    int V = g.V;

    /*
    cout << " v1 values: " << l1 << endl;
    cout << " v2 values: " << l2 << endl;
    cout << " v3 values: " << l3 << endl;
    cout << " v4 values: " << l4 << endl;

    std::cout << "Solving Dijkstra for: "
            << (l1-1) << " failed nodes in group 1, "
            << (l2-1) << " failed nodes in group 2, "
            << (l3-1) << " failed nodes in group 3, "
            << (l4-1) << " failed nodes in group 4" 
            << std::endl;  
*/

    // cap[v] = max capacity to node v
    std::vector<int> cap(V, 0);
    std::vector<bool> visited(V, false);
    std::vector<int> pred_d(V, -1); // predecessor to track path

    cap[0] = INT_MAX; // source capacity

    // --- Dijkstra / max-capacity
    for(int i = 0; i < V; i++)
    {
        int u = -1;
        int best = -1;

        // select unvisited node with max capacity
        for(int v = 0; v < V; v++)
        {
            if(!visited[v] && cap[v] > best)
            {
                best = cap[v];
                u = v;
            }
        }

        if(u == -1) break; // no reachable nodes left
        visited[u] = true;

        // relax edges
        for(int v : g.succ_list(u))
        {
            // only consider active nodes with positive c[v][2]
            if(!visited[v] && c[v][4] > 0)
            {
                int new_cap = std::min(cap[u], c[v][4]);
                if(new_cap > cap[v])
                {
                    cap[v] = new_cap;
                    pred_d[v] = u; // track predecessor
                }
            }
        }
    }

    // --- Check if sink is reachable
    if(cap[V-1] > 0)
    {
        // trace back the max-capacity path to compute bottleneck capacities
        int v = V-1;
        int v1 = V; // initialize with input
        int v2 = V;
        int v3 = V;
        int v4 = V;

        while(v != -1)
        {
            if(c[v][0] < v1) v1 = c[v][0];
            if(c[v][1] < v2) v2 = c[v][1];
            if(c[v][2] < v3) v3 = c[v][2];
            if(c[v][3] < v4) v4 = c[v][3];
            v = pred_d[v];
        }

        // record NDPoint: (max c0, max c1, max-capacity)
        ndpoints.push_back({v1, v2, v3, v4, cap[V-1]});
        if (v1 == V)
        {
            if (v2 == V)
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[m1+1][m2+1][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][m2+1][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[m1+1][m2+1][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][m2+1][v3][v4] = cap[V-1];
                    }
                }
            }
            else
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[m1+1][v2][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][v2][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[m1+1][v2][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][v2][v3][v4] = cap[V-1];
                    }
                }
            }
        }
        else
        {
            if (v2 == V)
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[v1][m2+1][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][m2+1][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[v1][m2+1][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][m2+1][v3][v4] = cap[V-1];
                    }
                }
            }
            else
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[v1][v2][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][v2][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[v1][v2][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][v2][v3][v4] = cap[V-1];
                    }
                }
            }
        }

/*
        std::cout << "Added NDPoint: "
                  << v1 << " "
                  << v2 << " "
                  << v3 << " "
                  << v4 << " "
                  << cap[V-1] << std::endl;
*/

/*
//////////////KEY ISSUE LIES HERE///////////////////
////////////////////////////////////////////////////

        for(int i = l1; i <= min(v1,m1); i++)
        {
            for(int j = l2; j <= min(v2,m2); j++)
            {
                R[i][j] = 0;
            }
        }

        std::cout << "Updating until: "
                << v1 << " " << v2 << std::endl;
*/


    }
    else
    {
        //std::cout << "No feasible path found for (" 
        //          << l1 << ", " << l2 <<  ", "  << l3 << ", "  << l4 <<")" << std::endl;
        
        for(int i = l1; i <= m1; i++)
        {
            for(int j = l2; j <= m2; j++)
            {
                for(int k = l3; k <= m3; k++)
                {
                    for(int l = l4; l <= m4; l++)
                    {
                        R[i][j][k][l] = 0;
                    }
                }
            }
        }
        
    }
}




void Dijkstra_SO_Dial(int l1,
                      int l2,
                      int l3,
                      int l4,
                      const std::vector<int>& perm1,
                      const std::vector<int>& perm2,
                      const std::vector<int>& perm3,
                      const std::vector<int>& perm4,
                      const std::vector<int>& perm5,
                      Graph& g,
                      std::list<std::array<int,5>>& ndpoints,
                      std::vector<std::vector<std::vector<std::vector<int>>>>& R,
                      std::vector<std::vector<std::vector<std::vector<int>>>>& Q)
{
    int V = g.V;

    /*
    std::cout << "Solving Dijkstra for: "
            << (l1-1) << " failed nodes in group 1, "
            << (l2-1) << " failed nodes in group 2, "
            << (l3-1) << " failed nodes in group 3, "
            << (l4-1) << " failed nodes in group 4" 
            << std::endl;

    */
    // --- max capacity to each node
    std::vector<int> cap(V, 0);
    std::vector<int> pred_d(V, -1);


    cap[0] = INT_MAX; // source capacity

    

    // Determine maximum possible node capacity (for buckets)
    int C = 0;
    for(int v = 0; v < V; v++) 
        C = std::max(C, c[v][4]);

    

    // --- Initialize buckets
    std::vector<std::list<int>> B(C + 1);
    B[C].push_back(0); // start with source in top bucket

    std::vector<bool> in_bucket(V, false);
    in_bucket[0] = true;

    // --- Process buckets from high to low
    for(int curr_cap = C; curr_cap >= 0; )
    {
        if(B[curr_cap].empty()) { curr_cap--; continue; }

        int u = B[curr_cap].front();
        B[curr_cap].pop_front();
        in_bucket[u] = false;

        // Relax neighbors
        for(int v : g.succ_list(u))
        {
            if(c[v][4] <= 0) continue; // inactive node

            int new_cap = std::min(cap[u], c[v][4]);
            if(new_cap > cap[v])
            {
                cap[v] = new_cap;
                pred_d[v] = u;

                // Put v in the appropriate bucket if not already in it
                if(!in_bucket[v])
                {
                    B[new_cap].push_back(v);
                    in_bucket[v] = true;
                }
            }
        }
    }


    // --- Check if sink is reachable
    if(cap[V-1] > 0)
    {
        int v = V-1;
        int v1 = V; // bottleneck along c[v][0]
        int v2 = V; // bottleneck along c[v][1]
        int v3 = V; // bottleneck along c[v][1]
        int v4 = V; // bottleneck along c[v][1]


        while(v != -1)
        {
            if(c[v][0] < v1) v1 = c[v][0];
            if(c[v][1] < v2) v2 = c[v][1];
            if(c[v][2] < v3) v3 = c[v][2];
            if(c[v][3] < v4) v4 = c[v][3];
            v = pred_d[v];
        }


        ndpoints.push_back({v1, v2, v3, v4, cap[V-1]});
        
        if (v1 == V)
        {
            if (v2 == V)
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[m1+1][m2+1][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][m2+1][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[m1+1][m2+1][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][m2+1][v3][v4] = cap[V-1];
                    }
                }
            }
            else
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[m1+1][v2][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][v2][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[m1+1][v2][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[m1+1][v2][v3][v4] = cap[V-1];
                    }
                }
            }
        }
        else
        {
            if (v2 == V)
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[v1][m2+1][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][m2+1][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[v1][m2+1][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][m2+1][v3][v4] = cap[V-1];
                    }
                }
            }
            else
            {
                if (v3 == V)
                {
                    if (v4 == V)
                    {
                        Q[v1][v2][m3+1][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][v2][m3+1][v4] = cap[V-1];
                    }
                }
                else
                {
                    if (v4 == V)
                    {
                        Q[v1][v2][v3][m4+1] = cap[V-1];
                    }
                    else
                    {
                        Q[v1][v2][v3][v4] = cap[V-1];
                    }
                }
            }
        }
        /*
        cout << "Verification Ongoing" << endl;

        std::cout << "Added NDPoint: "
                  << v1 << " "
                  << v2 << " "
                  << v3 << " "
                  << v4 << " "
                  << cap[V-1] << std::endl;
        */


//////////////KEY ISSUE HERE/////////////////
/////////////////////////////////////////////
        // Update R for all dominated points
        for(int i = l1; i <= std::min(v1, m1+1); i++)
        {
            for(int j = l2; j <= std::min(v2, m2+1); j++)
            {
                for(int k = l3; k <= std::min(v3, m3+1); k++)
                {
                    for(int l = l4; l <= std::min(v4, m4+1); l++)
                    {
                        R[i][j][k][l] = 0;
                    }
                }
            }
        }
        /*
        std::cout << "Updating R until: "
                  << v1 << " " << v2  << " " << v3 << " " << v4 << std::endl;
        */



    }
    else
    {
        /*
        std::cout << "No feasible path found for (" 
                  << l1 << ", " << l2 <<  ", " << l3 <<  ", " << l4 << ")" << std::endl;
        */

        for(int i = l1; i <= m1; i++)
        {
            for(int j = l2; j <= m2; j++)
            {
                for(int k = l3; k <= m3; k++)
                {
                    for(int l = l4; l <= m4; l++)
                    {
                        R[i][j][k][l] = 0;
                    }
                }
            }
        }
    }
}





void signature_estimation()
{
    array<int, 5> l;
    int l1, l2, l3, l4, l5;


    fill(&survSig_filing[0][0][0][0][0], &survSig_filing[0][0][0][0][0] + (m1+1)*(m2+1)*(m3+1)*(m4+1)*(m5+1), false);

   for (list<array<int, 5>>::iterator lj=ndpoints.begin(); lj != ndpoints.end(); lj++)
   {
        l = *lj;
        if (l[0]<=m1)
           l1 = m1 - l[0];
        else
           l1 = -1;

        if (l[1]<= m2)
           l2 = m2 - l[1];
        else
           l2 = -1;

        if (l[2]<= m3)
           l3 = m3 - l[2];
        else
           l3 = -1;

        if (l[3]<= m4)
           l4 = m4 - l[3];
        else
           l4 = -1;

        if (l[4]<= m5)
           l5 = m5 - l[4];
        else
           l5 = -1;


        for (int i = 0; i <= m1; i++)
        {
            for (int j = 0; j <= m2; j++)
            {
                for (int k = 0; k <= m3; k++)
                {
                    for (int r = 0; r <= m4; r++)
                    {
                        for (int q = 0; q <= m5; q++)
                        {
                            if (i > l1 && j > l2 && k > l3 && r > l4 && q > l5)
                                survSig_filing[i][j][k][r][q] = true;
                        }
                    }
                }
            }
        }
    }


    for(int i=0; i<=m1; i++)
    {
        for(int j=0; j<=m2; j++)
        {
            for(int k=0; k<=m3; k++)
            {
                for (int r = 0; r <= m4; r++)
                {
                    for (int q = 0; q <= m5; q++)
                    if (survSig_filing[i][j][k][r][q] == true)
                        survSig[i][j][k][r][q] = survSig[i][j][k][r][q] + 1;
                }
            }
        }
    }
}



void print_signature(Graph g, int m1, int m2, int m3, int m4, int m5)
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
                    for(int l5=0; l5<=m5; l5++)
                    {
                        survSig[l1][l2][l3][l4][l5] = survSig[l1][l2][l3][l4][l5]/(double) M;
                        cout << setprecision(6) << survSig[l1][l2][l3][l4][l5] << " ";
                        myfile << setprecision(6) << survSig[l1][l2][l3][l4][l5] << " ";
                    }                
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




void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, 
    vector<int>& group3, vector<int>& group4, vector<int>& group5)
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
        else if(label == "Group5")
        {
            int x; while(ss >> x) group5.push_back(x);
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
