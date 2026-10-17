
# NAME

osmium-coda-create - create OSM CODA database from OSM data file


# SYNOPSIS

**osmium coda-create** \[*OPTIONS*\] *CODA-DATABASE* *OSM-FILE*


# DESCRIPTION

Create OSM CODA database with contents from OSM data file. *CODA-DATABASE*
is the name of a non-existent directory, it will be created automatically.
Using the suffix ".coda" is recommended, but not required.

This commands reads its input file only once, ie. it can read from STDIN.

Coda databases don't support history data or negative IDs.


# OPTIONS

-i, \--with-indexs
:   Add nodes-to-parent-ways and objects-to-parent-relations indexes.

@MAN_COMMON_OPTIONS@
@MAN_INPUT_OPTIONS@

# DIAGNOSTICS

**osmium coda-create** exits with exit code

0
  ~ if everything went alright,

1
  ~ if there was an error processing the data, or

2
  ~ if there was a problem with the command line arguments.


# EXAMPLES

Create database in directory "db.coda" from planet.osm.pbf:

    osmium coda-create db.coda planet.osm.pbf


# SEE ALSO

* [**osmium**(1)](osmium.html), [**osmium-coda**(5)](osmium-coda.html)
* [Osmium website](https://osmcode.org/osmium-tool/)

