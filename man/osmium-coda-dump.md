
# NAME

osmium-coda-dump - dump OSM CODA database to OSM data file


# SYNOPSIS

**osmium coda-dump** \[*OPTIONS*\] *CODA-DATABASE*


# DESCRIPTION

Dump contents of an OSM CODA database into an OSM FILE. *CODA-DATABASE*
is the name of an existing directory containing said database.

Coda databases don't support history data or negative IDs.


# OPTIONS

-t, \--object-type=TYPE
:   Read only objects of given type (*node*, *way*, *relation*).
    By default all types are read. This option can be given multiple times.

@MAN_COMMON_OPTIONS@
@MAN_OUTPUT_OPTIONS@

# DIAGNOSTICS

**osmium coda-dump** exits with exit code

0
  ~ if everything went alright,

1
  ~ if there was an error processing the data, or

2
  ~ if there was a problem with the command line arguments.


# EXAMPLES

Dump database in directory "db.coda" to export.osm.pbf:

    osmium coda-dump -o export.osm.pbf db.coda


# SEE ALSO

* [**osmium**(1)](osmium.html), [**osmium-coda**(5)](osmium-coda.html)
* [Osmium website](https://osmcode.org/osmium-tool/)

