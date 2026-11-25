/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Computes SHA-256 through the PSA Crypto service of IronSide TE, the first sample that calls a
 * secure service. It checks the FIPS 180-4 "abc" vector with a single-shot psa_hash_compute() and
 * with IRONSIDE_CLIENT_PSA_CRYPTO_MAX_OPERATIONS concurrent multi-part operations. It also checks
 * that IronSide TE refuses one more operation. Before any work, the sample stops on a fault record
 * of the previous boot, as an application behind IronSide TE should.
 */

#include <integration_kit_fault.h>
#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/services/boot_report.h>
#include <ironside_client/psa/crypto.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* SHA-256("abc"), FIPS-180-4. */
static const uint8_t g_expected[32] = {
	0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea, 0x41, 0x41, 0x40,
	0xde, 0x5d, 0xae, 0x22, 0x23, 0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17,
	0x7a, 0x9c, 0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad,
};

static bool single_shot_ok(void)
{
	static uint8_t digest[32];
	size_t digest_len = 0;

	psa_status_t status = psa_hash_compute(PSA_ALG_SHA_256, (const uint8_t *)"abc", 3, digest,
					       sizeof(digest), &digest_len);
	if (status != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_hash_compute failed\r\n");
		return false;
	}
	integration_kit_uart_puts("single-shot digest: ");
	integration_kit_uart_hexdump(digest, digest_len);
	integration_kit_uart_puts("\r\n");
	return digest_len == sizeof(digest) && memcmp(digest, g_expected, sizeof(digest)) == 0;
}

/* IronSide TE supports IRONSIDE_CLIENT_PSA_CRYPTO_MAX_OPERATIONS live operations. The updates are
 * interleaved, so all the operations are live at once.
 */
static bool multipart_concurrent_ok(void)
{
	enum { CONC = IRONSIDE_CLIENT_PSA_CRYPTO_MAX_OPERATIONS };
	psa_hash_operation_t op[CONC];
	static uint8_t digest[32];
	bool ok = true;

	for (int i = 0; i < CONC; i++) {
		op[i] = PSA_HASH_OPERATION_INIT;
		if (psa_hash_setup(&op[i], PSA_ALG_SHA_256) != PSA_SUCCESS) {
			integration_kit_uart_puts("multipart: setup failed\r\n");
			ok = false;
		}
	}

	/* One more setup while all the operations are live must be refused. */
	psa_hash_operation_t extra = PSA_HASH_OPERATION_INIT;
	if (psa_hash_setup(&extra, PSA_ALG_SHA_256) == PSA_SUCCESS) {
		integration_kit_uart_printf("multipart: setup %d of %d unexpectedly succeeded\r\n",
					    CONC + 1, CONC);
		ok = false;
	} else {
		integration_kit_uart_printf("multipart: setup %d of %d rejected\r\n", CONC + 1,
					    CONC);
	}

	for (int i = 0; i < CONC; i++) {
		if (psa_hash_update(&op[i], (const uint8_t *)"a", 1) != PSA_SUCCESS) {
			ok = false;
		}
	}
	for (int i = 0; i < CONC; i++) {
		if (psa_hash_update(&op[i], (const uint8_t *)"bc", 2) != PSA_SUCCESS) {
			ok = false;
		}
	}

	for (int i = 0; i < CONC; i++) {
		size_t digest_len = 0;
		psa_status_t status = psa_hash_finish(&op[i], digest, sizeof(digest), &digest_len);

		integration_kit_uart_puts("multipart digest: ");
		integration_kit_uart_hexdump(digest, digest_len);
		integration_kit_uart_puts("\r\n");

		if (status != PSA_SUCCESS || digest_len != sizeof(digest) ||
		    memcmp(digest, g_expected, sizeof(digest)) != 0) {
			ok = false;
		}
	}

	return ok;
}

int main(void)
{
	struct ironside_boot_report report;
	size_t report_length = 0U;

	integration_kit_uart_init();
	integration_kit_uart_puts("psa_sha256: SHA-256(\"abc\") via UROT PSA service\r\n");

	/* The banner comes first only so that a console capture names the image. A short boot
	 * report length means that this build is newer than the IronSide TE on the device. The
	 * fault record is then never written, and the report holds bytes of this image that the
	 * handler would read as a fault record.
	 */
	if (ironside_boot_report_get(&report, sizeof(report), &report_length) == 0 &&
	    report_length == sizeof(report)) {
		integration_kit_fault_handle(&report.fault);
	}

	(void)psa_crypto_init();

	bool ok = single_shot_ok();
	ok = multipart_concurrent_ok() && ok;

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_sha256") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_sha256"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
