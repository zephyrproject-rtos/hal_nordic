/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Wire layout of psa_key_attributes_t. The type is part of the client API, but its layout is
 * not.
 */

#ifndef IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_KEY_ATTRIBUTES_ABI_H
#define IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_KEY_ATTRIBUTES_ABI_H

#include <stddef.h>
#include <stdint.h>

/** PSA key attributes, in the layout that IronSide TE reads. */
typedef struct {
	/** Key type at byte offset 0. */
	uint16_t type;
	/** Key size in bits at byte offset 2. */
	uint16_t bits;
	/** Key lifetime at byte offset 4. */
	uint32_t lifetime;
	/** Usage flags (policy.usage) at byte offset 8. */
	uint32_t usage;
	/** Permitted algorithm (policy.alg) at byte offset 12. */
	uint32_t alg;
	/** Second permitted algorithm (policy.alg2) at byte offset 16. */
	uint32_t alg2;
	/** Key ID at byte offset 20. */
	uint32_t id;
} psa_key_attributes_t;

_Static_assert(sizeof(psa_key_attributes_t) == 24, "key_attributes ABI size");
_Static_assert(offsetof(psa_key_attributes_t, usage) == 8, "key_attributes usage offset");
_Static_assert(offsetof(psa_key_attributes_t, id) == 20, "key_attributes id offset");

#endif /* IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_KEY_ATTRIBUTES_ABI_H */
