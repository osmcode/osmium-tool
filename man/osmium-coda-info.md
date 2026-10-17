
# NAME

osmium-coda-info - show OSM CODA database properties


# SYNOPSIS

**osmium coda-info** \[*OPTIONS*\] *CODA-DATABASE*


# DESCRIPTION

Show database properties of the given database.

# OPTIONS

@MAN_COMMON_OPTIONS@

# DIAGNOSTICS

**osmium coda-info** exits with exit code

0
  ~ if everything went alright,

1
  ~ if there was an error processing the data, or

2
  ~ if there was a problem with the command line arguments.


# EXAMPLES

Show properties of database in directory "db.coda":

    osmium coda-info db.coda


# SEE ALSO

* [**osmium**(1)](osmium.html), [**osmium-coda**(5)](osmium-coda.html)
* [Osmium website](https://osmcode.org/osmium-tool/)

