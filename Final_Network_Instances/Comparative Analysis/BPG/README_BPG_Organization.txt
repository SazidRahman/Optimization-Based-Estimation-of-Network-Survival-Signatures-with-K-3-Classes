BRAZILIAN POWER GRID (BPG): FOLDER ORGANIZATION
==============================================

This folder contains the Brazilian Power Grid (BPG) benchmark instances,
computational results, source data, and network figures associated with
our paper. All benchmark instances are based on the same largest
connected network, consisting of 951 nodes and 1,399 transmission-line
records.

1. Folder structure
-------------------

BPG/
|-- BPG_2T_K3 Instances/
|   |-- BPG_2T_K3_r01.txt
|   |-- BPG_2T_K3_r02.txt
|   |-- ...
|   |-- BPG_2T_K3_r20.txt
|   |-- BPG_terminal_samples.csv
|   `-- BPG_2T_Survival_Signature_Rates.csv
|-- BPG_AT_K4/
|   `-- BPG_AT_K4.txt
|-- Source Data/
|   |-- Power Plants and Substations/
|   |-- Transmission Lines - In Operation.csv
|   `-- README_BPG_Source_Data.txt
|-- Figures of Largest Connected Network/
|   |-- Brazilian_grid_nodes.png
|   `-- Brazilian_grid_edges.png
|-- README_BPG.txt
`-- README_BPG_Organization.txt


2. Description of folder contents
---------------------------------

BPG_2T_K3 Instances/
    Contains the 20 sampled two-terminal reliability instances, with
    three unreliable node classes (K = 3). Each instance uses the same
    underlying network but a different sampled source-terminal and
    target-terminal pair. The two selected terminal nodes are reliable
    and excluded from their respective unreliable node classes.

    BPG_terminal_samples.csv records the original terminal IDs, their
    types, the terminal labels used by the code, the resulting three
    class sizes, and the label changes for each sampled instance.

    BPG_2T_Survival_Signature_Rates.csv contains the numerical results
    for MODijkstra, Blocks, and RSFE-MON across the 20 sampled instances.
    Its final two rows report the mean and sample standard deviation
    for each method (n = 20).

BPG_AT_K4/
    Contains the single all-terminal reliability instance,
    BPG_AT_K4.txt, with four unreliable edge classes (K = 4).
    The transmission-line records are classified according to their
    voltage ranges and are represented as undirected edges.

Source Data/
    Contains the original GIS data and tabular transmission-line data
    obtained from the EPE Webmap for the Brazilian electric grid.
    README_BPG_Source_Data.txt explains the source datasets, file
    formats, original record counts, and reference to the data source.

Figures of Largest Connected Network/
    Contains two visual representations of the largest connected
    network used in the paper:

    Brazilian_grid_nodes.png - Figure 5e in our paper (network nodes).
    Brazilian_grid_edges.png - Figure 5f in our paper (network edges).


3. Documentation
----------------

README_BPG.txt documents the construction and classification of the
benchmark instances, terminal sampling, node relabeling, and the
directed and undirected representations used for two-terminal and
all-terminal reliability, respectively.

README_BPG_Organization.txt (this file) describes the overall
organization of the BPG folder.

README_BPG_Source_Data.txt, located in Source Data/, documents the
original EPE datasets and distinguishes their counts from those of
the processed benchmark network.
