/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_SERVICES_PLATFORM_H
#define IRONSIDE_CLIENT_SERVICES_PLATFORM_H

#include <stddef.h>
#include <stdint.h>

/**
 * @defgroup ironside_client_platform Platform services
 *
 * Operations on peripherals that IronSide TE keeps secure and that non-secure code cannot use
 * directly. The user guide lists the registers and fields that the register read and write calls
 * reach.
 * @{
 */

/** One register write for ironside_platform_mem_write(). */
struct ironside_client_platform_mem_write_pair {
	/** Absolute secure address of the register, 4-byte aligned. */
	uint32_t addr;
	/** Value to write. */
	uint32_t value;
};

/**
 * @brief Read @p count 32-bit registers at the secure addresses in @p addrs.
 *
 * @param addrs  Array of @p count absolute secure addresses, each 4-byte aligned.
 * @param values Receives @p count words. They are unchanged unless the call succeeds.
 * @param count  Number of registers to read. Must be non-zero.
 *
 * @retval 0                             on success.
 * @retval PSA_ERROR_NOT_PERMITTED       if a register is outside the read policy.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if the request is malformed.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_mem_read(const uint32_t *addrs, uint32_t *values, size_t count);

/**
 * @brief Write @p count register pairs in one call.
 *
 * A pair may target a UICR.OTP word, which is written only while it is erased. The UICR.OTP words
 * of the call are written first, then its registers. A value of 0xFFFFFFFF is not written, so the
 * word stays erased.
 *
 * @param pairs          Array of @p count pairs.
 * @param count          Number of pairs. Must be non-zero.
 * @param readback       Receives the value read back from each written register through the secure
 *                       alias, or NULL to skip the readback.
 * @param readback_count Number of readback slots. It may be less than @p count.
 *
 * @retval 0                             on success. All pairs are written.
 * @retval PSA_ERROR_NOT_PERMITTED       if a pair is refused. Nothing is applied.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if the request is malformed.
 * @retval PSA_ERROR_ALREADY_EXISTS      if a UICR.OTP word is not erased, or two pairs target the
 *                                       same word. Nothing is applied.
 * @retval PSA_ERROR_HARDWARE_FAILURE    if a UICR.OTP word does not read back as written. No
 *                                       register is written, but the other UICR.OTP words of the
 *                                       call might already be written.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_mem_write(const struct ironside_client_platform_mem_write_pair *pairs,
				    size_t count, uint32_t *readback, size_t readback_count);

/**
 * @brief Read one 32-bit register through the secure alias.
 *
 * @param addr  Absolute secure address of the register, 4-byte aligned.
 * @param value Receives the register value. It is unchanged unless the call succeeds.
 *
 * @returns The status of @ref ironside_platform_mem_read for one register.
 */
int32_t ironside_platform_reg_read(uint32_t addr, uint32_t *value);

/**
 * @brief Write one 32-bit register through the secure alias.
 *
 * @param addr     Absolute secure address of the register, 4-byte aligned.
 * @param value    Value to write.
 * @param readback Receives the value read back after the write, or NULL to skip the readback.
 *
 * @returns The status of @ref ironside_platform_mem_write for one pair.
 */
int32_t ironside_platform_reg_write(uint32_t addr, uint32_t value, uint32_t *readback);

/** RRAM power mode for ironside_platform_rram_power_mode_set(). */
enum ironside_platform_rram_power_mode {
	/** The RRAM powers off while idle, to save current. It is the mode at boot. */
	IRONSIDE_PLATFORM_RRAM_POWER_MODE_DEFAULT = 0,
	/** The RRAM stays in standby while idle, for a predictable NVM latency. */
	IRONSIDE_PLATFORM_RRAM_POWER_MODE_LOW_LATENCY = 1,
};

/**
 * @brief Select the RRAM power mode.
 *
 * @note The call is never refused with IRONSIDE_ERROR_CALL_IN_FLIGHT. See
 *       @ref ironside_client_calling_contract.
 *
 * @param mode Power mode to select.
 *
 * @retval 0                          on success.
 * @retval PSA_ERROR_INVALID_ARGUMENT if @p mode is unknown.
 */
int32_t ironside_platform_rram_power_mode_set(enum ironside_platform_rram_power_mode mode);

/**
 * @brief Write bytes to non-volatile memory.
 *
 * The NVM controller is secure-only, so this call is the only way for non-secure code to write
 * NVM. A non-secure store to NVM faults. The address and the length need no alignment.
 *
 * @note The write is not atomic. IronSide TE writes the range one 16-byte RRAM line at a time, in
 *       address order, and keeps the bytes of a line that are outside the range. A failure or a
 *       reset partway through leaves the lines before that point written and the lines after it
 *       unchanged.
 *
 * @param addr Destination address in NVM.
 * @param src  Bytes to write.
 * @param len  Number of bytes to write. Must be non-zero.
 *
 * @retval 0                             on success.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p len is 0 or the range wraps past the end of the
 *                                       address space.
 * @retval PSA_ERROR_NOT_PERMITTED       if the range is outside what the running image may write.
 * @retval PSA_ERROR_HARDWARE_FAILURE    if the NVM controller fails the write.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_nvm_write(uint32_t addr, const void *src, uint32_t len);

/**
 * @brief Enter System OFF.
 *
 * @note The call does not return on success.
 *
 * @retval PSA_ERROR_HARDWARE_FAILURE    if the device does not enter System OFF.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_system_off(void);

/** Reset type for ironside_platform_system_reset(). */
enum ironside_platform_reset_type {
	/** Soft reset through SYSRESETREQ. The boot report shows SREQ. */
	IRONSIDE_PLATFORM_RESET_SYSTEM = 0,
	/** CTRL-AP soft reset. The boot report shows CTRLAPSOFT. */
	IRONSIDE_PLATFORM_RESET_CTRLAP_SOFT = 1,
	/** CTRL-AP pin reset. The boot report shows CTRLAPPIN. */
	IRONSIDE_PLATFORM_RESET_CTRLAP_PIN = 2,
};

/**
 * @brief Reset the device.
 *
 * IronSide TE makes SYSRESETREQ secure-only, so NVIC_SystemReset() from non-secure code does not
 * reset the device and hangs. IronSide TE applies the nRF54L errata [63] workaround before every
 * reset it issues, then resets. Read the reset reason from the boot report, not from the
 * register.
 *
 * @note The call does not return on success.
 *
 * @param type Reset to issue.
 *
 * @retval PSA_ERROR_INVALID_ARGUMENT    if the request is malformed or @p type is unknown.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_system_reset(enum ironside_platform_reset_type type);

/**
 * @brief Trim the HFPLL against HFXO for nRF54L errata [30].
 *
 * @note Call it while HFXO runs, after each HFXO start or before each HFXO stop.
 * @note The HFPLL is less accurate during the call, so do not call it while the radio or another
 *       user needs HFXO accuracy.
 *
 * @retval 0                             on success.
 * @retval PSA_ERROR_BAD_STATE           if HFXO is not running or stops during the call. The trim
 *                                       is unchanged.
 * @retval PSA_ERROR_HARDWARE_FAILURE    if the HFPLL cannot be trimmed within tolerance. The trim
 *                                       may be left at the end of its range.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_hfpll_trim(void);

/** Glitch detector mode for ironside_platform_glitchdet_mode_set(). */
enum ironside_platform_glitchdet_mode {
	/** The detector is on only during calls, to save current. It is the mode at boot. */
	IRONSIDE_PLATFORM_GLITCHDET_MODE_DEFAULT = 0,
	/** The detector stays on between calls, also while idle or asleep, so calls skip its
	 *  startup wait.
	 */
	IRONSIDE_PLATFORM_GLITCHDET_MODE_ALWAYS_ON = 1,
};

/**
 * @brief Select the glitch detector mode.
 *
 * In the default mode, IronSide TE turns the glitch detector on for each call and waits about
 * 22 us for it to start before the service runs, except for
 * ironside_platform_rram_power_mode_set(). In the always-on mode, later calls skip that wait, and
 * the detector also covers the non-secure image. The detector then also stays on while the device
 * is idle or sleeps, where its current is significant.
 *
 * @note The call that selects the always-on mode still takes the wait.
 * @note A reset and ironside_platform_system_off() select the default mode.
 *
 * @param mode Glitch detector mode to select.
 *
 * @retval 0                             on success.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p mode is unknown.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_glitchdet_mode_set(enum ironside_platform_glitchdet_mode mode);

/**
 * @brief Read the glitch detector mode.
 *
 * @param mode Receives the glitch detector mode. It is unchanged unless the call succeeds.
 *
 * @retval 0                             on success.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p mode is NULL.
 * @retval PSA_ERROR_PROGRAMMER_ERROR    if the running IronSide TE does not offer this service.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_platform_glitchdet_mode_get(enum ironside_platform_glitchdet_mode *mode);

/** @} */

#endif /* IRONSIDE_CLIENT_SERVICES_PLATFORM_H */
