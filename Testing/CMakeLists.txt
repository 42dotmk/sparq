find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

# Every public header must compile on its own. One generated file per header proves it.
set(SPARQ_HEADER_CHECKS "")
foreach(HEADER IN LISTS SPARQ_PUBLIC_HEADERS)
    string(MAKE_C_IDENTIFIER "${HEADER}" HEADER_CHECK_NAME)
    set(HEADER_CHECK "${CMAKE_CURRENT_BINARY_DIR}/headerChecks/${HEADER_CHECK_NAME}.cpp")
    file(CONFIGURE OUTPUT "${HEADER_CHECK}" CONTENT "#include <sparq/${HEADER}>\n")
    list(APPEND SPARQ_HEADER_CHECKS "${HEADER_CHECK}")
endforeach()

add_executable(sparq-tests
    Tests/ByteBufferTests.cpp
    Tests/PwmOutputTests.cpp
    Tests/ResultTests.cpp
    ${SPARQ_HEADER_CHECKS}
)
target_link_libraries(sparq-tests PRIVATE sparq::sparq GTest::gmock_main)
gtest_discover_tests(sparq-tests)
