/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Memory layout that every bundle shares. It holds the fixed NVM anchors and the NVM and RAM size
 * of each part. It also holds the fixed secure RAM, the granule of the RAM split, and the
 * placement and cost of the PSA key slots. A non-secure image includes the memory layout header,
 * which adds the bundle configuration.
 */

#ifndef IRONSIDE_CLIENT_INTERNAL_LAYOUT_ABI_H
#define IRONSIDE_CLIENT_INTERNAL_LAYOUT_ABI_H

/* NVM anchors that every part shares. */

/** Start of IROT. */
#define IRONSIDE_NVM_IROT_ADDR         0x00000000
/** Start of the IROT storage, right after IROT. */
#define IRONSIDE_NVM_IROT_STORAGE_ADDR (IRONSIDE_NVM_IROT_ADDR + IRONSIDE_NVM_IROT_SIZE)
/** Size of the IROT storage. */
#define IRONSIDE_NVM_IROT_STORAGE_SIZE (1 * 1024)
/** Start of UROT, right after the IROT storage. */
#define IRONSIDE_NVM_UROT_ADDR         (IRONSIDE_NVM_IROT_STORAGE_ADDR + IRONSIDE_NVM_IROT_STORAGE_SIZE)
/** Size of UROT, up to SLOT0. */
#define IRONSIDE_NVM_UROT_SIZE         (IRONSIDE_NVM_SLOT0_ADDR - IRONSIDE_NVM_UROT_ADDR)
/** Start of SLOT0, right after UROT. */
#define IRONSIDE_NVM_SLOT0_ADDR        0x00023000
/** Non-secure base address of the factory information configuration registers (FICR). */
#define IRONSIDE_FICR_ADDR             0x00FFC000

/* RAM split that every part shares. ROT-RAM is the fixed secure RAM of IronSide TE. */

/** Start of the secure RAM, where ROT-RAM begins. */
#define IRONSIDE_RAM_SECURE_ADDR 0x20000000
/** Size of ROT-RAM. */
#define IRONSIDE_RAM_ROT_SIZE    (32 * 1024)

/* PSA key slots. The slot array starts IRONSIDE_PSA_BASE_KEY_SLOTS slots below the end of
 * ROT-RAM, so the base slots that every device has take no RAM from the non-secure image. A bundle
 * sets the key slot storage size, the bytes that the array spans. The size is at least
 * IRONSIDE_KEY_SLOT_STORAGE_SIZE_MIN, the size of the base slots. Any storage above that minimum
 * is secure RAM above ROT-RAM and grows in steps of IRONSIDE_RAM_SPLIT_GRANULE. The array holds
 * every whole slot that fits, and the non-secure RAM starts where it ends.
 */

/** Bytes of one key slot: the key slot structure rounded up to the 32-byte granule of the security
 *  attribution unit (SAU) and the secure memory protection unit (MPU). The slot count of every
 *  configured App depends on it, so a change to it changes that count.
 */
#define IRONSIDE_PSA_KEY_SLOT_BUDGET 192

/**
 * @brief Bytes that a number of key slots spans.
 *
 * @param n Number of key slots.
 */
#define IRONSIDE_PSA_KEY_REGION_SIZE(n) ((n) * IRONSIDE_PSA_KEY_SLOT_BUDGET)

/** Number of key slots that every device has. */
#define IRONSIDE_PSA_BASE_KEY_SLOTS 8
/** Start of the key slot array. */
#define IRONSIDE_PSA_KEY_ARRAY_ADDR                         \
	(IRONSIDE_RAM_SECURE_ADDR + IRONSIDE_RAM_ROT_SIZE - \
	 IRONSIDE_PSA_KEY_REGION_SIZE(IRONSIDE_PSA_BASE_KEY_SLOTS))

/** Smallest key slot storage size that a bundle can set, the size of the base slots. */
#define IRONSIDE_KEY_SLOT_STORAGE_SIZE_MIN IRONSIDE_PSA_KEY_REGION_SIZE(IRONSIDE_PSA_BASE_KEY_SLOTS)
/** Largest key slot storage size that a bundle can set. The 40 kB that it reserves above ROT-RAM
 *  is a multiple of IRONSIDE_RAM_SPLIT_GRANULE on every part.
 */
#define IRONSIDE_KEY_SLOT_STORAGE_SIZE_MAX (IRONSIDE_KEY_SLOT_STORAGE_SIZE_MIN + (40 * 1024))

/**
 * @brief Number of PSA key slots that a key slot storage size holds.
 *
 * @param s Key slot storage size in bytes.
 */
#define IRONSIDE_PSA_KEY_SLOTS_FOR(s) ((s) / IRONSIDE_PSA_KEY_SLOT_BUDGET)

/** Largest number of PSA key slots that a bundle can give. */
#define IRONSIDE_PSA_KEY_SLOTS_MAX IRONSIDE_PSA_KEY_SLOTS_FOR(IRONSIDE_KEY_SLOT_STORAGE_SIZE_MAX)

/**
 * @brief Non-secure RAM start that a key slot storage size gives.
 *
 * @param s Key slot storage size in bytes.
 */
#define IRONSIDE_RAM_NS_ADDR_FOR(s) (IRONSIDE_PSA_KEY_ARRAY_ADDR + (s))

/** Highest non-secure RAM start that a bundle can give. RAM at or above it is non-secure in every
 *  configuration.
 */
#define IRONSIDE_RAM_NS_ADDR_MAX IRONSIDE_RAM_NS_ADDR_FOR(IRONSIDE_KEY_SLOT_STORAGE_SIZE_MAX)

/* Default APP-XRAM window at the top of the non-secure RAM. An App defines it by passing its size
 * to ironside_devmgmt_xram_region_define(). The App linker script reserves the window whether or
 * not the App defines it, so the stack and the heap never use it.
 */

/** Size of the default APP-XRAM window. */
#define IRONSIDE_RAM_XRAM_SIZE   (4 * 1024)
/** Start of the default APP-XRAM window. */
#define IRONSIDE_RAM_XRAM_ADDR   (IRONSIDE_RAM_NS_END - IRONSIDE_RAM_XRAM_SIZE)
/** End of the RAM for App data, heap and stack, one past the last byte below APP-XRAM. */
#define IRONSIDE_RAM_NS_DATA_END IRONSIDE_RAM_XRAM_ADDR

/* Boot verification stack, the RAM section that ends where the RAM section holding the default
 * APP-XRAM window starts. IronSide TE verifies the image signatures on this stack during every
 * boot, clears it before the non-secure image starts and keeps the section out of retention, so
 * no content that the non-secure image keeps there survives any reset.
 */

/** Size of a RAM section, the unit of RAM retention. */
#define IRONSIDE_RAM_SECTION_SIZE    (32 * 1024)
/** Size of the boot verification stack, one RAM section. */
#define IRONSIDE_RAM_BOOT_STACK_SIZE IRONSIDE_RAM_SECTION_SIZE
/** Start of the boot verification stack. */
#define IRONSIDE_RAM_BOOT_STACK_ADDR                                     \
	((IRONSIDE_RAM_NS_DATA_END & ~(IRONSIDE_RAM_SECTION_SIZE - 1)) - \
	 IRONSIDE_RAM_BOOT_STACK_SIZE)

/* IROT size, end of the RRAM, the RAM ends and the RAM split granule of each part, selected by
 * the MDK device macro that the build defines (nRF54LM20B uses the A headers).
 *
 * IRONSIDE_RAM_END is where the App RAM ends and IRONSIDE_RAM_PHYSICAL_END where the RAM of the
 * part ends. On the nRF54LM20, the nRF54LV10A and the nRF54LC10A the 1 kB between them holds
 * VPRCTX-RAM and a reserved area. A non-secure image must not link anything there.
 */
#if defined(NRF54LM20A_XXAA) || defined(NRF54LM20B_XXAA)
/** Size of IROT. */
#define IRONSIDE_NVM_IROT_SIZE     (15 * 1024)
/** End of the NVM, 2036 kB in total. */
#define IRONSIDE_NVM_END           0x001FD000
/** End of the App RAM, 511 kB from the RAM start. */
#define IRONSIDE_RAM_END           0x2007FC00
/** End of the RAM, 512 kB in total. */
#define IRONSIDE_RAM_PHYSICAL_END  0x20080000
/** Step of the split between secure and non-secure RAM. */
#define IRONSIDE_RAM_SPLIT_GRANULE 32
#elif defined(NRF54LV10A_XXAA) || defined(NRF54LC10A_XXAA)
/** Size of IROT. */
#define IRONSIDE_NVM_IROT_SIZE     (15 * 1024)
/** End of the NVM, 1012 kB in total. */
#define IRONSIDE_NVM_END           0x000FD000
/** End of the App RAM, 191 kB from the RAM start. */
#define IRONSIDE_RAM_END           0x2002FC00
/** End of the RAM, 192 kB in total. */
#define IRONSIDE_RAM_PHYSICAL_END  0x20030000
/** Step of the split between secure and non-secure RAM. */
#define IRONSIDE_RAM_SPLIT_GRANULE 32
#elif defined(NRF54L15_XXAA)
/** Size of IROT. */
#define IRONSIDE_NVM_IROT_SIZE     (19 * 1024)
/** End of the NVM, 1524 kB in total. */
#define IRONSIDE_NVM_END           0x0017D000
/** End of the App RAM, 256 kB from the RAM start. */
#define IRONSIDE_RAM_END           0x20040000
/** End of the RAM, the same as the end of the App RAM. */
#define IRONSIDE_RAM_PHYSICAL_END  IRONSIDE_RAM_END
/** Step of the split between secure and non-secure RAM. */
#define IRONSIDE_RAM_SPLIT_GRANULE 4096
#else
#error "ironside_client/layout.h: unknown SoC - define the MDK device macro (e.g. NRF54LM20A_XXAA)"
#endif

/** End of the non-secure App RAM window (one past the last byte). */
#define IRONSIDE_RAM_NS_END IRONSIDE_RAM_END

#endif /* IRONSIDE_CLIENT_INTERNAL_LAYOUT_ABI_H */
