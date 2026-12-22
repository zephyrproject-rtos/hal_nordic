/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Reads a register of a peripheral that IronSide TE keeps secure, through the platform register
 * read service. A non-secure load from such a peripheral faults. None of the registers that
 * IronSide TE keeps secure is scratch space for a sample to write, so the sample only reads.
 *
 * The sample runs two steps:
 *  1. Read the CPU frequency that IronSide TE configured, from OSCILLATORS.PLL.CURRENTFREQ.
 *  2. Read an address in the UICR region of IronSide TE, which the service refuses.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/services/platform.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* OSCILLATORS.PLL.CURRENTFREQ at its secure alias. OSCILLATORS holds the per-die trims and the
 * analog setup that keep the part inside its rated envelope, so IronSide TE keeps it secure. A
 * non-secure build maps the NRF_* symbols to the non-secure alias. The service takes the address
 * verbatim, so it refuses the non-secure spelling.
 */
#define OSCILLATORS_PLL_CURRENTFREQ 0x50120804u
/* Frequency field of OSCILLATORS.PLL.CURRENTFREQ and its values. */
#define PLL_FREQ_MASK               0x3u
#define PLL_FREQ_CK128M             1u
#define PLL_FREQ_CK64M              3u

/* UICR region of IronSide TE that holds its keys. The service never hands out this address. */
#define UICR_IRONSIDE_ADDR 0x00FFD200u

int main(void)
{
	bool ok = true;
	uint32_t value = 0u;
	int32_t status = -1;

	integration_kit_uart_init();
	integration_kit_uart_puts("platform_cpu_freq: reading a secure register\r\n");

	/* The application is told its CPU frequency at build time and cannot otherwise confirm it. */
	status = ironside_platform_reg_read(OSCILLATORS_PLL_CURRENTFREQ, &value);
	integration_kit_uart_puts("  CPU frequency         = ");
	if (status == 0) {
		switch (value & PLL_FREQ_MASK) {
		case PLL_FREQ_CK128M:
			integration_kit_uart_puts("128 MHz");
			break;
		case PLL_FREQ_CK64M:
			integration_kit_uart_puts("64 MHz");
			break;
		default:
			integration_kit_uart_printf("unrecognised 0x%08x", (unsigned int)value);
			break;
		}
	}
	integration_kit_uart_printf("  (status %d)\r\n", (int)status);
	ok &= (status == 0);

	/* IronSide TE decides which registers it hands out, and the set varies by device. Handle a
	 * refusal, -133 (PSA_ERROR_NOT_PERMITTED), as a normal runtime outcome.
	 */
	status = ironside_platform_reg_read(UICR_IRONSIDE_ADDR, &value);
	integration_kit_uart_printf("  a register IronSide keeps to itself -> status %d"
				    "  (expected -133)\r\n",
				    (int)status);
	ok &= (status != 0);

	if (ok) {
		integration_kit_uart_puts(INTEGRATION_KIT_TEST_SUCCESS_LINE("platform_cpu_freq"));
	} else {
		integration_kit_uart_puts(INTEGRATION_KIT_TEST_FAIL_LINE);
	}
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("platform_cpu_freq"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
