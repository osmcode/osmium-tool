
# NAME

osmium-coda - OSM CODA database

# DESCRIPTION

Osmium supports storing OSM data in a OSM CODA database. The database consists
of many files in one directory, usually with a `.coda` suffix. It is based
on a key-value database such as LevelDB, RocksDB or LMDB.

# COMMANDS

Osmium has several commands to work with the databases. See the individual
man pages for details.

**coda-create**
:   Create the database from an OSM data file.

**coda-dump**
:   Dump contents of the database to an OSM data file.

**coda-index**
:   Query indexes in the database.

**coda-info**
:   Show properties of a database.

**coda-query**
:   Query database by node, way, and/or relation IDs and write the results
    to an OSM data file

**coda-update**
:   Update the database from a change file.

# PROPERTIES

`base_lib`:
:   The base library the database is using.

`changed_at`:
:   The timestamp for when the database was last changed.

`created_at`:
:   The timestamp for when the database was first created.

`format_version`:
:   The version of the database format. Currently always "0".

`libosmium_version`:
:   The version of the libosmium library this database was created with.


# SEE ALSO

* [**osmium**(1)](osmium.html), [**osmium-coda-create**(1)](osmium-coda-create.html), [**osmium-coda-dump**(1)](osmium-coda-dump.html), [**osmium-coda-index**(1)](osmium-coda-index.html), [**osmium-coda-info**(1)](osmium-coda-info.html), [**osmium-coda-query**(1)](osmium-coda-query.html), [**osmium-coda-update**(1)](osmium-coda-update.html)
* [Osmium website](https://osmcode.org/osmium-tool/)

