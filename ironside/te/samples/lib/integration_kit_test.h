/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Console markers by which the test runner judges a sample. A passing test prints the success
 * marker and then the finished marker as its last line. The _LINE forms end in CRLF for direct
 * UART output, and the runner searches the console for the bare tokens.
 */

#ifndef INTEGRATION_KIT_SAMPLES_LIB_INTEGRATION_KIT_TEST_H_
#define INTEGRATION_KIT_SAMPLES_LIB_INTEGRATION_KIT_TEST_H_

/** Marker that all checks of the test passed. */
#define INTEGRATION_KIT_TEST_SUCCESS_TOKEN              "INTEGRATION_KIT_TEST_SUCCESS"
/** Marker that the test detected a failure. The runner then reports the failure without waiting
 *  for a timeout.
 */
#define INTEGRATION_KIT_TEST_FAIL_TOKEN                 "INTEGRATION_KIT_TEST_FAIL"
/** Marker that the test is done. The runner stops reading the console when it sees the marker. */
#define INTEGRATION_KIT_TEST_FINISHED_TOKEN             "INTEGRATION_KIT_TEST_FINISHED"
/** Marker printed right before an access that must raise a secure fault. It shows that the
 *  right image ran and reached the access. If the access does not fault, the test prints the
 *  failure marker.
 */
#define INTEGRATION_KIT_TEST_FAULT_EXPECTED_TOKEN       "INTEGRATION_KIT_TEST_FAULT_EXPECTED"
/** Marker printed right before the application parks, for a test that a debugger judges. The
 *  state to inspect is then quiescent and safe to read over SWD.
 */
#define INTEGRATION_KIT_TEST_READY_FOR_INSPECTION_TOKEN "INTEGRATION_KIT_TEST_READY_FOR_INSPECTION"

/**
 * @brief Success marker line of a test.
 *
 * @param name Name of the sample, a string literal. Must match the directory name of the sample.
 */
#define INTEGRATION_KIT_TEST_SUCCESS_LINE(name)  INTEGRATION_KIT_TEST_SUCCESS_TOKEN " " name "\r\n"
/** Failure marker line of a test. */
#define INTEGRATION_KIT_TEST_FAIL_LINE           INTEGRATION_KIT_TEST_FAIL_TOKEN "\r\n"
/**
 * @brief Finished marker line of a test, which must be the last line the test prints.
 *
 * @param name Name of the sample, a string literal. Must match the directory name of the sample.
 */
#define INTEGRATION_KIT_TEST_FINISHED_LINE(name) INTEGRATION_KIT_TEST_FINISHED_TOKEN " " name "\r\n"
/**
 * @brief Expected fault marker line of a test.
 *
 * @param name Name of the sample, a string literal. Must match the directory name of the sample.
 */
#define INTEGRATION_KIT_TEST_FAULT_EXPECTED_LINE(name) \
	INTEGRATION_KIT_TEST_FAULT_EXPECTED_TOKEN " " name "\r\n"
/**
 * @brief Ready-for-inspection marker line of a test.
 *
 * @param name Name of the sample, a string literal. Must match the directory name of the sample.
 */
#define INTEGRATION_KIT_TEST_READY_FOR_INSPECTION_LINE(name) \
	INTEGRATION_KIT_TEST_READY_FOR_INSPECTION_TOKEN " " name "\r\n"

#endif /* INTEGRATION_KIT_SAMPLES_LIB_INTEGRATION_KIT_TEST_H_ */
