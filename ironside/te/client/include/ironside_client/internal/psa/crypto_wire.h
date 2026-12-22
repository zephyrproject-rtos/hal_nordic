/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Wire layout of the PSA Crypto calls. It is not part of the client API. */

#ifndef IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_WIRE_H
#define IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_WIRE_H

#include <stddef.h>
#include <stdint.h>

#include <ironside_client/internal/psa/crypto_sids.h>

/** Request block of every PSA Crypto call, in the layout that IronSide TE reads. */
struct ironside_client_pack_iovec {
	/** Key ID at byte offset 0. */
	uint32_t key_id;
	/** Algorithm at byte offset 4. */
	uint32_t alg;
	/** Handle of the multi-part operation at byte offset 8. */
	uint32_t op_handle;
	/** AEAD additional data length at byte offset 12. */
	uint32_t ad_length;
	/** AEAD plaintext length at byte offset 16. */
	uint32_t plaintext_length;
	/** Nonce at byte offset 20, in a buffer of the maximum nonce length. */
	uint8_t nonce[16];
	/** Nonce length at byte offset 36. */
	uint32_t nonce_length;
	/** Function SID of the call at byte offset 40. */
	uint16_t function_id;
	/** Key derivation or PAKE step at byte offset 42. */
	uint16_t step;
	/** Key derivation argument at byte offset 48. The 4 bytes of padding at offset 44 align it to
	 *  8 bytes.
	 */
	union {
		/** Capacity argument of psa_key_derivation_set_capacity(). */
		uint32_t capacity;
		/** Value argument of psa_key_derivation_input_integer(). */
		uint64_t value;
	} u;
	/** PAKE role at byte offset 56. */
	uint8_t role;
};

_Static_assert(sizeof(struct ironside_client_pack_iovec) == 64, "pack_iovec ABI size");
_Static_assert(offsetof(struct ironside_client_pack_iovec, alg) == 4, "pack_iovec alg offset");
_Static_assert(offsetof(struct ironside_client_pack_iovec, function_id) == 40,
	       "pack_iovec function_id offset");

#endif /* IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_WIRE_H */
