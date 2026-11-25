/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Chains ECDH onto the SP 800-108 counter-mode CMAC KDF, so the shared secret never leaves
 * IronSide TE, unlike the raw agreement of the psa_ecdh sample. Two parties A and B each derive a
 * session key from their agreement. A message that A encrypts must decrypt under the key of B. The
 * KDF keys its CMAC with the shared secret, so the sample uses secp256r1, whose 32-byte secret is a
 * valid AES-256 key. The 48-byte secret of P-384 is not, so P-384 works with the raw form but not
 * chained onto this KDF.
 *
 * The sample runs six steps:
 *  1. Import the secp256r1 key pairs of A and B, and export their public keys.
 *  2. Derive a session key on each side with ECDH chained onto the KDF.
 *  3. Encrypt a message under the key of A, and decrypt it under the key of B.
 *  4. Check that a ciphertext with one flipped byte fails to decrypt.
 *  5. Check that a bare KDF operation refuses an agreement input.
 *  6. Check that an unsupported agreement or KDF in the pair is refused at setup.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/psa/crypto.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* ECDH followed by the SP 800-108 counter-mode CMAC KDF, as one algorithm ID. The derivation
 * operation takes this combined form at setup, which marks its secret input as an agreement, so a
 * bare KDF operation cannot accept one. A key bound to PSA_ALG_ECDH serves in the combined
 * operation.
 */
#define ALG_ECDH_KDF PSA_ALG_KEY_AGREEMENT(PSA_ALG_ECDH, PSA_ALG_SP800_108_COUNTER_CMAC)

/* Two algorithms that IronSide TE refuses, for the last check. FFDH is not a supported agreement,
 * and the TLS 1.2 PSK-to-master-secret KDF is not a supported KDF. The client therefore does not
 * define them. The values are PSA_ALG_FFDH and PSA_ALG_TLS12_PSK_TO_MS(PSA_ALG_SHA_256) of the PSA
 * Crypto specification.
 */
#define ALG_FFDH_UNSUPPORTED                   ((psa_algorithm_t)0x09010000)
#define ALG_TLS12_PSK_TO_MS_SHA256_UNSUPPORTED ((psa_algorithm_t)0x08000309)

/* Two secp256r1 private scalars, one per party. Each leads with a byte well below the leading 0xFF
 * of the curve order, so each lies in [1, n-1] and is a valid key.
 */
static const uint8_t priv_a[32] = {
	0x39, 0x4f, 0x1a, 0x2b, 0x3c, 0x4d, 0x5e, 0x6f, 0x70, 0x81, 0x92,
	0xa3, 0xb4, 0xc5, 0xd6, 0xe7, 0xf8, 0x09, 0x1a, 0x2b, 0x3c, 0x4d,
	0x5e, 0x6f, 0x70, 0x81, 0x92, 0xa3, 0xb4, 0xc5, 0xd6, 0xe7,
};
static const uint8_t priv_b[32] = {
	0x4a, 0x5b, 0x6c, 0x7d, 0x8e, 0x9f, 0xa0, 0xb1, 0xc2, 0xd3, 0xe4,
	0xf5, 0x06, 0x17, 0x28, 0x39, 0x4a, 0x5b, 0x6c, 0x7d, 0x8e, 0x9f,
	0xa0, 0xb1, 0xc2, 0xd3, 0xe4, 0xf5, 0x06, 0x17, 0x28, 0x39,
};

/* Domain separation inputs of the KDF. Both parties must use the same label and context. Otherwise
 * they derive independent keys from the same shared secret, and the GCM decryption below fails.
 */
static const uint8_t g_label[] = "ironside-ecdh-session-key/v1";
static const uint8_t g_context[] = "channel-0";

/* Message from A to B, its associated data and its nonce. The nonce is fixed because each session
 * carries one message here.
 */
static const uint8_t g_msg[32] = {
	'I', 'r', 'o', 'n', 'S', 'i', 'd', 'e', ' ', 'E', 'C', 'D', 'H', ' ', 's', 'e',
	's', 's', 'i', 'o', 'n', ' ', 'm', 'e', 's', 's', 'a', 'g', 'e', ' ', '#', '1',
};
static const uint8_t g_aad[8] = { 's', 'e', 's', 's', 'h', 'd', 'r', '0' };
static const uint8_t g_nonce[12] = {
	0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb,
};

static psa_key_id_t import_ecdh_key(const uint8_t *scalar)
{
	psa_key_id_t key = 0;
	psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
	psa_set_key_bits(&attr, 256);
	psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_DERIVE);
	psa_set_key_algorithm(&attr, PSA_ALG_ECDH);
	psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_VOLATILE);

	if (psa_import_key(&attr, scalar, 32, &key) != PSA_SUCCESS) {
		return 0;
	}
	return key;
}

/* The shared secret exists only inside IronSide TE, so this function never sees it and receives
 * only the ID of the session key.
 */
static psa_status_t derive_session_key(psa_key_id_t private_key, const uint8_t *peer_pub,
				       size_t peer_pub_len, psa_key_id_t *key)
{
	psa_key_derivation_operation_t op = PSA_KEY_DERIVATION_OPERATION_INIT;
	psa_status_t status = PSA_ERROR_GENERIC_ERROR;

	status = psa_key_derivation_setup(&op, ALG_ECDH_KDF);
	if (status == PSA_SUCCESS) {
		status = psa_key_derivation_key_agreement(&op, PSA_KEY_DERIVATION_INPUT_SECRET,
							  private_key, peer_pub, peer_pub_len);
	}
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

/* The algorithm of the operation is what makes an agreement a legal input, so a bare KDF operation
 * must refuse one. A wrong setup otherwise fails with a confusing PSA_ERROR_INVALID_ARGUMENT from
 * deep inside the PSA Crypto core.
 */
static bool bare_kdf_rejects_agreement(psa_key_id_t private_key, const uint8_t *peer_pub,
				       size_t peer_pub_len)
{
	psa_key_derivation_operation_t op = PSA_KEY_DERIVATION_OPERATION_INIT;
	bool refused = true;

	if (psa_key_derivation_setup(&op, PSA_ALG_SP800_108_COUNTER_CMAC) == PSA_SUCCESS) {
		refused = psa_key_derivation_key_agreement(&op, PSA_KEY_DERIVATION_INPUT_SECRET,
							   private_key, peer_pub,
							   peer_pub_len) != PSA_SUCCESS;
	}

	(void)psa_key_derivation_abort(&op);
	return refused;
}

/* IronSide TE admits ECDH chained onto a KDF that it admits on its own, and it checks the two
 * halves separately. An unsupported agreement onto a supported KDF and ECDH onto an unsupported KDF
 * must both be refused at setup.
 */
static bool allowlist_still_closed(void)
{
	static const psa_algorithm_t refuse[] = {
		PSA_ALG_KEY_AGREEMENT(ALG_FFDH_UNSUPPORTED, PSA_ALG_SP800_108_COUNTER_CMAC),
		PSA_ALG_KEY_AGREEMENT(PSA_ALG_ECDH, ALG_TLS12_PSK_TO_MS_SHA256_UNSUPPORTED),
	};
	bool ok = true;

	for (size_t i = 0; i < sizeof(refuse) / sizeof(refuse[0]); i++) {
		psa_key_derivation_operation_t op = PSA_KEY_DERIVATION_OPERATION_INIT;

		if (psa_key_derivation_setup(&op, refuse[i]) != PSA_ERROR_NOT_SUPPORTED) {
			integration_kit_uart_puts("out-of-set agreement wrongly admitted\r\n");
			ok = false;
		}
		(void)psa_key_derivation_abort(&op);
	}
	return ok;
}

static bool ecdh_kdf_ok(void)
{
	/* secp256r1 public point: 0x04 || X(32) || Y(32) = 65 bytes. */
	static uint8_t pub_a[65];
	static uint8_t pub_b[65];
	/* Ciphertext followed by the 16-byte GCM tag. */
	static uint8_t ct[sizeof(g_msg) + 16];
	static uint8_t pt[sizeof(g_msg)];
	size_t pub_a_len = 0, pub_b_len = 0, ct_len = 0, pt_len = 0;
	psa_key_id_t priv_key_a = import_ecdh_key(priv_a);
	psa_key_id_t priv_key_b = import_ecdh_key(priv_b);
	psa_key_id_t sess_a = 0;
	psa_key_id_t sess_b = 0;
	bool ok = false;

	if (priv_key_a == 0 || priv_key_b == 0) {
		integration_kit_uart_puts("psa_import_key (secp256r1) failed\r\n");
		goto out_priv;
	}

	if (psa_export_public_key(priv_key_a, pub_a, sizeof(pub_a), &pub_a_len) != PSA_SUCCESS ||
	    psa_export_public_key(priv_key_b, pub_b, sizeof(pub_b), &pub_b_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("psa_export_public_key failed\r\n");
		goto out_priv;
	}

	/* Each side derives its session key from the agreement inside IronSide TE. */
	if (derive_session_key(priv_key_a, pub_b, pub_b_len, &sess_a) != PSA_SUCCESS) {
		integration_kit_uart_puts("A: ECDH+KDF derive failed\r\n");
		goto out_priv;
	}
	if (derive_session_key(priv_key_b, pub_a, pub_a_len, &sess_b) != PSA_SUCCESS) {
		integration_kit_uart_puts("B: ECDH+KDF derive failed\r\n");
		goto out_sess_a;
	}
	integration_kit_uart_puts(
		"both sides derived a session key; shared secret never left UROT\r\n");

	/* A encrypts under its key and B decrypts under its own. A matching plaintext shows that
	 * the two derivations agree.
	 */
	if (psa_aead_encrypt(sess_a, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad),
			     g_msg, sizeof(g_msg), ct, sizeof(ct), &ct_len) != PSA_SUCCESS) {
		integration_kit_uart_puts("A: GCM encrypt failed\r\n");
		goto out_sess_b;
	}
	if (psa_aead_decrypt(sess_b, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad),
			     ct, ct_len, pt, sizeof(pt), &pt_len) != PSA_SUCCESS ||
	    pt_len != sizeof(g_msg) || memcmp(pt, g_msg, sizeof(g_msg)) != 0) {
		integration_kit_uart_puts("B: could not decrypt A's message - keys differ\r\n");
		goto out_sess_b;
	}
	integration_kit_uart_puts("B decrypted A's message: session keys agree\r\n");

	/* GCM must reject a ciphertext with one flipped byte. */
	ct[0] ^= 0xff;
	if (psa_aead_decrypt(sess_b, PSA_ALG_GCM, g_nonce, sizeof(g_nonce), g_aad, sizeof(g_aad),
			     ct, ct_len, pt, sizeof(pt), &pt_len) == PSA_SUCCESS) {
		integration_kit_uart_puts("tampered message wrongly accepted\r\n");
		goto out_sess_b;
	}

	if (!bare_kdf_rejects_agreement(priv_key_a, pub_b, pub_b_len)) {
		integration_kit_uart_puts("bare KDF wrongly accepted an agreement input\r\n");
		goto out_sess_b;
	}
	integration_kit_uart_puts("tamper rejected; bare-KDF operation refuses an agreement\r\n");

	if (!allowlist_still_closed()) {
		goto out_sess_b;
	}
	integration_kit_uart_puts("out-of-set agreement halves still refused\r\n");
	ok = true;

out_sess_b:
	(void)psa_destroy_key(sess_b);
out_sess_a:
	(void)psa_destroy_key(sess_a);
out_priv:
	(void)psa_destroy_key(priv_key_a);
	(void)psa_destroy_key(priv_key_b);
	return ok;
}

int main(void)
{
	integration_kit_uart_init();
	integration_kit_uart_puts(
		"psa_ecdh_kdf: ECDH into a KDF - session key without exposing Z\r\n");

	(void)psa_crypto_init();

	bool ok = ecdh_kdf_ok();

	integration_kit_uart_puts(ok ? INTEGRATION_KIT_TEST_SUCCESS_LINE("psa_ecdh_kdf") :
				       INTEGRATION_KIT_TEST_FAIL_LINE);
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("psa_ecdh_kdf"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
