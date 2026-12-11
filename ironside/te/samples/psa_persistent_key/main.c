/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Creates a persistent AES-GCM key that IronSide TE keeps in the UROT storage across resets. Only
 * the lifetime and the key ID differ from a volatile import. After the one-time import, later boots
 * use the key by its ID, and the image holds no secret. The sample destroys the key before it
 * reports, but a product keeps it. A key left by an interrupted run is used by ID.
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
#define USER_KEY_ID ((psa_key_id_t)90)

static const uint8_t g_key[32] = {
	0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a,
	0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45,
	0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
};
static const uint8_t g_nonce[12] = {
	0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb,
};
static const uint8_t g_msg[16] = { 'f', 'i', 'r', 'm', 'w', 'a', 'r', 'e',
				   '-', 'r', 'e', 'c', 'o', 'r', 'd', '1' };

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

static bool gcm_roundtrip(psa_key_id_t kid)
{
	uint8_t ct[sizeof(g_msg) + 16];
	uint8_t pt[sizeof(g_msg)];
	size_t ct_len = 0;
	size_t pt_len = 0;

	if (psa_aead_encrypt(kid, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), NULL, 0, g_msg,
			     sizeof(g_msg), ct, sizeof(ct), &ct_len) != PSA_SUCCESS) {
		return false;
	}
	return psa_aead_decrypt(kid, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), NULL, 0, ct, ct_len, pt,
				sizeof(pt), &pt_len) == PSA_SUCCESS &&
	       pt_len == sizeof(g_msg) && memcmp(pt, g_msg, sizeof(g_msg)) == 0;
}

static bool persistent_key_ok(void)
{
	const psa_key_id_t kid = USER_KEY_ID;

	/* A persistent key is used by its ID. A round trip that succeeds before any import shows
	 * that the key persisted from an earlier boot.
	 */
	if (gcm_roundtrip(kid)) {
		integration_kit_uart_puts(
			"persistent key already provisioned, used by id (persisted): ok\r\n");
		return true;
	}

	/* The ID holds no key yet, such as on the first boot after a full erase, so the sample
	 * imports the key once.
	 */
	integration_kit_uart_puts("no key at this id -> provisioning once\r\n");
	if (!provision(kid)) {
		integration_kit_uart_puts("psa_import_key (persistent) failed\r\n");
		return false;
	}
	if (!gcm_roundtrip(kid)) {
		integration_kit_uart_puts("AES-GCM with the persistent key failed\r\n");
		return false;
	}
	integration_kit_uart_puts("persistent key provisioned + used: ok\r\n");
	return true;
}

int main(void)
{
	integration_kit_uart_init();
	integration_kit_uart_puts(
		"psa_persistent_key: persistent key in the URoT storage via UROT PSA service\r\n");

	(void)psa_crypto_init();

	bool ok = persistent_key_ok();

	/* The key shares the UROT storage with every later run, so it must not outlive this one. */
	if (psa_destroy_key(USER_KEY_ID) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_destroy_key (cleanup) failed\r\n");
		ok = false;
	}

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_persistent_key") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_persistent_key"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
