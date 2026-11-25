/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Small CBOR decoder for PSA Initial Attestation tokens. The client returns the token as bytes, and
 * the application decodes it. An application can copy this decoder or replace it with another CBOR
 * decoder. The decoder finds a claim by its label, not by its position. A later release can add
 * claims and shift their positions, but the labels do not change.
 */

#ifndef ATTEST_CBOR_H
#define ATTEST_CBOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Type of a decoded claim value. */
enum attest_claim_type {
	/** Value in .number, such as security-lifecycle. */
	ATTEST_CLAIM_UINT,
	/** Negative value in .number, such as client-id. */
	ATTEST_CLAIM_INT,
	/** Value in .bytes and .len, such as instance-id. */
	ATTEST_CLAIM_BYTES,
	/** Value in .bytes and .len, not NUL-terminated. */
	ATTEST_CLAIM_TEXT,
	/** .bytes and .len span the encoded array. */
	ATTEST_CLAIM_ARRAY,
};

/* Claim found by its label, with its decoded value. */
struct attest_claim {
	int32_t label;
	enum attest_claim_type type;
	int32_t number;
	const uint8_t *bytes;
	size_t len;
};

/* PSA Initial Attestation token decoded into its parts. The three spans point into the token buffer
 * and copy nothing, so the buffer must outlive the struct. protected_hdr and payload are the encoded
 * byte strings, not their decoded contents. A COSE verifier needs them encoded for the
 * Sig_structure ["Signature1", protected_hdr_as_a_bstr, h'', payload_bstr].
 */
struct attest_token {
	/** Protected header, the byte string content {1: -7} for ES256. */
	const uint8_t *protected_hdr;
	size_t protected_hdr_len;

	/** Payload, the byte string content that encodes the claims map. */
	const uint8_t *payload;
	size_t payload_len;

	/** ECDSA P-256 signature, raw r || s. */
	const uint8_t *signature;
	size_t signature_len;

	/** Number of entries in the claims map. */
	uint32_t claim_count;
};

/**
 * @brief Decode the COSE_Sign1 envelope of a token.
 *
 * The function checks the COSE_Sign1 tag, the four-element array and the empty unprotected header,
 * and that the payload and the signature lie inside the buffer. A caller that gets true holds a
 * token, not merely some bytes.
 *
 * @note The function does not verify the signature. That needs the public Identity Attestation
 *       Key of the device, registered off-device at manufacturing time.
 *
 * @param out   Decoded token.
 * @param token Token bytes. Must outlive @p out.
 * @param len   Number of bytes in @p token.
 *
 * @retval true  if @p token is a well-formed COSE_Sign1 envelope.
 * @retval false if the envelope is malformed or does not fill @p len exactly.
 */
bool attest_token_parse(struct attest_token *out, const uint8_t *token, size_t len);

/**
 * @brief Find a claim by its label and decode its value.
 *
 * @param token Decoded token.
 * @param label Label of the claim.
 * @param out   Decoded claim.
 *
 * @retval true  if the claim appears once and its value decodes.
 * @retval false if the claim is absent, appears twice, or the claims map is malformed.
 */
bool attest_token_claim(const struct attest_token *token, int32_t label, struct attest_claim *out);

/* One record of the software-components claim. It holds what IronSide TE measured of one image,
 * the version from the image header and the verification key that the signature was checked
 * against. Every span points into the token.
 */
struct attest_sw_component {
	/** Measurement type, "UROT", "APP" or "DFU". */
	const uint8_t *type;
	size_t type_len;
	/** Measurement, the SHA-256 over the signed region of the image. */
	const uint8_t *measurement;
	size_t measurement_len;
	/** Version "NNN.NNN.NNN+NNN", zero-padded. */
	const uint8_t *version;
	size_t version_len;
	/** Signer ID, the SHA-256 of the verification key record. */
	const uint8_t *signer_id;
	size_t signer_id_len;
};

/**
 * @brief Decode one record of the software-components claim.
 *
 * @note The records come in the order UROT, App and DFU image, but read the measurement type
 *       rather than rely on the index to know which image a record describes.
 *
 * @param sw    Software-components claim, as attest_token_claim() returns it for label 2399.
 * @param index Index of the record.
 * @param out   Decoded record.
 *
 * @retval true  if the record exists and holds all four sub-claims.
 * @retval false if @p sw is not an array, the record is absent or malformed, or it lacks a
 *               sub-claim.
 */
bool attest_sw_component(const struct attest_claim *sw, size_t index,
			 struct attest_sw_component *out);

#endif /* ATTEST_CBOR_H */
