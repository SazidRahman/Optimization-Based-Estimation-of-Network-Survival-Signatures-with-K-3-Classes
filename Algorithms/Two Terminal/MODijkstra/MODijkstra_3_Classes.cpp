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

const int M = 100;              // Number of MC replications

// ---- PARAMETERS -------------------------------------------------------------
const int V = 951;              // Total number of nodes
const int v = V-2;              // Nodes that can fail (source and sink don't fail)
const int m1 = 14;              // Number of nodes in the first group/class of nodes
const int m2 = 40;               // Number of nodes in the second group/class of nodes
const int m3 = v-(m1+m2);            // Number of nodes in the third group/class of nodes

//string file_name = "2TRN_100medium_C1.txt";

string file_name = "BPG_2T_K3_r20.txt";


// -----------------------------------------------------------------------------

// -------- Data Structures ----------------------------------------------------
double survSig[m1+1][m2+1][m3+1];
bool survSig_filing[m1+1][m2+1][m3+1];

list<array<int, 6>> ndpoints[V];
int Nindex[V] = { 0 };
int d[V][3] = { 0 };
bool InH[V] = { false };

#define N 6

int c[V][3];
int cij[V][3];
int cji[V][3];




// ---- CLASSES AND FUNCTIONS -----------------------------------------------

class Graph
{
public:
    int V;

    list<int> *adj;
    list<int> *pred;

    Graph(int V);

    void addEdge(int v, int w);

    bool BFS(int s, vector<int> inactive, int v);

    list<int> succ_list (int x);

    list<int> pred_list (int x);

    void deleteLists();

    ~Graph();
};

class MaxHeap{
private:
    int _size{};
    vector<array<int, N>> vect = {{-1,0,0,0,0,0}};;

    int p(int i) {return i >> 1;};
    int l(int i) {return i << 1;};
    int r(int i) {return (i << 1) + 1;};

public:

    bool isEmpty() const {return _size == 0;};

    array<int, N> find_max() const {return vect.at(1);};

    void shiftUp (int i);

    void shiftDown (int i);

    void insert (array<int, N> lab);

    void delete_max ();

    void increase_key (array<int, N> lab );

    void print();

    void print_lable(array<int, N> x);

    ~MaxHeap();

};


void node_labeling(vector<int>& group1, vector<int>& group2, vector<int>& group3, Graph g);

bool NewCandLabel (Graph g, int i, array<int, N> l_star, int r, array<int, 6> &l_new, MaxHeap* Heap);

void RelaxProcess (Graph g, int i, array<int, N> l_star, MaxHeap* Heap);

vector<array<int, 6>> lable;

void print_signature(Graph g, int m1, int m2, int m3);

vector<int> sample_WO (vector<int> m, int sizeComb, int j);

void BO_maxCapPath (vector<int> perm1, vector<int> perm2, vector<int> perm3, Graph g, MaxHeap* Heap);

void signature_estimation();


void read_network_file(Graph & g, const string& filename, vector<int>& group1, vector<int>& group2, vector<int>& group3);


// ***********************************************************************************


clock_t s1, s2, s3, s4, s5;

// ------------------ MAIN ----------------------------------------------------------
int main()
{
    s1 = clock();

    lable.reserve(v);
    MaxHeap* Heap = new MaxHeap();

    string net = "Test Network";
    Graph g(V);


// Either construct a graph by adding edges (in case of a small network) or
// run a function to add edges.


// Either assign the nodes to each class "manually" or following the piece of code below

    vector<int> group_1;
    vector<int> group_2;
    vector<int> group_3;

// function power2000 generates the Power 2000 bus electric grid network. Make sure V=4000 since in this function
// all edges are hard-coded.

    read_network_file(g, file_name, group_1, group_2, group_3);


    vector<int> perm1;
    vector<int> perm2;
    vector<int> perm3;

    s2 = clock();


    for (int j=1; j <= M; j++)
    {
       



        perm1 = sample_WO(group_1, group_1.size(), j);
        //perm1.clear();
        //perm1.push_back(3);
        //perm1.push_back(1);



        perm2 = sample_WO(group_2, group_2.size(), j);
		//perm2.clear();
		//perm2.push_back(6);
		//perm2.push_back(4);
		//perm2.push_back(5);
		//perm2.push_back(11);


		
        perm3 = sample_WO(group_3, group_3.size(), j);
        //perm3.clear();
		//perm3.push_back(7);
		//perm3.push_back(2);
		//perm3.push_back(9);
		//perm3.push_back(3);


        // This section is to print out the permutations at each replication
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
        // solves the bi-objective max capacity path problem
        BO_maxCapPath (perm1, perm2, perm3, g, Heap);



        // estimates thesi survival signature
        signature_estimation();

    }

    s3 = clock();

    print_signature(g, m1, m2, m3);

    s4 = clock();

    // Reliability estimation present numerical issues for large networks due to the very large and very small
    // binomial coefficients, result in "NaN" values.

    // reliability_function (m1, m2, m3);

    s5 = clock();

    cout << endl;
    cout << endl <<"MO Algorithm - Run-time Performance:" <<endl;
    cout << "Network system: " << net << ", m1 = " << m1 << ", m2 = " << m2 << ", m3 = " << m3 << ", M = " << M <<endl<<endl;

    cout << "Initialization: " << double(s2 - s1) / double(CLOCKS_PER_SEC) << setprecision(6) << endl << endl;
    cout << "Survival Signature estimation: " << double(s3 - s2) / double(CLOCKS_PER_SEC) << setprecision(6) << endl <<endl;
    cout << "Survival Signature rate: " << (double(s3 - s2) / double(CLOCKS_PER_SEC))/(double(M)) << setprecision(6) << endl <<endl;
    cout << "Printing Signature: " << (double(s4 - s3) / double(CLOCKS_PER_SEC)) << setprecision(6) << endl <<endl;
//    cout << "Reliability estimation: " << double(s4 - s3) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;
//    cout << "Total Time: " << double(s4 - s1) / double(CLOCKS_PER_SEC) << setprecision(5) << endl << endl;


    g.deleteLists();
    delete Heap;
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


bool Graph::BFS(int s, vector<int> inactive, int v)
{

    int nodes = 0;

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

//      cout << s << " ";
        if (s == V-1)
        {
            nodes = true;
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
    return nodes;
}


list<int> Graph::succ_list (int x)
{
    return adj[x];
}

list<int> Graph::pred_list (int x)
{
    return pred[x];
}

void Graph:: deleteLists ()
{
    delete [] adj;
    delete [] pred;
}

Graph::~Graph()
{

}



void MaxHeap::shiftUp(int i){
    if (i > _size) return;
    if (i == 1) return;
    if (vect.at(i)[1] > vect.at(p(i))[1] || (vect.at(i)[1] == vect.at(p(i))[1] && vect.at(i)[2] > vect.at(p(i))[2]) || (vect.at(i)[1] == vect.at(p(i))[1] && vect.at(i)[2] == vect.at(p(i))[2] && vect.at(i)[3] > vect.at(p(i))[3])){
        std::swap(vect.at(p(i)), vect.at(i));
    }
    shiftUp(p(i));
}

void MaxHeap::insert(array<int, N> lab){

    if (_size + 1 >= vect.size()){
        vect.push_back({0, 0, 0, 0, 0, 0});
    }
    vect[++_size] = lab;
    shiftUp(_size);
    return;

}

void MaxHeap::shiftDown(int i) {
    
    if (i > _size) return;

    int swapId = i;

    if (l(i) <= _size && (vect.at(i)[1] < vect.at(l(i))[1] || (vect.at(i)[1] == vect.at(l(i))[1] && vect.at(i)[2] < vect.at(l(i))[2]) || (vect.at(i)[1] == vect.at(l(i))[1] && vect.at(i)[2] == vect.at(l(i))[2] && vect.at(i)[3] < vect.at(l(i))[3])) ) {
        swapId = l(i);
    }

    if (r(i) <= _size && (vect.at(swapId)[1] < vect.at(r(i))[1] || (vect.at(swapId)[1] == vect.at(r(i))[1] && vect.at(swapId)[2] < vect.at(r(i))[2]) || (vect.at(swapId)[1] == vect.at(r(i))[1] && vect.at(swapId)[2] == vect.at(r(i))[2] && vect.at(swapId)[3] < vect.at(r(i))[3])) ) {
        swapId = r(i);
    }

    if (swapId != i) {
        std::swap(vect.at(i), vect.at(swapId));
        shiftDown(swapId);
    }

    return;

}

void MaxHeap::delete_max(){
    array<int, N> maxNum = vect.at(1);
    std::swap(vect.at(1), vect.at(_size--));
    shiftDown(1);
    vect.pop_back();
    return;
}

void MaxHeap::increase_key(array<int, N> lab){
    int s;
    for (int i=0; i < vect.size(); ++i)
    {
        if (vect.at(i)[0] == lab[0])
        {
            vect.at(i)[1] = lab[1];
            vect.at(i)[2] = lab[2];
            vect.at(i)[3] = lab[3];
            vect.at(i)[4] = lab[4];
            vect.at(i)[5] = lab[5];
            s = i;
        }
    }

    shiftUp(s);
}




MaxHeap::~MaxHeap(){

}


bool NewCandLabel (Graph g, int i, array<int, N> l_star, int r, array<int, N> & l_new, MaxHeap* Heap)
{
    bool key = false;

    array<int, 3> f;
    array<int, N> l;
    array<int, N> cl;

    list<int> pred;

    array<int, 3> d;

    d[0] = 0;
    d[1] = 0;
    d[2] = 0;

    pred = g.pred_list(i);

    for (list<int>::iterator j = pred.begin(); j != pred.end(); j++)
    {

        for (list<array<int, N>>::iterator lj=ndpoints[*j].begin(); lj != ndpoints[*j].end(); lj++)
        {

                f[0] = min(c[*j][0], c[i][0]);
                f[1] = min(c[*j][1], c[i][1]);
                f[2] = min(c[*j][2], c[i][2]);

                l=*lj;

                f[0] = min(f[0], l[1]);
                f[1] = min(f[1], l[2]);
                f[2] = min(f[2], l[3]);

                
                if (f[0] > d[0] || (f[0] == d[0] && f[1] > d[1]) || (f[0] == d[0] && f[1] == d[1] && f[2] > d[2])){
                   
                    bool dominated = false;
   
                    for (list<array<int, N>>::iterator iter=ndpoints[i].begin(); iter != ndpoints[i].end(); iter++){
                        cl = *iter;
                        int first_count = 0;
                        int second_count = 0;
                        int third_count = 0;


                        for (int k = 0; k < 3; k++) {

                            if (f[k] > cl[k+1]){
                                first_count += 1;
                            }
                            else if (f[k] < cl[k+1]){
                                second_count += 1;
                            }
                            else if (f[k] == cl[k+1]){
                                third_count += 1;
                            }
                        }
                        if (first_count == 0){
                            dominated = true;
                            break;
                        }
                    }
                    if (dominated == false){
                        d[0] = f[0];
                        d[1] = f[1];
                        d[2] = f[2];
                        l_new[0] = i;
                        l_new[1] = d[0];
                        l_new[2] = d[1];
                        l_new[3] = d[2];
                        l_new[4] = *j;
                        l_new[5] = Nindex[*j];
                        key = true;
                    }
                }
        }
    }

    return key;
}

void node_labeling (vector<int>& perm1, vector<int>& perm2, vector<int>& perm3, Graph g)
{

    vector<int>::iterator it;

    for(int a = 0; a < V; ++a)
    {
        if (a == 0)
        {
            c[0][0] = V;
            c[0][1] = V;
            c[0][2] = V;
        }

        else if(find(perm1.begin(), perm1.end(), a) != perm1.end())
        {
            it = find(perm1.begin(), perm1.end(), a);
            c[a][0] = (it - perm1.begin()) + 1;
            c[a][1] = V;
            c[a][2] = V;
        }

        else if (find(perm2.begin(), perm2.end(), a) != perm2.end())
        {
            it = find(perm2.begin(), perm2.end(), a);
            c[a][0] = V;
            c[a][1] = (it - perm2.begin()) + 1;
            c[a][2] = V;
        }

        else if (find(perm3.begin(), perm3.end(), a) != perm3.end())
        {
            it = find(perm3.begin(), perm3.end(), a);
            c[a][0] = V;
            c[a][1] = V;
            c[a][2] = (it - perm3.begin()) + 1;;
        }

        else
        {
            c[a][0] = V;
            c[a][1] = V;
            c[a][2] = V;
        }
    }
}


void RelaxProcess (Graph g, int i, array<int, N> l_star, MaxHeap* Heap)
{
    array<int, 3> f;
    //array<int, N> l;
    array<int, N> l_new;
    array<int, N> cl;

    list<int> succ;

    succ = g.succ_list(i);

    for(list<int>::iterator j = succ.begin(); j != succ.end(); j++)
    {

        f[0] = min(c[*j][0], c[i][0]);
        f[1] = min(c[*j][1], c[i][1]);
        f[2] = min(c[*j][2], c[i][2]);

        f[0] = min(f[0], l_star[1]);
        f[1] = min(f[1], l_star[2]);
        f[2] = min(f[2], l_star[3]);


        if (f[0] > d[*j][0] || (f[0] == d[*j][0] && f[1] > d[*j][1]) || (f[0] == d[*j][0] && f[1] == d[*j][1] && f[2] > d[*j][2]))
        {
            //l = ndpoints[*j].back();

            bool dominated = false;

            for (list<array<int, N>>::iterator iter=ndpoints[*j].begin(); iter != ndpoints[*j].end(); iter++){

                cl = *iter;
                int rp_counter_1 = 0;
                int rp_counter_2 = 0;
                int rp_counter_3 = 0;

                for  (int k = 0; k < 3; k++){
                    if (f[k] > cl[k+1]){
                        rp_counter_1 += 1;
                    }
                    if (f[k] < cl[k+1]){
                        rp_counter_2 += 1;
                    }
                    if (f[k] == cl[k+1]){
                        rp_counter_3 += 1;
                    }
                }

                if (rp_counter_1 == 0){
                    dominated = true;
                    break;
                }
            }

            if (Nindex[*j] == 0 || dominated == false)
            {
                d[*j][0] = f[0];
                d[*j][1] = f[1];
                d[*j][2] = f[2];

                l_new[0] = *j;
                l_new[1] = d[*j][0];
                l_new[2] = d[*j][1];
                l_new[3] = d[*j][2];
                l_new[4] = i;
                l_new[5] = Nindex[i];


                if (InH[*j] == false)
                {
                    Heap->insert(l_new);
                    InH[*j] = true;
                }
                else
                {
                    Heap->increase_key(l_new);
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


void BO_maxCapPath(vector<int> perm1, vector<int> perm2, vector<int> perm3, Graph g, MaxHeap* Heap)
{
    array<int, N> l_star;
    array<int, 6> l_new ;

    for(int i=0; i<V; i++)
        ndpoints[i].clear();

    int i;

    fill(&d[0][0], &d[0][0] + V*3, 0);
    fill(&Nindex[0], &Nindex[0] + V, 0);
    fill(&InH[0], &InH[0] + V, false);

    node_labeling (perm1, perm2, perm3, g);

    d[0][0] = V;
    d[0][1] = V;
    d[0][2] = V;

    array<int, N> l = {{0, d[0][0], d[0][1], d[0][2], 0, 0}};

    Heap->insert(l);

    InH[0] = true;

    while (!Heap->isEmpty())
    {

        l_star = Heap->find_max();
        Heap->delete_max();

        i = l_star[0];

        d[i][0] = 0;
        d[i][1] = 0;
        d[i][2] = 0;

        Nindex[i] = Nindex[i] + 1;

        ndpoints[i].push_back(l_star);

        InH[i] = false;

        if(NewCandLabel(g, i, l_star, Nindex[i], l_new, Heap))
        {

            Heap->insert(l_new);
            InH[i] = true;
            d[i][0] = l_new[1];
            d[i][1] = l_new[2];
            d[i][2] = l_new[3];
        }
        


        RelaxProcess (g, i, l_star, Heap);
    }
}

void signature_estimation()
{
    array<int, N> l;
    int l1, l2, l3;

    // print remaining ndpoints
/*    
    std::cout << "NDPoints after removing dominated ones:" << std::endl;

    std::list<std::array<int,6> >::iterator it;

    for(it = ndpoints[V-1].begin(); it != ndpoints[V-1].end(); ++it)
    {
        std::cout << (*it)[1] << " "
                << (*it)[2] << " "
                << (*it)[3] << std::endl;
    }
*/

    fill(&survSig_filing[0][0][0], &survSig_filing[0][0][0] + (m1+1)*(m2+1)*(m3+1), false);

   for (list<array<int, N>>::iterator lj=ndpoints[V-1].begin(); lj != ndpoints[V-1].end(); lj++)
   {
        l = *lj;
        if (l[1]<=m1)
           l1 = m1 - l[1];
        else
           l1 = -1;

        if (l[2]<= m2)
           l2 = m2 - l[2];
        else
           l2 = -1;

        if (l[3]<= m3)
           l3 = m3 - l[3];
        else
           l3 = -1;

        for (int i = 0; i <= m1; i++)
        {
          for (int j = 0; j <= m2; j++)
          {
             for (int k = 0; k <= m3; k++)
             {
                if (i > l1 && j > l2 && k > l3)
                    survSig_filing[i][j][k] = true;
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
            if (survSig_filing[i][j][k] == true)
                survSig[i][j][k] = survSig[i][j][k] + 1;
        }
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
