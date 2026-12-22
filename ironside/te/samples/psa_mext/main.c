/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Derives a device-unique AES-256 key from the Master External Storage Key (MEXT) with the
 * SP 800-108 counter-mode CMAC KDF. The sample protects a record at rest with the derived key in
 * AES-GCM. The application can use the MEXT only as the secret input of a key derivation. Neither
 * the MEXT nor the derived key material then leaves IronSide TE. Deriving from the MEXT gives the
 * application a per-device key that needs no provisioning and no Internal Trusted Storage backend.
 * IronSide TE does not provide such a backend.
 *
 * The sample runs four steps:
 *  1. Derive a volatile AES-256 key from the MEXT, a fixed label and a per-purpose context.
 *  2. Encrypt a record with AES-GCM under the derived key, and check the round trip.
 *  3. Check that a ciphertext with one flipped byte fails authentication.
 *  4. Derive the key again, and decrypt the record with it, as after a reboot.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/psa/crypto.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Domain separation inputs of the KDF. The label names the key family, and the context names one
 * purpose. A different context derives an independent key from the same MEXT.
 */
static const uint8_t g_label[] = "ironside-app-storage-key/v1";
static const uint8_t g_context[] = "data-at-rest";

/* Record to protect at rest, its associated data and its nonce. The nonce is fixed because the
 * sample encrypts the record only once.
 */
static const uint8_t g_record[32] = {
	'I', 'r', 'o', 'n', 'S', 'i', 'd', 'e', ' ', 'N', 'V', 'M', ' ', 'r', 'e', 'c',
	'o', 'r', 'd', ' ', 'a', 't', ' ', 'r', 'e', 's', 't', ' ', ' ', ' ', '#', '1',
};
static const uint8_t g_aad[8] = { 'r', 'e', 'c', 'h', 'd', 'r', '0', '1' };
static const uint8_t g_nonce[12] = {
	0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab,
};

static psa_status_t derive_app_key(psa_key_id_t *key)
{
	psa_key_derivation_operation_t op = PSA_KEY_DERIVATION_OPERATION_INIT;
	psa_status_t status = PSA_ERROR_GENERIC_ERROR;

	status = psa_key_derivation_setup(&op, PSA_ALG_SP800_108_COUNTER_CMAC);
	if (status != PSA_SUCCESS) {
		return status;
	}

	/* The MEXT is passed by key ID, so its material never leaves IronSide TE. */
	status = psa_key_derivation_input_key(&op, PSA_KEY_DERIVATION_INPUT_SECRET,
					      IRONSIDE_CLIENT_MEXT_ID);
	if (status == PSA_SUCCESS) {
		status = psa_key_derivation_input_bytes(&op, PSA_KEY_DERIVATION_INPUT_LABEL,
							g_label, sizeof(g_label) - 1);
	}
	if (status == PSA_SUCCESS) {
		status = psa_key_derivation_input_bytes(&op, PSA_KEY_DERIVATION_INPUT_CONTEXT,
							g_context, sizeof(g_context) - 1);
	}
	if (status == PSA_SUCCESS) {
		psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;

		psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
		psa_set_key_bits(&attr, 256);
		psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
		psa_set_key_algorithm(&attr, PSA_ALG_GCM);
		psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_VOLATILE);

		status = psa_key_derivation_output_key(&attr, &op, key);
	}

	(void)psa_key_derivation_abort(&op);
	return status;
}

static bool mext_ok(void)
{
	/* Ciphertext followed by the 16-byte GCM tag. */
	static uint8_t ct[sizeof(g_record) + 16];
	static uint8_t pt[sizeof(g_record)];
	size_t ct_len = 0;
	size_t pt_len = 0;
	psa_key_id_t key_a = 0;
	psa_key_id_t key_b = 0;
	bool ok = false;

	if (derive_app_key(&key_a) != PSA_SUCCESS) {
		integration_kit_uart_puts("derive from MEXT failed\r\n");
		return false;
	}
	integration_kit_uart_puts("derived device-unique app key from MEXT\r\n");

	/* Protect a record at rest with the derived key. */
	if (psa_aead_encrypt(key_a, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad),
			     g_record, sizeof(g_record), ct, sizeof(ct), &ct_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("GCM encrypt with derived key failed\r\n");
		goto out_a;
	}
	if (psa_aead_decrypt(key_a, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad), ct,
			     ct_len, pt, sizeof(pt), &pt_len) != PSA_SUCCESS ||
	    pt_len != sizeof(g_record) || memcmp(pt, g_record, sizeof(g_record)) != 0) {
		integration_kit_uart_puts("GCM round-trip with derived key failed\r\n");
		goto out_a;
	}
	integration_kit_uart_puts("encrypted + decrypted an NVM record with the derived key\r\n");

	/* GCM authentication must reject a ciphertext with one flipped byte. */
	ct[0] ^= 0xff;
	if (psa_aead_decrypt(key_a, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad), ct,
			     ct_len, pt, sizeof(pt), &pt_len) == PSA_SUCCESS) {
		integration_kit_uart_puts("tampered record wrongly accepted\r\n");
		ct[0] ^= 0xff;
		goto out_a;
	}
	/* Restore the flipped byte for the check with the key derived again below. */
	ct[0] ^= 0xff;

	/* SP 800-108 is deterministic, so a key derived again from the same MEXT, label and context
	 * decrypts the record. An application reads its data back after a reboot this way.
	 */
	if (derive_app_key(&key_b) != PSA_SUCCESS) {
		integration_kit_uart_puts("re-derive from MEXT failed\r\n");
		goto out_a;
	}
	if (psa_aead_decrypt(key_b, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad), ct,
			     ct_len, pt, sizeof(pt), &pt_len) == PSA_SUCCESS &&
	    pt_len == sizeof(g_record) && memcmp(pt, g_record, sizeof(g_record)) == 0) {
		ok = true;
		integration_kit_uart_puts("re-derived key decrypts the record: deterministic\r\n");
	} else {
		integration_kit_uart_puts(
			"re-derived key failed to decrypt: not deterministic\r\n");
	}

	(void)psa_destroy_key(key_b);
out_a:
	(void)psa_destroy_key(key_a);
	return ok;
}

int main(void)
{
	integration_kit_uart_init();
	integration_kit_uart_puts("psa_mext: derive an app key from the MEXT root\r\n");

	(void)psa_crypto_init();

	bool ok = mext_ok();

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_mext") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_mext"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
