AIRPLANE ELECTRICAL NETWORK (AirplaneEN)
========================================

1. Source of the network figure
--------------------------------
The airplane network is shown in Figure 5b of our paper. The original
source of the figure is:

S. Sebastio, K. S. Trivedi, D. Wang, and X. Yin, "Fast computation of
bounds for two-terminal network reliability," European Journal of
Operational Research, vol. 238, no. 3, pp. 810-823, 2014.

See the companion image Airplane_Figure.png. The instance descriptions
are given in Appendix C: Test Instances of our paper.

2. Translation of node labels
-----------------------------
The 82 vertices in the figure are numbered consecutively by group,
with source s = 0 and target t = 81.

Figure labels    Numerical IDs    Translation
source (s)       0                s = 0
A1--A14          1--14            Ai = i
B1--B16          15--30           Bi = 14+i
C1--C6           31--36           Ci = 30+i
D1--D20          37--56           Di = 36+i
E1--E14          57--70           Ei = 56+i
F1--F10          71--80           Fi = 70+i
target (t)       81               t = 81

3. Network representation for MODijkstra and MOBST
----------------------------------------------------
The four test instances share the same 82 nodes and 171 physical
connections in Figure 5b. The data representation differs according
to the algorithm used.

Two-terminal instance (AIRPLANE_2T_K3.txt; MODijkstra):
  The original diagram is a mixed network with both one-way arcs
  (connections bearing arrowheads) and undirected edges. MODijkstra
  requires directed arc records. We therefore preserve each existing
  one-way arc (u,v) without adding its reverse, and represent each
  undirected edge {u,v} by both (u,v) and (v,u).
  For example, source -> A1 is written only as 0 1, whereas A1--A3
  is represented by 1 3 and 3 1.

  Based on visual transcription of the supplied figure, the 171
  original connections comprise 73 directed arcs and 98 undirected
  edges. Thus the 2T file contains 73 + 2*98 = 269 directed arcs.

  Directionality audit:
    Connection category            Directed   Undirected
    source to A                        10          0
    A to B                             11          0
    B to C or D                        10          0
    C to D                              7          0
    D to E                             11          0
    E to F or target                   12          0
    within F                           10          0
    F to target                         2          0
    within A, B, C, D, E                0         98
    Total                              73         98

  The within-group F arcs are F1->F2, F1->F3, F4->F2, F2->F5,
  F3->F5, F6->F7, F8->F7, F7->F10, F8->F9, and F9->F10.
  In particular, F4->F2 and F8->F7 must not be reversed just to
  make the numeric IDs ascending. The directionality audit is
  based on the supplied image rather than a machine-readable
  source graph; overlapping arrowheads were interpreted using
  the forward direction of the inter-group connections.

All-terminal instances (AIRPLANE_AT_K3/K4/K5.txt; MOBST):
  We explicitly assume that all 171 original connections can be
  treated as undirected edges, including the originally directed
  arcs. MOBST operates on undirected edges, so each connection is
  listed only once with its smaller numerical endpoint first.
  For example, source -> A1 is written as 0 1, but in AT this row
  represents the undirected edge {0,1}, not a one-way arc.
  Each AT file has 171 undirected edge records. The unreliable
  edges are classified in accordance with Appendix C.

All four files share the same 171 underlying connections after
disregarding direction. The 269 arc entries in 2T preserve the mixed
network's directionality; the 171 entries in AT represent the
undirected assumption. There are no duplicate ordered arcs in 2T,
no duplicate unordered edges in AT, and no self-loops in any file.

The previous transcription contained 167 distinct edges. On revisiting
the supplied figure, the following missing edges were identified:
  B3--D3 (17,39); B11--C6 (25,36);
  E8--E9 (64,65); E8--target (64,81).
Two endpoint corrections were also made:
  B12--B16 (26,30) -> B9--B16 (23,30);
  D13--E7 (49,63)  -> D13--E8 (49,64).
The redundant repetition of B15--B16 (29,30) in the earlier arc files
remains removed. All four revised data files use the same underlying connection set.

4. Two-terminal node-based test instance
----------------------------------------
AIRPLANE_2T_K3.txt implements K = 3 unreliable node classes, with
C0 = {s,t} U E, where E denotes the set of all original connections (not the
node group labeled E). Thus the two terminals and all connections
are assumed reliable, and the 80 remaining nodes are classified as follows:

  C1: Groups A and D (IDs 1--14, 37--56); n1 = 34 nodes.
  C2: Groups B and E (IDs 15--30, 57--70); n2 = 30 nodes.
  C3: Groups C and F (IDs 31--36, 71--80); n3 = 16 nodes.

The header's Group_i_size counts nodes, not arcs. The Arcs section
lists the 269 directed arcs representing the mixed network of
73 one-way arcs and 98 undirected physical edges.

Note on Appendix C: the quoted description specifies C1 = C or F,
C2 = B or E, C3 = A or D, but gives n1=34, n2=30, n3=16.
The paper-class correspondence above follows the stated class sizes
(34, 30, 16). The first and third group definitions in the quoted
Appendix C text are transposed relative to those counts.

For code execution only, the data-file groups are numbered in increasing
order of size; this does not change class membership or the paper labels:

  Data-file Group1 = paper C3 (C and F), 16 nodes.
  Data-file Group2 = paper C2 (B and E), 30 nodes.
  Data-file Group3 = paper C1 (A and D), 34 nodes.

The Group_i_size values in the data file are therefore 16, 30, 34.

5. All-terminal edge-based test instances
-----------------------------------------
As described in Appendix C: Test Instances, the 171 distinct
undirected edges are randomly assigned to K unreliable edge classes.
The original paper-class sizes are:

File                    K   Physical edges per PAPER class
AIRPLANE_AT_K3.txt      3   64, 50, 57
AIRPLANE_AT_K4.txt      4   11, 42, 45, 73
AIRPLANE_AT_K5.txt      5   3, 4, 30, 49, 85

For code execution only, file groups are numbered in ascending order
of class size. The assignment of individual edges to their original
classes is unchanged. The mappings are:

File                    Code groups -> original paper classes
AIRPLANE_AT_K3.txt      Group1=C2, Group2=C3, Group3=C1
AIRPLANE_AT_K4.txt      Group1=C1, Group2=C2, Group3=C3, Group4=C4
AIRPLANE_AT_K5.txt      Group1=C1, Group2=C2, Group3=C3, Group4=C4, Group5=C5

File                    Group_i_size (undirected edges in code order)
AIRPLANE_AT_K3.txt      50, 57, 64
AIRPLANE_AT_K4.txt      11, 42, 45, 73
AIRPLANE_AT_K5.txt      3, 4, 30, 49, 85

Each AT file contains Classes K, Group_i_size (number of undirected
edge rows), and Groupi sections listing unordered connections as
endpoint pairs. Each group size equals exactly the physical edge
count for that code group, and the sum is 171. Reverse arcs are not
separately listed or counted. All nodes are reliable in the
all-terminal edge reliability model.

Parenthetical annotations in the reordered files appear on existing
comment lines, preserving the numeric size assignments and Group
labels. For reproducibility, the original random classifications
were generated by shuffling lexicographically sorted undirected
edges using Python random.Random with seed 20261222 + K, partitioning
by the paper's sizes, then renumbering for code execution.
No edge memberships were changed when converting AT to undirected
records.

6. Validation
-------------
The two-terminal file contains 269 unique ordered arcs. Of the 171
underlying connections, 73 are stored in one direction only and 98
are stored in both directions. Each all-terminal file contains
exactly 171 unique undirected edges, each listed once. The AT files
and their class memberships are unchanged from the preceding version.
All four files share the same underlying topology with 82 vertices,
no self-loops, and one connected component when directions are ignored.
In the 2T directed graph, every node is reachable from the source
and every node can reach the target. Each group has the declared
size, the file groups are in ascending size order, and the 2T node
classes partition the 80 nonterminal nodes. Data-file consistency has
been checked computationally; MODijkstra and MOBST have not been run.
