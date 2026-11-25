/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* PSA Crypto extensions of IronSide TE. */

#ifndef IRONSIDE_CLIENT_PSA_CRYPTO_EXTRA_H
#define IRONSIDE_CLIENT_PSA_CRYPTO_EXTRA_H

#include <ironside_client/psa/key_persistence.h>

/** Persistence level of a persistent key whose ID can be reused after the key is destroyed. It is
 *  the PSA default persistence level.
 */
#define IRONSIDE_CLIENT_KEY_PERSISTENCE_ROTATING PSA_KEY_PERSISTENCE_DEFAULT
/** Persistence level of a persistent key whose destruction revokes its ID. A later attempt to
 *  create a key with the ID fails with PSA_ERROR_ALREADY_EXISTS, and a later use of the ID fails
 *  with PSA_ERROR_NOT_PERMITTED.
 */
#define IRONSIDE_CLIENT_KEY_PERSISTENCE_REVOKABLE \
	((psa_key_persistence_t)IRONSIDE_CLIENT_KEY_PERSISTENCE_REVOKABLE_VALUE)
/** Persistence level of a persistent key that cannot be destroyed. */
#define IRONSIDE_CLIENT_KEY_PERSISTENCE_LOCKED \
	((psa_key_persistence_t)IRONSIDE_CLIENT_KEY_PERSISTENCE_LOCKED_VALUE)

/* Persistent key IDs reserved for the keys of IronSide DFU. IronSide TE does not refuse an App key
 * in the range, but such a key can collide with a key provisioned for IronSide DFU.
 */
/** Lowest key ID reserved for IronSide DFU. */
#define IRONSIDE_CLIENT_RESERVED_KEY_ID_MIN 228u
/** Highest key ID reserved for IronSide DFU. */
#define IRONSIDE_CLIENT_RESERVED_KEY_ID_MAX 239u

/** Key ID of the Master External Storage Key (MEXT), an AES-256 key. */
#define IRONSIDE_CLIENT_MEXT_ID ((psa_key_id_t)0x7fffc003)

/** Maximum number of multi-part operations of all kinds that IronSide TE can hold in progress at
 *  once. A setup past this number fails with PSA_ERROR_NOT_PERMITTED until an operation is
 *  finished or aborted.
 */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAX_OPERATIONS 4u

#endif /* IRONSIDE_CLIENT_PSA_CRYPTO_EXTRA_H */
