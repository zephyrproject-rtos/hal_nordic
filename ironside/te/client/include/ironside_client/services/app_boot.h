/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_SERVICES_APP_BOOT_H
#define IRONSIDE_CLIENT_SERVICES_APP_BOOT_H

#include <stdint.h>

/**
 * @defgroup ironside_client_app_boot App boot
 *
 * IronSide TE boots the App from the active slot and changes the active slot only when a non-secure
 * image requests it. ironside_app_slot_request() stores a request, a permanent switch or one trial
 * boot, for the next boot that runs the main image. A boot that runs the alternative image keeps
 * the request. IronSide TE validates the requested image at that boot and refuses it if it does not
 * pass. An App that boots on trial must call ironside_app_trial_confirm() to keep its slot. If it
 * does not, the next boot ends the trial. IronSide TE then boots the active slot again, or the
 * alternative image with IRONSIDE_ALT_REASON_TRIAL_FAILED when the image on trial is in the active
 * slot. A trial of the active slot that is not confirmed with ironside_app_trial_confirm(), or that
 * IronSide TE refuses because the image does not validate, marks the active slot failed. Every
 * later boot runs the alternative image with IRONSIDE_ALT_REASON_TRIAL_FAILED until the active slot
 * changes or a permanent request for it is accepted. An updater can therefore take several boots to
 * restore or replace the image before the App boots.
 *
 * Before it boots any image, IronSide TE ratchets the rollback counter of the App up to the counter
 * of the valid image in the active slot and revokes older key generations, whichever image it then
 * boots. For an image that waits for its trial, or whose trial has failed, IronSide TE does
 * neither. For a confirmed trial image, it does both on the next boot.
 *
 * The boot report gives the active slot, whether the App booted on trial, and what the boot did
 * with the stored request (IRONSIDE_SLOT_REQUEST_*). ironside_app_slot_state_get() reads the
 * active slot and the stored request as they are now, including a request made after the boot.
 *
 * IronSide TE never copies an App. An updater does.
 * @{
 */

/** Request mode that makes the slot the active slot at the next boot that runs the App. */
#define IRONSIDE_APP_SLOT_PERMANENT    1U
/** Request mode that boots the slot once, on trial, at the next boot that runs the App. */
#define IRONSIDE_APP_SLOT_TRIAL        2U
/** Value of @ref ironside_app_slot_state::request while the App runs on trial and has not
 *  confirmed the trial.
 */
#define IRONSIDE_APP_SLOT_ON_TRIAL     3U
/** Value of @ref ironside_app_slot_state::request after a trial of the active slot failed, with no
 *  request stored. The alternative image boots until the active slot changes or a permanent request
 *  for it is accepted.
 */
#define IRONSIDE_APP_SLOT_TRIAL_FAILED 4U

/** Bit of @ref ironside_app_slot_state::flags that is set when the active slot failed its trial.
 *  It stays set while a request is stored, and @ref ironside_app_slot_state::request then reports
 *  the request instead of IRONSIDE_APP_SLOT_TRIAL_FAILED.
 */
#define IRONSIDE_APP_SLOT_FLAG_ACTIVE_FAILED (1U << 0)

/** The stored App boot state. */
struct ironside_app_slot_state {
	/** The active slot, 0 or 1. */
	uint32_t active_slot;
	/** The stored request: 0 for none, IRONSIDE_APP_SLOT_PERMANENT, IRONSIDE_APP_SLOT_TRIAL,
	 *  IRONSIDE_APP_SLOT_ON_TRIAL or IRONSIDE_APP_SLOT_TRIAL_FAILED.
	 */
	uint32_t request;
	/** The slot of the request, 0 or 1. It is the active slot with
	 *  IRONSIDE_APP_SLOT_TRIAL_FAILED, and 0 without a request.
	 */
	uint32_t request_slot;
	/** IRONSIDE_APP_SLOT_FLAG_* bits. */
	uint32_t flags;
};

/**
 * @brief Request the App slot for the next boot that runs the App.
 *
 * The request replaces a stored request, a failed trial included. A permanent request for the
 * active slot withdraws the stored request. The call does not reset the device and does not check
 * the image in the slot.
 *
 * A swap updater requests a trial of slot 0 before it writes slot 0, so that a reset partway
 * through leads to a trial boot. After that trial fails, the updater swaps the previous App back
 * and then requests slot 0 permanently.
 *
 * @param slot Slot to request, 0 or 1. Slot 1 needs a size in the partition layout.
 * @param mode Request mode, IRONSIDE_APP_SLOT_PERMANENT or IRONSIDE_APP_SLOT_TRIAL.
 *
 * @retval 0                             on success. The request is stored.
 * @retval PSA_ERROR_NOT_PERMITTED       if the App runs on trial. Until the next boot, only
 *                                       ironside_app_trial_confirm() is accepted.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p slot or @p mode is not valid.
 * @retval PSA_ERROR_STORAGE_FAILURE     if the request could not be stored.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_app_slot_request(uint32_t slot, uint32_t mode);

/**
 * @brief End the trial of the running App and make its slot the active slot.
 *
 * The call succeeds and changes nothing when the App does not run on trial. The rollback counter
 * of the App rises to that of the confirmed image at the next boot, whichever image it boots.
 *
 * @retval 0                             on success, or if the App does not run on trial.
 * @retval PSA_ERROR_STORAGE_FAILURE     if the confirmation could not be stored.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_app_trial_confirm(void);

/**
 * @brief Read the active slot and the stored request.
 *
 * A request stays stored until a boot that runs the App by the normal path settles it, so the state
 * read during an alternative image boot is what the next such boot applies. A failed trial stays
 * stored until a request replaces it.
 *
 * @param state Receives the state. It is unchanged on failure.
 *
 * @retval 0                             on success. @p state holds the state.
 * @retval PSA_ERROR_STORAGE_FAILURE     if the device holds no readable boot state.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_app_slot_state_get(struct ironside_app_slot_state *state);

/** @} */

#endif /* IRONSIDE_CLIENT_SERVICES_APP_BOOT_H */
