/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* MCUboot image header as a non-secure image reads it. UROT, the main image and the alternative
 * image are signed MCUboot images, each with its header at the base of its slot.
 */

#ifndef IRONSIDE_CLIENT_IMAGE_H
#define IRONSIDE_CLIENT_IMAGE_H

#include <stdbool.h>
#include <stdint.h>

#include <ironside_client/internal/layout_abi.h>

/* Base address of the slot that the image is built for. The base of SLOT0 is fixed. The base of
 * SLOT1 depends on the bundle configuration. An image built for SLOT1 (IRONSIDE_APP_SLOT1) takes
 * it from the memory layout header and the bundle configuration header.
 */
#ifdef IRONSIDE_APP_SLOT1
#include <ironside_client/layout.h>
#define IRONSIDE_IMAGE_OWN_SLOT_ADDR IRONSIDE_NVM_APP_SLOT_ADDR
#else
#define IRONSIDE_IMAGE_OWN_SLOT_ADDR IRONSIDE_NVM_SLOT0_ADDR
#endif /* IRONSIDE_APP_SLOT1 */

/** MCUboot image magic, the first word of every valid image header. */
#define IRONSIDE_IMAGE_MAGIC 0x96f3b83dUL

/** Offset of the vector table from the base of the slot. IronSide TE boots an image from the
 *  vector table at this offset. The 32-byte MCUboot header is at the slot base, and the bytes
 *  between the header and the vector table belong to the image body.
 */
#define IRONSIDE_IMAGE_ENTRY_OFFSET 0x800U

/** Image version, laid out as the MCUboot ih_ver field. */
struct image_version {
	/** Major version. */
	uint8_t iv_major;
	/** Minor version. */
	uint8_t iv_minor;
	/** Revision. */
	uint16_t iv_revision;
	/** Build number. */
	uint32_t iv_build_num;
} __attribute__((packed));

/** MCUboot image header at the base of a slot. */
struct image_header {
	/** IRONSIDE_IMAGE_MAGIC in a valid header. */
	uint32_t ih_magic;
	/** Load address of the image. */
	uint32_t ih_load_addr;
	/** Size of the header in bytes. */
	uint16_t ih_hdr_size;
	/** Size of the protected TLV area in bytes. */
	uint16_t ih_protect_tlv_size;
	/** Size of the image body in bytes, without the header. */
	uint32_t ih_img_size;
	/** MCUboot image flags. */
	uint32_t ih_flags;
	/** Version of the image. */
	struct image_version ih_ver;
	uint32_t _pad1;
} __attribute__((packed));

/**
 * @brief Check whether an image header starts with the MCUboot image magic.
 *
 * @param hdr Image header to check.
 *
 * @retval true  if @p hdr starts with IRONSIDE_IMAGE_MAGIC.
 * @retval false otherwise.
 */
static inline bool ironside_image_header_valid(const volatile struct image_header *hdr)
{
	return hdr->ih_magic == (uint32_t)IRONSIDE_IMAGE_MAGIC;
}

/**
 * @brief Get the MCUboot header of the running App.
 *
 * The header is at the base of the slot that the App is built for.
 *
 * @returns Pointer to the header.
 */
static inline const volatile struct image_header *ironside_app_image_header(void)
{
	return (const volatile struct image_header *)(uintptr_t)IRONSIDE_IMAGE_OWN_SLOT_ADDR;
}

#endif /* IRONSIDE_CLIENT_IMAGE_H */
