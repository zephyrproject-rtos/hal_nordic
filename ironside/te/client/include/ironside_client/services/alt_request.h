/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_SERVICES_ALT_REQUEST_H
#define IRONSIDE_CLIENT_SERVICES_ALT_REQUEST_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup ironside_client_alt_request Alternative image request
 *
 * With this API, a non-secure image asks IronSide TE to boot the alternative image instead of the
 * main image on the next boot.
 *
 * IronSide TE keeps the request in reset-persistent state of its own and consumes it on the next
 * boot, so the request is one-shot. The boot after that selects the image by the normal rules.
 *
 * Setting the request does not reset the device. The caller chooses when to hand over, then
 * resets the device through ironside_platform_system_reset().
 *
 * IronSide TE can decline to boot the alternative image when the conditions for booting it are not
 * met, so a request is a preference, not a guarantee.
 * @{
 */

/**
 * @brief Ask IronSide TE to boot the alternative image on the next boot.
 *
 * A request while a request is pending succeeds and changes nothing. The call does not reset the
 * device.
 *
 * @retval 0                             on success. The request is pending.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_alt_request_set(void);

/**
 * @brief Withdraw a pending alternative image request.
 *
 * Clearing when nothing is pending succeeds. A caller withdraws a request when the reason for it
 * went away before the reset, or to make sure that no request is left behind.
 *
 * @retval 0                             on success. No request is pending.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_alt_request_clear(void);

/**
 * @brief Read whether an alternative image request is pending.
 *
 * The call reads the request that the next boot consumes, without consuming it.
 *
 * @param pending Receives true if a request is pending, and false otherwise. Must not be NULL.
 *
 * @retval 0                             on success. @p pending is written.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p pending is not writable non-secure memory.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_alt_request_get(bool *pending);

/** @} */

#endif /* IRONSIDE_CLIENT_SERVICES_ALT_REQUEST_H */
