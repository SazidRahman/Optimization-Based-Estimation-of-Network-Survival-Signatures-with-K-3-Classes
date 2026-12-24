EUROPEAN SUBSTATION NETWORK (ESN): FOLDER ORGANIZATION
====================================================

This folder contains the European Substation Network (ESN) benchmark
instances, the source and refined datasets, and geographic figures
associated with our paper. The instances are based on the largest
connected component of the supplied PyPSA-Eur network, containing
845 nodes and 1,099 transmission-line records.

1. Folder structure
-------------------

ESN/
|-- ESN_2T_K4 Instances/
|   |-- ESN_2T_K4_r01.txt
|   |-- ESN_2T_K4_r02.txt
|   |-- ...
|   |-- ESN_2T_K4_r20.txt
|   `-- ESN_terminal_samples.csv
|-- ESN_AT_K4/
|   `-- ESN_AT_K4.txt
|-- Source Data/
|   |-- buses_raw.csv
|   |-- lines_raw(1).csv
|   |-- buses_refined.csv
|   |-- lines_refined.csv
|   `-- README_ESN_Source_Data.txt
|-- Figures from the Refined Data/
|   |-- ESN_nodes.png
|   |-- ESN_edges.png
|   `-- plot_ESN.py
`-- README_ESN_Organization.txt


2. Description of folder contents
---------------------------------

ESN_2T_K4 Instances/
    Contains 20 sampled two-terminal reliability instances, each with
    K = 4 unreliable node classes based on geographic regions:
    Western, Central, Eastern, and Southern Europe.

    All instances use the same underlying 845-node network and
    preserve the 1,099 transmission-line records. They differ in
    their sampled source and target nodes. The two terminal nodes
    are reliable and relabeled as 0 and 844 for code execution.
    They are excluded from their respective unreliable node classes,
    leaving exactly 843 unreliable nodes per instance.

    ESN_terminal_samples.csv documents all 20 instances, including
    the original terminal indices and bus IDs, their geographic
    regions, the modified node labels, and the corresponding class
    sizes. The original six instances were supplied by the authors;
    the remaining fourteen were generated with random seed 20261223.
    The random seed for the first six instances is not recorded.

ESN_AT_K4/
    Contains the single all-terminal reliability instance,
    ESN_AT_K4.txt, with K = 4 unreliable edge classes based on the
    recorded transmission-line lengths.

    The four length intervals in kilometres are:
      Class 1: L <= 25
      Class 2: 25 < L <= 50
      Class 3: 50 < L < 75
      Class 4: L >= 75

    Transmission-line records are interpreted as undirected edges
    for the all-terminal reliability setting.

Source Data/
    Contains the two original PyPSA-Eur CSV datasets and their
    corresponding refined CSV datasets. The raw data describe the
    European transmission network; the refined data describe its
    largest connected component as used in the ESN benchmark.

    README_ESN_Source_Data.txt explains the source citation, the
    raw and refined data, largest-component extraction, geographic
    node classification, and length-based edge classification.
    The Apple Numbers workbook is not required and is not included.

    If the raw transmission-line file has been renamed to
    lines_raw.csv, the plotting code also supports that name.

Figures from the Refined Data/
    Contains the two geographic visualizations of the refined
    network and the Python script used to generate them.

    ESN_nodes.png
        The 845 nodes colored by geographic region, with neutral
        transmission-line geometries.

    ESN_edges.png
        The 1,099 transmission-line records colored by the four
        length intervals, with neutral bus markers.

    plot_ESN.py
        Reproduces both figures from the four CSV files in Source
        Data/. Full line geometries are retrieved from the raw
        line data by matching the original line IDs.


3. Regenerating the figures
---------------------------

The plotting script requires Python 3.9+ and Matplotlib 3.6+.
From the main ESN directory, run the following command:

    python "Figures from the Refined Data/plot_ESN.py" --data-dir "Source Data" --output-dir "Figures from the Refined Data"

Both PNG figures will be regenerated in their designated folder.


4. Documentation
----------------

README_ESN_Organization.txt (this file) describes the organization
of the main ESN folder. For detailed information on the data source,
refinement, verified network counts, classifications, and source
reference (Hörsch et al., 2018), see README_ESN_Source_Data.txt
inside Source Data/.
