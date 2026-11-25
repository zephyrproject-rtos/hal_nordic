/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* PSA Crypto scalar types, psa_key_attributes_t and the PAKE cipher suite. */

#ifndef IRONSIDE_CLIENT_PSA_CRYPTO_TYPES_H
#define IRONSIDE_CLIENT_PSA_CRYPTO_TYPES_H

#include <stddef.h>
#include <stdint.h>

#include <ironside_client/internal/psa/crypto_key_attributes_abi.h>
#include <ironside_client/psa/error.h>

/** Key identifier. */
typedef uint32_t psa_key_id_t;

/** Key type. */
typedef uint16_t psa_key_type_t;
/** Elliptic curve family. */
typedef uint8_t psa_ecc_family_t;

/** Key lifetime: the persistence level and the location. */
typedef uint32_t psa_key_lifetime_t;
/** Key persistence level. */
typedef uint8_t psa_key_persistence_t;
/** Key location. */
typedef uint32_t psa_key_location_t;

/** Algorithm identifier. */
typedef uint32_t psa_algorithm_t;

/** Key usage flags. */
typedef uint32_t psa_key_usage_t;

/** Key derivation step. */
typedef uint16_t psa_key_derivation_step_t;

/** PAKE primitive type. */
typedef uint8_t psa_pake_primitive_type_t;
/** PAKE primitive family. */
typedef uint8_t psa_pake_family_t;
/** PAKE primitive: type, family and size in bits. */
typedef uint32_t psa_pake_primitive_t;
/** PAKE role. */
typedef uint8_t psa_pake_role_t;
/** PAKE step. */
typedef uint8_t psa_pake_step_t;

/** PAKE cipher suite. */
typedef struct {
	/** PAKE algorithm. */
	psa_algorithm_t algorithm;
	/** Primitive type. */
	psa_pake_primitive_type_t type;
	/** Primitive family. */
	psa_pake_family_t family;
	/** Primitive size in bits. */
	uint16_t bits;
	/** PSA_PAKE_CONFIRMED_KEY or PSA_PAKE_UNCONFIRMED_KEY. */
	uint32_t key_confirmation;
} psa_pake_cipher_suite_t;

#define PSA_PAKE_CIPHER_SUITE_INIT ((psa_pake_cipher_suite_t){ 0, 0, 0, 0, 0 })

#endif /* IRONSIDE_CLIENT_PSA_CRYPTO_TYPES_H */
