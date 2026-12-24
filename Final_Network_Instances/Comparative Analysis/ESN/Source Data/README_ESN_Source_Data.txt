EUROPEAN SUBSTATION NETWORK (ESN): SOURCE DATA AND REFINEMENT
==========================================================

1. Data source
--------------

The European Substation Network (ESN) benchmark is derived from
PyPSA-Eur, the open optimisation model of the European transmission
system introduced by Hörsch et al. (2018). The source publication
describes the underlying European transmission-network model.

The raw CSV files supplied for this benchmark contain 5,848 bus
records and 7,320 transmission-line records. These are the counts of
the supplied data files, not necessarily the counts of the original
2018 release described in the source article. The exact data release
or download version is not specified in the supplied materials.

2. Source and refined files
--------------------------

buses_raw.csv
    Original bus records. The bus_id field uniquely identifies each
    bus. Other fields include voltage, AC/DC indicator, facility
    symbol, construction status, longitude (x), latitude (y),
    country code, and geographic POINT geometry.

lines_raw(1).csv
    Original transmission-line records. Each record has a unique
    line_id, the two endpoint bus IDs (bus0 and bus1), voltage,
    number of circuits, length, underground and construction
    indicators, and geographic LINESTRING geometry.

    Length is expressed in metres in the supplied files. The plotting
    code converts it to kilometres for classification. The voltage
    attribute is in kV.

    The raw LINESTRING field is enclosed in single quotes and contains
    multiple comma-separated coordinates. Consequently, a conventional
    CSV parser using double quotes as its quote character may fail.
    The plotting code reads the eight fields preceding geometry and
    preserves the remainder as the complete WKT polyline.

buses_refined.csv
    Contains the 845 buses belonging to the largest connected
    component, with two additional classification fields: group and
    region. The original bus IDs and coordinates are retained.

lines_refined.csv
    Contains the 1,099 transmission-line records in the largest
    connected component. The original line IDs, endpoint bus IDs,
    recorded lengths, and other nongeometry attributes are retained.
    The file includes voltage_group and length_group fields.

    The geometry field of each refined line record contains only the
    beginning of its original LINESTRING. It is therefore not a valid
    complete line geometry. Full geographic polylines for plotting
    are recovered from the raw line file by matching line_id.

buses_refined.numbers
    An Apple Numbers workbook supplied alongside the refined CSV.
    This workbook is not necessary for plotting; buses_refined.csv
    is used as the authoritative numerical input by the script.

The original voltage-classified reference figures, Two-Terminal_Eur.png
and All_Terminal_EUR.png, illustrate the network visualization style.
The new figures instead use the geographic node classes and the four
line-length classes defined for the ESN benchmark.

3. Refinement to the largest connected component
------------------------------------------------

The bus records define graph vertices, and the endpoint pairs (bus0,
bus1) define the graph connections. Treating the transmission-line
records as undirected connections, the largest connected component is
identified in the raw network. All buses belonging to that component
and all line records whose endpoints both belong to that component
are retained.

The refined data were checked against the supplied raw data:

    Quantity                                  Raw       Refined
    -------------------------------------------------------------
    Bus records                              5,848           845
    Transmission-line records                7,320         1,099
    Undirected connected components            263             1

The 845 refined bus IDs and 1,099 refined line IDs are exactly those
of the largest connected component in the supplied raw network.
All selected buses and line records have a voltage of 220 kV.

There are 988 distinct unordered endpoint pairs in the refined line
file, but 1,099 unique transmission-line IDs. Multiple records may
share the same pair of endpoints. The benchmark retains all 1,099
line records, without consolidating them into a simple graph or
duplicating them for direction in the figures. The circuits attribute
does not create additional records.

4. Geographic node classification
---------------------------------

The ESN nodes are divided into four geographic groups as recorded in
buses_refined.csv. The classifications are taken directly from the
refined file rather than reassigning them using new regional criteria.

    Group    Region             Node count
    --------------------------------------
    Group1   Western Europe            19
    Group2   Central Europe           534
    Group3   Eastern Europe            29
    Group4   Southern Europe          263
    --------------------------------------
    Total                             845

The country codes observed in each refined group are:

    Western Europe:  BE, FR, LU
    Central Europe:  AT, CH, CZ, DE, HU, PL, SK
    Eastern Europe:  UA
    Southern Europe: AL, BA, HR, IT, ME, MK, RS, SI

The geographic division is specific to the supplied benchmark file.
The group numbers above are the original data labels and are not
reordered by the plotting script.

5. Transmission-line length classification
------------------------------------------

For the all-terminal reliability setting, transmission lines are
classified using recorded lengths (not voltages, and not straight-line
distances calculated from bus coordinates). Let L denote the length
of a transmission-line record in kilometres.

    Class    Length interval               Number of line records
    --------------------------------------------------------------
      1      L <= 25 km                                       642
      2      25 km < L <= 50 km                               267
      3      50 km < L < 75 km                                105
      4      L >= 75 km                                        85
    --------------------------------------------------------------
    Total                                                   1,099

The endpoint convention assigns exactly 25 km to Class 1, exactly
50 km to Class 2, and exactly 75 km to Class 4. No line in the supplied
refined data has length exactly equal to any of these thresholds.

The existing length_group field in lines_refined.csv contains five
groups. The first three groups have 642, 267 and 105 records.
The fourth contains 56 records with lengths between 75 and 100 km,
and the fifth contains 29 records longer than 100 km. Therefore,
the desired four-class representation combines the existing Group4
and Group5 into Class 4, with 56 + 29 = 85 line records.

The plotting code computes the requested four length categories from
the original numeric length field, rather than relying on the
five-group labels. It does not modify any source or refined CSV files.

6. Regenerating the figures
---------------------------

The accompanying Python script, plot_ESN.py, generates two
publication-quality PNG images:

    ESN_nodes.png
        Geographic node classification. All 845 buses are colored
        by their four geographic regions and the 1,099 transmission
        line geometries are drawn in neutral gray.

    ESN_edges.png
        Line-length classification. All 1,099 transmission-line
        records are colored by their four length classes and the
        845 buses are drawn as small neutral markers.

Both figures use geographic longitude and latitude axes with matching
extents and equal degree scales. The blue background follows the
appearance of the supplied reference figures; it is a plain
background, not an external geographic basemap or a map-tile layer.
The script draws the full original line polylines, not straight
segments between bus coordinates. Overlapping line records may
visually coincide, but none are removed from the plotting data.

Requirements:
    Python 3.9 or later
    Matplotlib 3.6 or later

Install the required plotting library if necessary:

    python -m pip install "matplotlib>=3.6"

Place the script outside or alongside the source data folder and run:

    python plot_ESN.py --data-dir "Source Data" --output-dir "Figures"

If all four required CSV files are in the current directory, run:

    python plot_ESN.py

The script accepts either lines_raw(1).csv or lines_raw.csv as the
raw transmission-line filename. Alternatively, use --raw-lines
to specify the raw line file explicitly. The Apple Numbers workbook
is not required. No internet connection or GIS-specific library is
needed for generating the figures.

The script verifies the refined component against the raw records,
checks the number of nodes and line records, and reports the class
counts before generating both figures. It was tested using the
supplied CSV files.

7. Reference
------------

J. Hörsch, F. Hofmann, D. Schlachtberger, and T. Brown,
"PyPSA-Eur: An open optimisation model of the European transmission
system," Energy Strategy Reviews, vol. 22, pp. 207-215, 2018.
DOI: https://doi.org/10.1016/j.esr.2018.08.012

BibTeX:

@article{HORSCH2018207,
  title = {PyPSA-Eur: An open optimisation model of the European transmission system},
  journal = {Energy Strategy Reviews},
  volume = {22},
  pages = {207-215},
  year = {2018},
  issn = {2211-467X},
  doi = {https://doi.org/10.1016/j.esr.2018.08.012},
  url = {https://www.sciencedirect.com/science/article/pii/S2211467X18300804},
  author = {Jonas Hörsch and Fabian Hofmann and David Schlachtberger and Tom Brown},
  keywords = {Electricity system model, Renewable power generation, Transmission network, Power plant dataset}
}
