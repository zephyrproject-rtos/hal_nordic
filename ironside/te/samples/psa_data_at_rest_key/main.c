/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Creates a persistent application encryption key in the UROT storage and protects a record with it
 * in AES-256-GCM. IronSide TE stores the key encrypted, so a readout of the non-volatile memory
 * yields only ciphertext, and the key never leaves IronSide TE. A persistent key suits a key whose
 * value must be preserved, such as one shared with a backend. A key derived from the MEXT, as in
 * the psa_mext sample, suits a device-unique secret whose value does not matter. The sample checks
 * the round trip and checks that a flipped ciphertext byte fails authentication.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/psa/crypto.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* PSA user key ID outside the range 228 to 239 that IronSide DFU reserves. Each persistent-key
 * sample uses its own ID, so the samples can share a device.
 */
#define USER_KEY_ID ((psa_key_id_t)48)

/* Fixed AES-256 key material that stands in for a value that must match elsewhere, such as one
 * from a backend handshake or a provisioning step.
 */
static const uint8_t g_key[32] = {
	0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a,
	0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75,
	0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
};

static const uint8_t g_record[32] = {
	'a', 'p', 'p', ' ', 'd', 'a', 't', 'a', '-', 'a', 't', '-', 'r', 'e', 's', 't',
	' ', 'r', 'e', 'c', 'o', 'r', 'd', ' ', 'n', 'u', 'm', 'b', 'e', 'r', '0', '1',
};

/* Associated data, authenticated but not encrypted, such as a record ID. */
static const uint8_t g_aad[8] = { 'r', 'e', 'c', 'o', 'r', 'd', '0', '1' };

/* A fixed nonce suits this single round trip only. A real store needs a unique nonce for every
 * encryption under the key, such as a counter or a random 96-bit value. Reusing a key and nonce
 * pair breaks GCM.
 */
static const uint8_t g_nonce[12] = {
	0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b,
};

static bool provision(psa_key_id_t kid)
{
	psa_key_id_t out_id = 0;
	psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
	psa_set_key_bits(&attr, 256);
	psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
	psa_set_key_algorithm(&attr, PSA_ALG_GCM);
	psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_PERSISTENT);
	psa_set_key_id(&attr, kid);

	return psa_import_key(&attr, g_key, sizeof(g_key), &out_id) == PSA_SUCCESS;
}

/* A key that an earlier boot or an interrupted run left at the ID is used as it is. */
static bool ensure_key(psa_key_id_t kid)
{
	psa_key_attributes_t existing = PSA_KEY_ATTRIBUTES_INIT;

	if (psa_get_key_attributes(kid, &existing) == PSA_SUCCESS) {
		integration_kit_uart_puts(
			"persistent key already provisioned, using by id (persisted)\r\n");
		return true;
	}

	integration_kit_uart_puts("no key at this id -> provisioning it once\r\n");
	if (!provision(kid)) {
		integration_kit_uart_puts("psa_import_key (persistent) failed\r\n");
		return false;
	}
	return true;
}

static bool encrypted_key_ok(void)
{
	/* Ciphertext followed by the 16-byte GCM tag. */
	uint8_t ct[sizeof(g_record) + 16];
	uint8_t pt[sizeof(g_record)];
	size_t ct_len = 0;
	size_t pt_len = 0;
	const psa_key_id_t kid = USER_KEY_ID;

	if (!ensure_key(kid)) {
		return false;
	}

	if (psa_aead_encrypt(kid, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad),
			     g_record, sizeof(g_record), ct, sizeof(ct), &ct_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_aead_encrypt (persistent key) failed\r\n");
		return false;
	}

	if (psa_aead_decrypt(kid, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad), ct,
			     ct_len, pt, sizeof(pt), &pt_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_aead_decrypt (genuine) failed\r\n");
		return false;
	}
	if (pt_len != sizeof(g_record) || memcmp(pt, g_record, sizeof(g_record)) != 0) {
		integration_kit_uart_puts("decrypted record mismatch\r\n");
		return false;
	}
	integration_kit_uart_puts("encrypt -> decrypt round-trip with the persistent key: ok\r\n");

	/* GCM must reject a ciphertext with one flipped byte and return no plaintext. */
	ct[0] ^= 0x01;
	if (psa_aead_decrypt(kid, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad), ct,
			     ct_len, pt, sizeof(pt), &pt_len) == PSA_SUCCESS) {
		integration_kit_uart_puts("tampered ciphertext was not rejected (fail)\r\n");
		return false;
	}
	integration_kit_uart_puts("tampered ciphertext rejected (GCM authenticity): ok\r\n");
	return true;
}

int main(void)
{
	integration_kit_uart_init();
	integration_kit_uart_puts(
		"psa_data_at_rest_key: persistent key in the URoT storage via UROT\r\n");

	(void)psa_crypto_init();

	bool ok = encrypted_key_ok();

	/* The key shares the UROT storage with every later run, so it must not outlive this one. */
	if (psa_destroy_key(USER_KEY_ID) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_destroy_key (cleanup) failed\r\n");
		ok = false;
	}

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_data_at_rest_key") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_data_at_rest_key"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
