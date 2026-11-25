/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* ABI that every service header is built on: the secure gateway entry, the service handles, the
 * call layout and the one call point. A non-secure image includes a service header, never this
 * one.
 */

#ifndef IRONSIDE_CLIENT_INTERNAL_CLIENT_H
#define IRONSIDE_CLIENT_INTERNAL_CLIENT_H

#include <stddef.h>
#include <stdint.h>
#include <ironside_client/error.h>
#include <ironside_client/integration.h>

/** Address of the one secure gateway entry of IronSide TE, which uses the Cortex-M Security
 *  Extensions (CMSE). IronSide TE dispatches every service behind it by the handle in the first
 *  argument. The IRONSIDE_CLIENT_HANDLE_VALUES bit of the handle says how the other three
 *  arguments are read. A service that takes IO vectors (bit clear) gets the address of a struct
 *  ironside_client_call_vectors in arg0 and zero in arg1 and arg2. A service whose arguments fit
 *  in registers (bit set) gets them as plain values.
 */
#define IRONSIDE_CLIENT_ENTRY_ADDR 0x00021000u

/** Signature of the secure gateway entry that IRONSIDE_CLIENT_ENTRY points to. */
typedef int32_t (*ironside_client_entry_fn)(int32_t handle, uint32_t arg0, uint32_t arg1,
					    uint32_t arg2);

/** The secure gateway entry as a callable pointer, with the Thumb bit set. */
#define IRONSIDE_CLIENT_ENTRY ((ironside_client_entry_fn)(IRONSIDE_CLIENT_ENTRY_ADDR | 1u))

/** Set in the handle of a service that takes its arguments as plain values. */
#define IRONSIDE_CLIENT_HANDLE_VALUES (0x00008000)

/* Service handles. The set is append-only, and a handle is never renumbered. */

/** Handle of the device management service. */
#define IRONSIDE_DEVMGMT_HANDLE (0x40000200)

/** Handle of the PSA Crypto service. */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HANDLE (0x40000100)

/** Handle of the PSA Initial Attestation service. */
#define IRONSIDE_CLIENT_PSA_INITIAL_ATTEST_HANDLE (0x40000300)

/** Handle of ironside_boot_report_get(). */
#define IRONSIDE_CLIENT_BOOT_REPORT_HANDLE (0x40000400)

/** Handle of ironside_platform_nvm_write(). */
#define IRONSIDE_CLIENT_PLATFORM_IOCTL_NVM_WRITE_HANDLE (0x40000502)

/** Handle of ironside_platform_mem_read(). */
#define IRONSIDE_CLIENT_PLATFORM_IOCTL_MEM_READ_HANDLE  (0x40000506)
/** Handle of ironside_platform_mem_write(). */
#define IRONSIDE_CLIENT_PLATFORM_IOCTL_MEM_WRITE_HANDLE (0x40000507)

/** Handle of ironside_platform_rram_power_mode_set(). */
#define IRONSIDE_CLIENT_PLATFORM_RRAMC_LOWPOWERCONFIG_HANDLE (0x40008500)

/** Handle of ironside_platform_system_off(). */
#define IRONSIDE_CLIENT_PLATFORM_SYSTEM_OFF_HANDLE (0x40008501)

/** Handle of ironside_platform_system_reset(). */
#define IRONSIDE_CLIENT_PLATFORM_SYSTEM_RESET_HANDLE (0x40008502)

/** Handle of ironside_platform_hfpll_trim(). */
#define IRONSIDE_CLIENT_PLATFORM_HFPLL_TRIM_HANDLE (0x40008503)

/** Handle of ironside_platform_glitchdet_mode_set(). */
#define IRONSIDE_CLIENT_PLATFORM_GLITCHDET_MODE_SET_HANDLE (0x40008504)

/** Handle of ironside_platform_glitchdet_mode_get(). */
#define IRONSIDE_CLIENT_PLATFORM_GLITCHDET_MODE_GET_HANDLE (0x40008505)

/** Handle of the alternative image request service. */
#define IRONSIDE_CLIENT_ALT_REQ_HANDLE (0x40000700)

/** Handle of the App boot service. */
#define IRONSIDE_CLIENT_APP_BOOT_HANDLE (0x40000800)

/* Wire layout. Fields are only appended, never reordered or resized. */

/** One IO vector: a buffer and its length in bytes. */
struct ironside_client_iovec {
	/** Buffer. */
	const void *base;
	/** Length of the buffer in bytes. */
	size_t len;
};

/** The IO vectors of a call; the entry's arg0 holds the address of one. */
struct ironside_client_call_vectors {
	/** Input vectors. */
	const struct ironside_client_iovec *in_vec;
	/** Number of input vectors. */
	size_t in_len;
	/** Output vectors. IronSide TE updates the .len of each on return. */
	struct ironside_client_iovec *out_vec;
	/** Number of output vectors. */
	size_t out_len;
};

/** One call to a service that takes IO vectors: the service handle and the fields of struct
 *  ironside_client_call_vectors.
 */
struct ironside_client_call_params {
	/** Service handle. */
	int32_t handle;
	/** Input vectors. */
	const struct ironside_client_iovec *in_vec;
	/** Number of input vectors. */
	size_t in_len;
	/** Output vectors. */
	struct ironside_client_iovec *out_vec;
	/** Number of output vectors. */
	size_t out_len;
};

/**
 * @brief Call an IronSide TE secure service that takes IO vectors.
 *
 * @param params The service and its IO vectors.
 *
 * @returns The status of the service, 0 on success or a negative PSA error code.
 */
int32_t ironside_client_call(const struct ironside_client_call_params *params);

/**
 * @brief Call an IronSide TE secure service that takes its arguments as plain values.
 *
 * The function is inline, so a caller that passes constants keeps nothing in a register across
 * the lock hooks.
 *
 * @param handle The service.
 * @param arg0   First argument, 0 for a service that takes none.
 * @param arg1   Second argument, 0 for a service that takes fewer.
 * @param arg2   Third argument, 0 for a service that takes fewer.
 *
 * @returns The status of the service, 0 on success or a negative PSA error code.
 */
__attribute__((always_inline)) static inline int32_t
ironside_client_call_values(int32_t handle, uint32_t arg0, uint32_t arg1, uint32_t arg2)
{
	int32_t status = PSA_ERROR_GENERIC_ERROR;

	ironside_client_lock_acquire();
	status = IRONSIDE_CLIENT_ENTRY(handle, arg0, arg1, arg2);
	ironside_client_lock_release();

	return status;
}

#endif /* IRONSIDE_CLIENT_INTERNAL_CLIENT_H */
