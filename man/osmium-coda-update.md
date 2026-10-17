
# NAME

osmium-coda-update - update OSM CODA database from OSM change file


# SYNOPSIS

**osmium coda-update** \[*OPTIONS*\] *CODA-DATABASE* *OSM-CHANGE-FILE*


# DESCRIPTION

Updates OSM CODA database with contents from OSM change file. *CODA-DATABASE*
is the name of an existent directory with a CODA database. The change file
must be simplified as with `osmium merge-changes -s`.

This commands reads its input file only once, ie. it can read from STDIN.

Coda databases don't support history data or negative IDs.


# OPTIONS

@MAN_COMMON_OPTIONS@
@MAN_INPUT_OPTIONS@

# DIAGNOSTICS

**osmium coda-update** exits with exit code

0
  ~ if everything went alright,

1
  ~ if there was an error processing the data, or

2
  ~ if there was a problem with the command line arguments.


# EXAMPLES

Update database in directory "db.coda" from changes.osc.gz:

    osmium coda-update db.coda changes.osc.gz


# SEE ALSO

* [**osmium**(1)](osmium.html), [**osmium-coda**(5)](osmium-coda.html), [**osmium-merge-changes**(1)](osmium-merge-changes.html)
* [Osmium website](https://osmcode.org/osmium-tool/)

