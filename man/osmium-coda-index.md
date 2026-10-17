
# NAME

osmium-coda-index - query OSM CODA database index


# SYNOPSIS

**osmium coda-index** \[*OPTIONS*\] *CODA-DATABASE* *INDEX* *ID*\
**osmium coda-index** \[*OPTIONS*\] *CODA-DATABASE* *INDEX* \--dump


# DESCRIPTION

Query or dump index of an OSM CODA database. *CODA-DATABASE* is the name of an
existing directory containing said database. *INDEX* is the name of the
index. The following indexes are available:

* `locations`: for getting node locations
* `n2w`: for finding all ways that are parents of a node
* `n2r`: for finding all relations that are parents of a node
* `w2r`: for finding all relations that are parents of a way
* `r2r`: for finding all relations that are parents of a relation

With `--dump` the complete index is written to standard output ordered by id.
Each line contains one entry, first the node/child id, then a space character,
then the data for that id.

For the `locations` index the data is a location, written out as the longitude,
a comma, then latitude. For the other indexes the data is a comma-separated
list of parent ids.

It is not an error if no data was found.

Coda databases don't support history data or negative IDs.

# OPTIONS

-d, \--dump
:   Dump database to standard output instead of querying it.

@MAN_COMMON_OPTIONS@

# DIAGNOSTICS

**osmium coda-index** exits with exit code

0
  ~ if everything went alright,

1
  ~ if there was an error processing the data, or

2
  ~ if there was a problem with the command line arguments.


# EXAMPLES

Query database in directory "db.coda". Look for node 17 in locations index:

    osmium coda-index db.coda locations 17

Find all ways that contain node 42

    osmium coda-index db.coda n2w 42

Dump contents of the relation-to-relation index:

    osmium coda-index db.coda r2r --dump


# SEE ALSO

* [**osmium**(1)](osmium.html), [**osmium-coda**(5)](osmium-coda.html)
* [Osmium website](https://osmcode.org/osmium-tool/)

