/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Non-volatile memory and RAM layout of IronSide TE that a non-secure image can observe. It
 * includes the address and size of each slot and the boundary between secure and non-secure RAM.
 *
 * The layout depends on the bundle configuration, which this header reads from the bundle
 * configuration header. Regenerate that header when the bundle configuration changes.
 */

#ifndef IRONSIDE_CLIENT_LAYOUT_H
#define IRONSIDE_CLIENT_LAYOUT_H

#include <ironside_client/internal/layout_abi.h>

#if !__has_include(<ironside_bundle_config.h>)
#error "ironside_client/layout.h needs ironside_bundle_config.h for the IronSide bundle the App runs under: write it with ironside_bundle.py export-config BUNDLE --app-header DIR/ironside_bundle_config.h and add DIR to the include path"
#endif /* !__has_include(<ironside_bundle_config.h>) */
#include <ironside_bundle_config.h>

#if IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE < IRONSIDE_KEY_SLOT_STORAGE_SIZE_MIN || \
	IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE > IRONSIDE_KEY_SLOT_STORAGE_SIZE_MAX
#error "IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE must be 1536 B..41.5 KB"
#endif
#if (IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE - IRONSIDE_KEY_SLOT_STORAGE_SIZE_MIN) % \
		IRONSIDE_RAM_SPLIT_GRANULE !=                                     \
	0
#error "IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE must be 1536 B plus a multiple of this part's IRONSIDE_RAM_SPLIT_GRANULE"
#endif

/* The non-secure RAM base follows the key slot storage size that the bundle defines. */

/** Number of PSA key slots that the key slot storage holds. */
#define IRONSIDE_PSA_KEY_SLOTS   IRONSIDE_PSA_KEY_SLOTS_FOR(IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE)
/** Start address of the non-secure RAM. */
#define IRONSIDE_RAM_NS_ADDR     IRONSIDE_RAM_NS_ADDR_FOR(IRONSIDE_BASECONF_KEYSLOTSTORAGESIZE)
/** Size of the secure RAM in bytes. */
#define IRONSIDE_RAM_SECURE_SIZE (IRONSIDE_RAM_NS_ADDR - IRONSIDE_RAM_SECURE_ADDR)

/* The bundle places the partitions back to back in the following order, down from the end of the
 * RRAM: ALTIMAGE, UROTSTORAGE, APPSTORAGE and SLOT1. SLOT0 takes the rest up to SLOT1.
 */
/** Size of SLOT1 in bytes. It is 0 when the bundle specifies no SLOT1. */
#define IRONSIDE_NVM_SLOT1_SIZE       (IRONSIDE_BASECONF_PARTITIONS_SLOT1_SIZE4KB * 4096)
/** Size of APPSTORAGE in bytes. */
#define IRONSIDE_NVM_APPSTORAGE_SIZE  (IRONSIDE_BASECONF_PARTITIONS_APPSTORAGE_SIZE4KB * 4096)
/** Size of UROTSTORAGE in bytes. */
#define IRONSIDE_NVM_UROTSTORAGE_SIZE (IRONSIDE_BASECONF_PARTITIONS_UROTSTORAGE_SIZE4KB * 4096)
/** Size of ALTIMAGE in bytes. */
#define IRONSIDE_NVM_ALTIMAGE_SIZE    (IRONSIDE_BASECONF_PARTITIONS_ALTIMAGE_SIZE4KB * 4096)
/** Base address of ALTIMAGE. */
#define IRONSIDE_NVM_ALTIMAGE_ADDR    (IRONSIDE_NVM_END - IRONSIDE_NVM_ALTIMAGE_SIZE)
/** Base address of UROTSTORAGE. */
#define IRONSIDE_NVM_UROTSTORAGE_ADDR (IRONSIDE_NVM_ALTIMAGE_ADDR - IRONSIDE_NVM_UROTSTORAGE_SIZE)
/** Base address of APPSTORAGE. */
#define IRONSIDE_NVM_APPSTORAGE_ADDR  (IRONSIDE_NVM_UROTSTORAGE_ADDR - IRONSIDE_NVM_APPSTORAGE_SIZE)
/** Base address of SLOT1. */
#define IRONSIDE_NVM_SLOT1_ADDR       (IRONSIDE_NVM_APPSTORAGE_ADDR - IRONSIDE_NVM_SLOT1_SIZE)
/** Size of SLOT0 in bytes. */
#define IRONSIDE_NVM_SLOT0_SIZE       (IRONSIDE_NVM_SLOT1_ADDR - IRONSIDE_NVM_SLOT0_ADDR)

/* Base address and size of the slot that this App image is built for. The slot is SLOT0 unless
 * the build defines IRONSIDE_APP_SLOT1.
 */
#ifdef IRONSIDE_APP_SLOT1
#define IRONSIDE_NVM_APP_SLOT_ADDR IRONSIDE_NVM_SLOT1_ADDR
#define IRONSIDE_NVM_APP_SLOT_SIZE IRONSIDE_NVM_SLOT1_SIZE
#else
#define IRONSIDE_NVM_APP_SLOT_ADDR IRONSIDE_NVM_SLOT0_ADDR
#define IRONSIDE_NVM_APP_SLOT_SIZE IRONSIDE_NVM_SLOT0_SIZE
#endif /* IRONSIDE_APP_SLOT1 */

#endif /* IRONSIDE_CLIENT_LAYOUT_H */
