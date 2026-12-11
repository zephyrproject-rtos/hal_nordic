/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Rotates an application-owned persistent key in place by destroying its material and generating
 * new material at the same key ID. The key has IRONSIDE_CLIENT_KEY_PERSISTENCE_ROTATING, the
 * default persistence level, so psa_destroy_key() frees the ID for reuse. A key with
 * IRONSIDE_CLIENT_KEY_PERSISTENCE_REVOKABLE would retire its ID for good instead, so rotation
 * there moves to the ID of the next generation. A ciphertext from before the rotation must fail
 * under the new key, and a round trip under the new key must succeed.
 *
 * The sample runs five steps:
 *  1. Use the key stored at the fixed ID, or generate one on a device without it.
 *  2. Encrypt a record under the current key.
 *  3. Destroy the key, and generate new material at the same ID.
 *  4. Check that the old ciphertext fails and that a round trip under the new key succeeds.
 *  5. Destroy the key before the sample reports.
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
#define USER_KEY_ID ((psa_key_id_t)130)

static const uint8_t g_nonce_before[12] = {
	0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab,
};
static const uint8_t g_nonce_after[12] = {
	0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa, 0xfb,
};
static const uint8_t g_msg_before[16] = { 'g', 'e', 'n', '-', 'A', ' ', 'r', 'e',
					  'c', 'o', 'r', 'd', ' ', '#', '0', '1' };
static const uint8_t g_msg_after[16] = { 'g', 'e', 'n', '-', 'B', ' ', 'r', 'e',
					 'c', 'o', 'r', 'd', ' ', '#', '0', '1' };

/* psa_generate_key() makes the key bytes inside IronSide TE, so they never reach the RAM of the
 * application, unlike psa_generate_random() followed by psa_import_key(). A fixed second key would
 * make the old and new material identical on a re-run, and the pre-rotation ciphertext would then
 * decrypt.
 */
static bool generate_generation(void)
{
	psa_key_id_t out_id = 0;
	psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
	psa_set_key_bits(&attr, 256);
	psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
	psa_set_key_algorithm(&attr, PSA_ALG_GCM);
	psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_PERSISTENT);
	psa_set_key_id(&attr, USER_KEY_ID);

	if (psa_generate_key(&attr, &out_id) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_generate_key failed\r\n");
		return false;
	}
	return true;
}

/* A key that an interrupted run left at the ID is the current generation, whatever its
 * material.
 */
static bool ensure_current_generation(void)
{
	psa_key_attributes_t existing = PSA_KEY_ATTRIBUTES_INIT;

	if (psa_get_key_attributes(USER_KEY_ID, &existing) == PSA_SUCCESS) {
		integration_kit_uart_puts("current generation already stored, used by id\r\n");
		return true;
	}

	integration_kit_uart_puts("no key at this id -> generating a fresh generation\r\n");
	return generate_generation();
}

static bool gcm_encrypt(psa_key_id_t kid, const uint8_t *nonce, const uint8_t *msg, size_t msg_len,
			uint8_t *ct, size_t ct_size, size_t *ct_len)
{
	return psa_aead_encrypt(kid, PSA_ALG_GCM, nonce, 12, NULL, 0, msg, msg_len, ct, ct_size,
				ct_len) == PSA_SUCCESS;
}

static psa_status_t gcm_decrypt(psa_key_id_t kid, const uint8_t *nonce, const uint8_t *ct,
				size_t ct_len, uint8_t *pt, size_t pt_size, size_t *pt_len)
{
	return psa_aead_decrypt(kid, PSA_ALG_GCM, nonce, 12, NULL, 0, ct, ct_len, pt, pt_size,
				pt_len);
}

static bool key_rotation_ok(void)
{
	const psa_key_id_t kid = USER_KEY_ID;
	uint8_t ct_before[sizeof(g_msg_before) + 16];
	uint8_t ct_after[sizeof(g_msg_after) + 16];
	uint8_t pt[16];
	size_t ct_before_len = 0, ct_after_len = 0, pt_len = 0;

	if (!ensure_current_generation()) {
		integration_kit_uart_puts("provisioning the current generation failed\r\n");
		return false;
	}

	/* This ciphertext under the pre-rotation key must become unreadable after the rotation. */
	if (!gcm_encrypt(kid, g_nonce_before, g_msg_before, sizeof(g_msg_before), ct_before,
			 sizeof(ct_before), &ct_before_len)) {
		integration_kit_uart_puts("pre-rotation encrypt failed\r\n");
		return false;
	}
	integration_kit_uart_puts("pre-rotation encrypt: ok\r\n");

	if (psa_destroy_key(kid) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_destroy_key (rotate) failed\r\n");
		return false;
	}
	if (!generate_generation()) {
		integration_kit_uart_puts("re-generating the rotated generation failed\r\n");
		return false;
	}
	integration_kit_uart_puts("rotated: same id, new material\r\n");

	/* Rejecting the old ciphertext shows that the material changed. */
	if (gcm_decrypt(kid, g_nonce_before, ct_before, ct_before_len, pt, sizeof(pt), &pt_len) ==
	    PSA_SUCCESS) {
		integration_kit_uart_puts(
			"pre-rotation ciphertext decrypted after rotation -- should have "
			"been rejected\r\n");
		return false;
	}
	integration_kit_uart_puts("pre-rotation ciphertext correctly rejected after rotation\r\n");

	if (!gcm_encrypt(kid, g_nonce_after, g_msg_after, sizeof(g_msg_after), ct_after,
			 sizeof(ct_after), &ct_after_len)) {
		integration_kit_uart_puts("post-rotation encrypt failed\r\n");
		return false;
	}
	if (gcm_decrypt(kid, g_nonce_after, ct_after, ct_after_len, pt, sizeof(pt), &pt_len) !=
		    PSA_SUCCESS ||
	    pt_len != sizeof(g_msg_after) || memcmp(pt, g_msg_after, sizeof(g_msg_after)) != 0) {
		integration_kit_uart_puts("post-rotation round trip failed\r\n");
		return false;
	}
	integration_kit_uart_puts("post-rotation round trip: ok\r\n");
	return true;
}

int main(void)
{
	integration_kit_uart_init();
	integration_kit_uart_puts("psa_key_rotation: in-place rotation of a persistent key\r\n");

	(void)psa_crypto_init();

	bool ok = key_rotation_ok();

	/* The key shares the UROT storage with every later run, so it must not outlive this one. */
	psa_status_t status = psa_destroy_key(USER_KEY_ID);

	if (status != PSA_SUCCESS && status != PSA_ERROR_INVALID_HANDLE) {
		integration_kit_uart_puts("psa_destroy_key (cleanup) failed\r\n");
		ok = false;
	}

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_key_rotation") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_key_rotation"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
