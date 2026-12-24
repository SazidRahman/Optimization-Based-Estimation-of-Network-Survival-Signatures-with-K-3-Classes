BRAZILIAN POWER GRID (BPG): SOURCE DATA
======================================

1. Data source
--------------

The source data are obtained from the EPE Webmap, maintained by
Empresa de Pesquisa Energética (EPE), Brazil. They describe the
geographic locations and attributes of power plants, electrical
substations, and transmission lines of the Brazilian electric grid.

Source: EPE Webmap: Brazilian Electric Grid Data
URL: https://gisepeprd2.epe.gov.br/WebMapEPE/
Date accessed: April 3, 2026


2. Organization and contents
----------------------------

Power Plants and Substations/
    This subfolder contains five GIS datasets in ESRI Shapefile
    format, including the transmission-line layer despite the
    subfolder's name.

    Dataset                                 Geometry   Records
    -----------------------------------------------------------
    Nuclear thermoelectric power plants     Point            2
    Fossil thermoelectric power plants      Point          102
    Hydroelectric power plants              Point          198
    Electrical substations in operation     Point          905
    Transmission lines in operation         Polyline     2,127

    The four point layers contain a total of 1,207 features. They
    represent existing power plants and operating electrical
    substations, respectively. The plant attribute tables contain
    information such as plant names, owners, capacity and operation
    dates, with fuel or river information where applicable. The
    substation attributes include names, concessionaires, operating
    years and voltage information.

    The transmission-line layer contains geographic line geometries
    and associated attributes, including line names, concessionaires,
    voltage levels, lengths and years of operation.

    The record counts above were verified from the shapefile index
    files and active records in the accompanying attribute tables.

Transmission Lines - In Operation.csv
    A separate tabular export of transmission-line information.
    It contains 1,000 data records with the following columns:

      Name
      Owner
      Voltage (kV)
      Length
      Year (COD)

    The CSV contains fewer records than the transmission-line
    shapefile (2,127 features) and should therefore not be treated as
    a complete replacement for the GIS layer. The reason for the
    difference in counts is not established by the supplied files.


3. GIS file formats
-------------------

Each shapefile dataset consists of multiple associated files with
the same base filename. These files should be kept together:

    .shp      Geographic feature geometry
    .shx      Geometry index
    .dbf      Tabular feature attributes
    .prj      Coordinate reference system
    .cpg      Character encoding information
    .sbn/.sbx Spatial index files
    .shp.xml  Dataset metadata

All five layers use the geographic coordinate reference system
SIRGAS 2000, as specified in the accompanying .prj files.

The .DS_Store and __MACOSX entries, if present in the compressed
archive, are macOS metadata and are not required for GIS processing.


4. Relationship to the benchmark instances
-------------------------------------------

The original geographic datasets provide the basis for the Brazilian
Power Grid benchmark network. Power plants and substations represent
nodes, and transmission lines represent network connections.

The benchmark instances use the processed largest connected
component, not the full original GIS dataset. This component contains
951 nodes and 1,399 transmission-line records. The node composition
in the processed component is:

    Nuclear thermoelectric power plants       0
    Fossil thermoelectric power plants       14
    Hydroelectric power plants               40
    Electrical substations                  897
    -------------------------------------------
    Total                                   951

Thus, the original source files contain two nuclear plants, but
neither belongs to the processed largest connected component used in
the reliability experiments. The original counts of 102 fossil plants
and 198 hydroelectric plants refer to the raw GIS layers, not to the
largest connected component.

For the two-terminal reliability instances (BPG_2T_K3), the three
nonempty node types define the unreliable node classes. Sampled
terminal nodes are excluded from these classes. The transmission-line
records are represented by pairs of oppositely directed arcs for the
directed network formulation.

For the all-terminal reliability instance (BPG_AT_K4), the 1,399
transmission-line records are taken as undirected edges and classified
into four voltage-based unreliable edge classes. The original
transmission-line record multiplicities are retained in the benchmark.

The detailed instance construction, sampling procedure, classification
and network representation are explained in ../README_BPG.txt.
The source archive does not include a complete network-construction
script or an intermediate mapping from all GIS features to the
processed graph, so the original record counts and the processed
benchmark counts are documented separately.


5. Citation
-----------

Empresa de Pesquisa Energética (EPE). (2026).
EPE Webmap: Brazilian Electric Grid Data.
https://gisepeprd2.epe.gov.br/WebMapEPE/
Accessed: 2026-04-03.

BibTeX:

@misc{epe_webmap_brazil_grid,
  author       = {{Empresa de Pesquisa Energética (EPE)}},
  title        = {EPE Webmap: Brazilian Electric Grid Data},
  year         = {2026},
  url          = {https://gisepeprd2.epe.gov.br/WebMapEPE/},
  note         = {Accessed: 2026-04-03}
}
