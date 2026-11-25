/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Imports a secp384r1 key pair, exports its public key, signs a message with ECDSA-SHA-384 and
 * verifies the signature, as the psa_import_ecc sample does on secp256r1. The key is volatile and
 * is gone after a reset. ECDSA is randomized and has no fixed signature vector, so the sample
 * checks the round trip and checks that a tampered message fails verification.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/psa/crypto.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* secp384r1 private scalar, big-endian, from RFC 6979 A.2.6. */
static const uint8_t g_priv[48] = {
	0x6B, 0x9D, 0x3D, 0xAD, 0x2E, 0x1B, 0x8C, 0x1C, 0x05, 0xB1, 0x98, 0x75,
	0xB6, 0x65, 0x9F, 0x4D, 0xE2, 0x3C, 0x3B, 0x66, 0x7B, 0xF2, 0x97, 0xBA,
	0x9A, 0xA4, 0x77, 0x40, 0x78, 0x71, 0x37, 0xD8, 0x96, 0xD5, 0x72, 0x4E,
	0x4C, 0x70, 0xA8, 0x25, 0xF8, 0x72, 0xC9, 0xEA, 0x60, 0xD2, 0xED, 0xF5,
};
static const char g_msg[] = "IronSide TE psa_ecdsa_p384";

static bool import_sign_verify_ok(void)
{
	/* P-384 ECDSA signature r||s, 48 + 48 bytes. */
	static uint8_t sig[96];
	/* Public key as an uncompressed SEC1 point 0x04||X||Y, 1 + 48 + 48 bytes. */
	static uint8_t pub[97];
	size_t sig_len = 0;
	size_t pub_len = 0;
	psa_key_id_t key = 0;
	bool ok = true;
	const psa_algorithm_t alg = PSA_ALG_ECDSA(PSA_ALG_SHA_384);
	const size_t msg_len = sizeof(g_msg) - 1;

	psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
	psa_set_key_bits(&attr, 384);
	psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE | PSA_KEY_USAGE_VERIFY_MESSAGE);
	psa_set_key_algorithm(&attr, alg);
	psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_VOLATILE);

	if (psa_import_key(&attr, g_priv, sizeof(g_priv), &key) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_import_key (ECC P384) failed\r\n");
		return false;
	}

	/* Only public key material may leave IronSide TE. */
	if (psa_export_public_key(key, pub, sizeof(pub), &pub_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_export_public_key failed\r\n");
		ok = false;
	} else {
		integration_kit_uart_puts("public key: ");
		integration_kit_uart_hexdump(pub, pub_len);
		integration_kit_uart_puts("\r\n");
	}

	if (psa_sign_message(key, alg, (const uint8_t *)g_msg, msg_len, sig, sizeof(sig),
			     &sig_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_sign_message failed\r\n");
		ok = false;
	} else {
		integration_kit_uart_puts("signature: ");
		integration_kit_uart_hexdump(sig, sig_len);
		integration_kit_uart_puts("\r\n");
	}

	if (psa_verify_message(key, alg, (const uint8_t *)g_msg, msg_len, sig, sig_len) !=
	    PSA_SUCCESS) {
		integration_kit_uart_puts("psa_verify_message (genuine) failed\r\n");
		ok = false;
	} else {
		integration_kit_uart_puts("verify genuine: ok\r\n");
	}

	if (psa_verify_message(key, alg, (const uint8_t *)"tampered", 8, sig, sig_len) ==
	    PSA_SUCCESS) {
		integration_kit_uart_puts("psa_verify_message (tampered) wrongly succeeded\r\n");
		ok = false;
	} else {
		integration_kit_uart_puts("verify tampered: rejected\r\n");
	}

	if (psa_destroy_key(key) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_destroy_key failed\r\n");
		ok = false;
	}

	return ok;
}

int main(void)
{
	integration_kit_uart_init();
	integration_kit_uart_puts(
		"psa_ecdsa_p384: import secp384r1 + ECDSA-SHA-384 sign/verify via UROT PSA service\r\n");

	(void)psa_crypto_init();

	bool ok = import_sign_verify_ok();

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_ecdsa_p384") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_ecdsa_p384"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
