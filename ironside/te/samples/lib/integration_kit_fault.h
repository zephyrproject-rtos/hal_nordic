/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Fault record printing for the application. The samples enable no non-secure fault handler, so
 * every CPU fault is taken to the secure side and IronSide TE resets the device. The application
 * learns of the fault only from the fault record in the boot report of the next boot, which it
 * reads with ironside_boot_report_get().
 */
#ifndef INTEGRATION_KIT_FAULT_H
#define INTEGRATION_KIT_FAULT_H

#include <integration_kit_uart.h>
#include <ironside_client/services/boot_report.h>
#include <stddef.h>

/**
 * @brief Print a fault record on the console and return.
 *
 * The output takes one of three shapes, so that no line carries fields that do not apply to it:
 *
 *   fault: none                        No fault is recorded, or none that IronSide TE describes.
 *   fault: mem addr=... access=...     A refused bus transaction, typically from a DMA engine,
 *                                      with no exception number, fault status or frame.
 *   fault: exc=... and 4 detail lines  A CPU exception, with the architectural fault status
 *                                      and the non-secure frame.
 *
 * The lines are indented. They always detail other output, such as the line that
 * @ref integration_kit_fault_handle prints or the rest of a boot report.
 *
 * @note Call integration_kit_uart_init() first. This function does not initialize the console.
 *
 * @param fault Fault record from the boot report, or NULL, which prints the same as no fault.
 */
static inline void integration_kit_fault_print(const struct ironside_fault_report *fault)
{
	if (fault == NULL || fault->present == 0U) {
		integration_kit_uart_puts("  fault: none\r\n");
		return;
	}

	/* A refused bus transaction is not an exception, so the processor fields below do not apply
	 * to it.
	 */
	if (fault->source == IRONSIDE_FAULT_SOURCE_MPC_MEMACCERR) {
		integration_kit_uart_printf(
			"  fault: mem addr=0x%x access=%s%s%s count=%u\r\n",
			(unsigned int)fault->mpc_address,
			(fault->mpc_access & IRONSIDE_FAULT_MPC_ACCESS_READ) ? "r" : "-",
			(fault->mpc_access & IRONSIDE_FAULT_MPC_ACCESS_WRITE) ? "w" : "-",
			(fault->mpc_access & IRONSIDE_FAULT_MPC_ACCESS_EXECUTE) ? "x" : "-",
			(unsigned int)fault->count);
		return;
	}

	integration_kit_uart_printf("  fault: exc=%u flags=0x%x count=%u\r\n",
				    (unsigned int)fault->exception, (unsigned int)fault->flags,
				    (unsigned int)fault->count);
	integration_kit_uart_printf("    cfsr=0x%x bfar=0x%x mmfar=0x%x sfsr=0x%x sfar=0x%x\r\n",
				    (unsigned int)fault->cfsr, (unsigned int)fault->bfar,
				    (unsigned int)fault->mmfar, (unsigned int)fault->sfsr,
				    (unsigned int)fault->sfar);
	integration_kit_uart_printf("    cfsr_ns=0x%x mmfar_ns=0x%x\r\n",
				    (unsigned int)fault->cfsr_ns, (unsigned int)fault->mmfar_ns);

	/* The PC in the frame is the address of the faulting instruction. A failed stacking leaves
	 * no frame, and zeros printed in its place would read as an address.
	 */
	if ((fault->flags & IRONSIDE_FAULT_FLAG_FRAME_UNAVAILABLE) != 0U) {
		integration_kit_uart_puts("    frame: unavailable (stacking failed)\r\n");
		return;
	}

	integration_kit_uart_printf("    frame: pc=0x%x lr=0x%x xpsr=0x%x sp=0x%x\r\n",
				    (unsigned int)fault->frame[6], (unsigned int)fault->frame[5],
				    (unsigned int)fault->frame[7], (unsigned int)fault->frame_sp);
	integration_kit_uart_printf("    r0=0x%x r1=0x%x r2=0x%x r3=0x%x r12=0x%x\r\n",
				    (unsigned int)fault->frame[0], (unsigned int)fault->frame[1],
				    (unsigned int)fault->frame[2], (unsigned int)fault->frame[3],
				    (unsigned int)fault->frame[4]);
}

/**
 * @brief Print a fault record and park the CPU if it holds a fault.
 *
 * On a boot that did not follow a fault, the function prints nothing and returns.
 *
 * Parking keeps the cause on the console and the device still. That suits a sample, not a
 * product. Continuing would run the code that just faulted. IronSide TE delivers a fault record
 * on one boot only, so a second fault would reboot the device without the evidence of the first.
 * An application that must stay available counts the faults instead, degrades, or requests a
 * boot into IronSide DFU, as the dfu_enter sample does.
 *
 * @note Call it once, at the top of main() after integration_kit_uart_init(). The fault record
 *       describes the previous boot, so there is nothing to poll.
 * @note The function does not return when @p fault holds a fault.
 *
 * @param fault Fault record from the boot report, or NULL, which counts as no fault.
 */
static inline void integration_kit_fault_handle(const struct ironside_fault_report *fault)
{
	if (fault == NULL || fault->present == 0U) {
		return;
	}

	/* This line has no "fault:" prefix. It states a decision of the application, and the prefix
	 * marks the lines of the fault record that follow.
	 */
	integration_kit_uart_puts(
		"ironside: the previous boot ended in a fault; stopping here\r\n");
	integration_kit_fault_print(fault);

	for (;;) {
		__asm__ volatile("wfi");
	}
}

#endif /* INTEGRATION_KIT_FAULT_H */
