#!/usr/bin/bash

set -euo pipefail

set -x

OSMIUM="$1"
TESTDB="testdb.coda"

echo "Start run-coda-tests.sh"

# ----------------------------------------------------------------------------

echo "===== TEST: Create and dump database"

rm -fr "$TESTDB"
${OSMIUM} coda-create -v "$TESTDB" "${SRCDIR}/input-data.osm.opl"
${OSMIUM} coda-dump -v --overwrite -o output-data.osm "$TESTDB"

${OSMIUM} diff -c "${SRCDIR}/output-data-ref.osm" output-data.osm

# ----------------------------------------------------------------------------

echo "===== TEST: Create, update and dump database"

rm -fr "$TESTDB"
${OSMIUM} coda-create -v "$TESTDB" "${SRCDIR}/input-data.osm.opl"
${OSMIUM} coda-update -v "$TESTDB" "${SRCDIR}/input-change.osc"
${OSMIUM} coda-dump -v --overwrite -o output-data.osm "$TESTDB"

${OSMIUM} diff -c "${SRCDIR}/output-changed-data-ref.osm" output-data.osm

# ----------------------------------------------------------------------------

echo "===== TEST: Create and query database"

rm -fr "$TESTDB"
${OSMIUM} coda-create -v "$TESTDB" "${SRCDIR}/input-data.osm.opl"
${OSMIUM} coda-query -v --overwrite -fopl,add_metadata=false -o output-data.n11.opl "$TESTDB" n11
${OSMIUM} coda-query -v --overwrite -fopl,add_metadata=false -o output-data.w20.opl "$TESTDB" w20
${OSMIUM} coda-query -v --overwrite -fopl,add_metadata=false -o output-data.w20r.opl -r "$TESTDB" w20
${OSMIUM} coda-query -v --overwrite -fopl,add_metadata=false -o output-data.r30.opl "$TESTDB" r30
${OSMIUM} coda-query -v --overwrite -fopl,add_metadata=false -o output-data.r30r.opl -r "$TESTDB" r30

diff "$SRCDIR/output-data-ref.n11.opl" output-data.n11.opl
diff "$SRCDIR/output-data-ref.w20.opl" output-data.w20.opl
diff "$SRCDIR/output-data-ref.w20r.opl" output-data.w20r.opl
diff "$SRCDIR/output-data-ref.r30.opl" output-data.r30.opl
diff "$SRCDIR/output-data-ref.r30r.opl" output-data.r30r.opl

# ----------------------------------------------------------------------------

echo "Done run-coda-tests.sh"

