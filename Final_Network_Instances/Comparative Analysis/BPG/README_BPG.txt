BRAZILIAN POWER GRID (BPG): TEST INSTANCES
=========================================
Source: Brazilian_Grid_Largest_Component.txt (user-supplied file).
Source SHA-256: 4a65ae8df14aafd312239b3647846673de283b82557a94a134819fedbc4feabf

1. Common network
-----------------
All instances use the same largest connected component: 951 nodes
and 1,399 transmission-line records. The three nonempty node classes
are 14 fossil thermoelectric plants, 40 hydroelectric plants, and
897 electrical substations. There are no nuclear plant nodes in the
processed component.

Exactly as requested, every one of the 1,399 original transmission-line
records is preserved, including repeated and reverse endpoint pairs.
These records are not consolidated; physical line identities were
not available for independently verifying parallel circuits.

2. Two-terminal instances (MODijkstra)
--------------------------------------
BPG_2T_K3_r01.txt through BPG_2T_K3_r20.txt use the same topology.
Two distinct original IDs are drawn uniformly at random per instance
using Python random.Random(20261223). Repeated unordered terminal pairs
are rejected, but an original node may occur in more than one instance.

For the code convention, original source s is assigned label 0 and
original target t is assigned label 950. Relabeling is by swaps:
first swap labels of s and original node 0; then swap the current
label of t with the label 950 wherever it occurs. Other labels are
unchanged. Apply this bijection to all node groups and all arc rows.
The CSV manifest lists both original terminal IDs and all modified
labels, so the original graph can be reconstructed.

The selected terminal nodes are assumed reliable and excluded from
the three unreliable node groups. All 949 nonterminal nodes are
classified by their original node types:

  Group1: fossil thermoelectric plants (14 before terminal removal)
  Group2: hydroelectric plants (40 before terminal removal)
  Group3: electrical substations (897 before terminal removal)

Group_i_size values vary with the types of the selected terminals
and always sum to 949. The three classes are in increasing size order.

To match the directed-arc MODijkstra input convention, interpret
each transmission-line record as an undirected physical connection
and output both (u,v) and (v,u). Thus every file has 2*1399 = 2798
arc rows. All multiplicities of the original records are retained;
if multiple physical records share endpoints, their resulting arc
rows also share endpoints. No original line is discarded. All lines
are assumed reliable for the node reliability problem.

3. All-terminal instance (MOBST)
--------------------------------
BPG_AT_K4.txt retains the 951 original node labels and contains
exactly 1399 undirected transmission-line rows, without duplication
for direction. Nodes are reliable; voltage determines the four
unreliable edge classes already present in the source data:

Data group  Original voltage group      Voltage interval     Size
Group1      Group1                       0--200 kV           2
Group2      Group4                       601--800 kV         5
Group3      Group3                       401--600 kV         416
Group4      Group2                       201--400 kV         976
                                                         -----
                                                         1399

As in the previous network files, groups are renumbered in ascending
class size for code execution. Every original row retains its
original voltage classification, endpoint labels, orientation as
written, and multiplicity; only the ordering of voltage groups
changes. Each pair is interpreted as an undirected connection.

4. Validation
-------------
- All 20 2T files have 951 nodes, three nonempty node groups totaling
  949 nonterminal nodes, source 0 and target 950, and 2798 arc rows.
- Every original line record is represented twice in 2T and exactly
  once in AT, including repeated endpoint pairs.
- Every 2T graph is strongly connected because all physical
  connections are bidirected and the source component is connected.
- AT has 1399 rows and group sizes 2, 5, 416, 976.
- File group sizes and complete original-record multiplicities were
  verified by re-reading generated files.
- Actual MODijkstra and MOBST implementations were not run. If either
  implementation silently collapses parallel entries with identical
  endpoint labels, its internal edge count may differ from these
  files; use a multigraph or edge IDs if independent line identity
  is required in the algorithm.
