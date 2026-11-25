/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Draws random bytes with psa_generate_random() from the CTR-DRBG of IronSide TE, which the CRACEN
 * TRNG seeds. Random output has no fixed vector, so the sample applies checks that a stuck or
 * zeroed generator fails. Two draws must succeed, hold more than one byte value and differ.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/psa/crypto.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static bool all_same(const uint8_t *data, size_t len)
{
	for (size_t i = 1; i < len; i++) {
		if (data[i] != data[0]) {
			return false;
		}
	}
	return true;
}

int main(void)
{
	static uint8_t a[32];
	static uint8_t b[32];
	static uint8_t odd[7];

	integration_kit_uart_init();
	integration_kit_uart_puts(
		"psa_random: random bytes via UROT PSA service (CRACEN CTR-DRBG)\r\n");

	(void)psa_crypto_init();

	bool ok = true;

	memset(a, 0, sizeof(a));
	memset(b, 0, sizeof(b));
	if (psa_generate_random(a, sizeof(a)) != PSA_SUCCESS ||
	    psa_generate_random(b, sizeof(b)) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_generate_random failed\r\n");
		ok = false;
	}

	integration_kit_uart_puts("draw 1: ");
	integration_kit_uart_hexdump(a, sizeof(a));
	integration_kit_uart_puts("\r\n");
	integration_kit_uart_puts("draw 2: ");
	integration_kit_uart_hexdump(b, sizeof(b));
	integration_kit_uart_puts("\r\n");

	if (all_same(a, sizeof(a)) || all_same(b, sizeof(b))) {
		integration_kit_uart_puts("FAIL: a draw was a single repeated byte\r\n");
		ok = false;
	}
	if (memcmp(a, b, sizeof(a)) == 0) {
		integration_kit_uart_puts("FAIL: two draws were identical\r\n");
		ok = false;
	}

	/* A short, odd-length draw must also succeed and change its buffer. */
	memset(odd, 0xAA, sizeof(odd));
	if (psa_generate_random(odd, sizeof(odd)) != PSA_SUCCESS || all_same(odd, sizeof(odd))) {
		integration_kit_uart_puts("FAIL: short draw\r\n");
		ok = false;
	}

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_random") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_random"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
