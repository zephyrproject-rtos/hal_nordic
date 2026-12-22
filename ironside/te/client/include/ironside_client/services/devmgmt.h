/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_SERVICES_DEVMGMT_H
#define IRONSIDE_CLIENT_SERVICES_DEVMGMT_H

#include <stddef.h>
#include <stdint.h>

/**
 * @defgroup ironside_client_devmgmt Device management
 *
 * Two unrelated calls that are each one-shot. Closing the access port lasts for the life of the
 * device. The executable RAM region lasts until the next reset.
 *
 * - ironside_devmgmt_ap_protect() closes the non-secure access port, the device side of taking a
 *   product into production. No call reopens it. It is needed only when provisioning left the
 *   non-secure access port open.
 * - ironside_devmgmt_xram_region_define() defines APP-XRAM, the executable non-secure RAM window
 *   for RAM-resident code under W^X.
 * @{
 */

/**
 * @brief Define the APP-XRAM region, the executable non-secure RAM.
 *
 * The call takes @p size bytes off the end of the non-secure RAM as APP-XRAM. APP-RAM shrinks to
 * the rest below it, and the window becomes read and execute, so the App can no longer write it.
 * The window is never writable and executable at the same time.
 *
 * An App sets up APP-XRAM in two steps, and the order matters:
 *
 * 1. The App copies its RAM functions into the top of the non-secure RAM. Until the region is
 *    defined, the whole non-secure RAM is ordinary APP-RAM, so those bytes are plain writable
 *    data.
 * 2. The App calls ironside_devmgmt_xram_region_define(). The App can then call into the window,
 *    and nothing can rewrite it for the rest of the boot.
 *
 * Outside the Open and PRoT Provisioning states, the window is the only executable non-secure
 * RAM, so an App that never defines it has none. In those two states all non-secure RAM is
 * executable.
 *
 * nRF54L15 does not support APP-XRAM. There, the whole non-secure RAM is executable in every
 * lifecycle state, and the call is refused.
 *
 * @note The split is fixed for the rest of the boot. A second call is refused, and write access is
 *       never granted again.
 * @note The non-secure side must not access the window during the call.
 *
 * @param size APP-XRAM size in bytes. It must be non-zero, a multiple of 4 KiB, and small enough
 *             to leave a non-empty APP-RAM below it.
 *
 * @retval 0                             on success. The region is defined and executable.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p size is zero, misaligned or does not fit the
 *                                       non-secure RAM.
 * @retval PSA_ERROR_NOT_PERMITTED       if a region was already defined this boot.
 * @retval PSA_ERROR_NOT_SUPPORTED       if the part has no APP-XRAM (nRF54L15).
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_devmgmt_xram_region_define(uint32_t size);

/** Lock that ironside_devmgmt_ap_protect() engages. Both modes close the non-secure access port. */
enum ironside_devmgmt_approtect_mode {
	/** Permanent hardware close, which sets UICR.APPROTECT. */
	IRONSIDE_DEVMGMT_APPROTECT_HW_LOCK = 1,
	/** The port is closed by default, but an authenticated debug session (ADAC) can reopen
	 *  it.
	 */
	IRONSIDE_DEVMGMT_APPROTECT_AUTH_LOCK = 2,
};

/**
 * @brief Close the non-secure access port.
 *
 * Both modes engage the AUTH_LOCK latch, and the latch makes the call one-way. No call reopens the
 * port. Once the latch is set, every further call is refused with PSA_ERROR_NOT_PERMITTED and not
 * applied again, so the mode chosen first is the mode that the device keeps. The latch is in
 * write-once NVM, so a reset does not undo it.
 *
 * @warning The call is irreversible.
 * @warning IRONSIDE_DEVMGMT_APPROTECT_HW_LOCK does not work from a running App. The write to
 *          UICR.APPROTECT faults in IronSide TE instead of returning a status.
 *
 * @param mode Lock to engage.
 *
 * @retval 0                             on success. The port is closed and the latch is engaged.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p mode is not one of the two defined values, or the
 *                                       request is malformed.
 * @retval PSA_ERROR_NOT_PERMITTED       if AUTH_LOCK is already engaged. The port is closed, and
 *                                       nothing is written.
 * @retval PSA_ERROR_HARDWARE_FAILURE    if the latch does not read back as engaged after the
 *                                       write.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_devmgmt_ap_protect(enum ironside_devmgmt_approtect_mode mode);

/** @} */

#endif /* IRONSIDE_CLIENT_SERVICES_DEVMGMT_H */
