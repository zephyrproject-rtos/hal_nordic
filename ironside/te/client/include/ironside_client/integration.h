/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_INTEGRATION_H
#define IRONSIDE_CLIENT_INTEGRATION_H

/**
 * @defgroup ironside_client_calling_contract Calling contract and integration hooks
 *
 * These rules apply to every function in this client that calls IronSide TE.
 *
 * A call may be made from any non-secure thread or interrupt handler, but only one call may be in
 * flight. A second call returns IRONSIDE_ERROR_CALL_IN_FLIGHT without running, and the call
 * already in flight is unaffected. The exception is ironside_platform_rram_power_mode_set(). It is
 * never refused, so an interrupt handler can call it while another call is in flight.
 *
 * The client takes the lock below around every call. A thread that takes the lock therefore waits
 * for the call to return and is never refused. A caller that bypasses the lock, such as an
 * interrupt handler, can be refused. It must defer the work to a thread or retry later.
 *
 * Every call returns unless the non-secure image keeps it from returning. The exceptions are
 * ironside_platform_system_off() and ironside_platform_system_reset(), which do not return on
 * success. The non-secure image keeps a call from returning in these cases:
 *
 * - A non-secure handler that preempted the call never returns.
 * - The scheduler never resumes the calling thread.
 * - Code that preempted the call leaves an interrupt mask set.
 *
 * IronSide TE sets no time limit on a call.
 *
 * The user guide gives the rationale for these rules and the consequences of a call that does not
 * return.
 *
 * Each hook has a weak default that suffices for a single-threaded bare-metal image. An RTOS
 * overrides it with a strong definition in its own code.
 * @{
 */

/**
 * @brief Acquire the client lock.
 *
 * Override it with a blocking mutex. Bypass the mutex in both hooks alike in interrupt context
 * and before the scheduler starts, where the caller cannot block.
 *
 * The lock is mandatory if the RTOS can switch threads while a call is in flight. The RTOS must
 * then also save and restore the exception return value (EXC_RETURN) of a thread that is switched
 * out inside a call. Without that, the switch faults. A thread can skip the lock and be switched
 * out inside the refusal path. Non-secure state is then corrupted if that thread and the thread
 * that was switched out in the call are resumed out of order.
 *
 * Every other caller waits or is refused until the call of the lock holder returns. The holder
 * therefore should not be starved while it holds the lock. A priority ceiling on the holder
 * covers every case. Priority inheritance covers it only while another thread waits for the lock.
 * The recommended implementation is a mutex without a ceiling, with every higher-priority thread
 * kept short.
 *
 * @note The weak default is a no-op, which is correct for a single-threaded image. Override it
 *       when more than one non-secure caller makes secure calls.
 */
void ironside_client_lock_acquire(void);

/**
 * @brief Release the client lock that @ref ironside_client_lock_acquire took.
 */
void ironside_client_lock_release(void);

/** @} */

#endif /* IRONSIDE_CLIENT_INTEGRATION_H */
