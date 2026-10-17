#-----------------------------------------------------------------------------
#
#  CMake Config
#
#  Osmium Tool Tests - coda
#
#-----------------------------------------------------------------------------

add_test(NAME coda-tests COMMAND bash ${PROJECT_SOURCE_DIR}/test/coda/run-coda-tests.sh $<TARGET_FILE:osmium>)

set_tests_properties(coda-tests PROPERTIES
                     ENVIRONMENT "SRCDIR=${PROJECT_SOURCE_DIR}/test/coda"
                     WORKING_DIRECTORY "${PROJECT_BINARY_DIR}/test/coda"
)

#-----------------------------------------------------------------------------
