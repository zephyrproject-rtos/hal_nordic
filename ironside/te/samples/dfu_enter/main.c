/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Hands the device over to IronSide DFU with a DFU-entry request and a reset. An application does
 * this when it needs recovery instead of an update in place. For example, a host asks for an update, a
 * self-check fails or a user holds a button through boot. An automated run cannot judge an
 * application that resets into another image, so the sample is not an automated test. Flash any
 * other sample to get the board out of IronSide DFU.
 */

#include <integration_kit_uart.h>
#include <ironside_client/psa/error.h>
#include <ironside_client/services/alt_request.h>
#include <ironside_client/services/platform.h>
#include <stdbool.h>
#include <stdint.h>

static __attribute__((noreturn)) void park(void)
{
	for (;;) {
		__asm__ volatile("wfi");
	}
}

int main(void)
{
	bool pending = false;
	int32_t status = PSA_ERROR_GENERIC_ERROR;

	integration_kit_uart_init();
	integration_kit_uart_puts("dfu_enter: handing the device over to IronSide DFU\r\n");

	/* Setting the request is idempotent, so this read is optional. It shows how an application
	 * reports a pending request, and it is the only alternative image request call that takes an argument.
	 */
	status = ironside_alt_request_get(&pending);
	integration_kit_uart_printf("  request already pending = %s  (status %d)\r\n",
				    pending ? "yes" : "no", (int)status);

	if (status != 0) {
		/* Without the service, a reset would boot the same application again. */
		integration_kit_uart_puts("  service unavailable - not resetting\r\n");
		park();
	}

	status = ironside_alt_request_set();
	integration_kit_uart_printf("  requesting the alternative image (status %d)\r\n",
				    (int)status);
	if (status != 0) {
		integration_kit_uart_puts("  request refused - not resetting\r\n");
		park();
	}

	/* If the request did not take, the sample says so and parks instead of rebooting into the
	 * same application.
	 */
	(void)ironside_alt_request_get(&pending);
	if (!pending) {
		integration_kit_uart_puts("  request did not stick - not resetting\r\n");
		park();
	}

	/* The reset reason of this reset, SREQ, is not an alternative image trigger. Only the request diverts the
	 * next boot.
	 */
	integration_kit_uart_puts("  resetting; the next banner should be IronSide DFU\r\n");
	(void)ironside_platform_system_reset(IRONSIDE_PLATFORM_RESET_SYSTEM);
	integration_kit_uart_puts("  reset refused\r\n");

	park();
}
