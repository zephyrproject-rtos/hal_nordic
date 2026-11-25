/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Prints the versions of the running images. The boot report holds the versions of IROT, UROT,
 * the main image and the alternative image, the update flags, the boot decision and the fault record of the
 * previous boot.
 *
 * The sample runs two steps:
 *  1. Print the version of this image from its MCUboot header.
 *  2. Print the boot report.
 */

#include <integration_kit_fault.h>
#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/services/boot_report.h>
#include <ironside_client/image.h>
#include <stddef.h>
#include <stdint.h>

/* Version spelling vMAJ.MIN.PATCH+TWEAK. Host scripts parse the console output in this spelling. */
#define VER_FMT "v%u.%u.%u+%u"
#define VER_ARGS(v)                                                                \
	(unsigned int)(v).major, (unsigned int)(v).minor, (unsigned int)(v).patch, \
		(unsigned int)(v).tweak

static void print_own_version(void)
{
	const volatile struct image_header *hdr = ironside_app_image_header();

	if (!ironside_image_header_valid(hdr)) {
		integration_kit_uart_puts(
			"app_version: no MCUboot header at App slot (unsigned image?)\r\n");
		integration_kit_uart_puts(INTEGRATION_KIT_TEST_FAIL_LINE);
		integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("app_version"));
		for (;;) {
			__asm__ volatile("wfi");
		}
	}

	integration_kit_uart_printf("app_version: " VER_FMT "\r\n",
				    (unsigned int)hdr->ih_ver.iv_major,
				    (unsigned int)hdr->ih_ver.iv_minor,
				    (unsigned int)hdr->ih_ver.iv_revision,
				    (unsigned int)hdr->ih_ver.iv_build_num);
}

static void print_boot_report(void)
{
	struct ironside_boot_report r;
	size_t report_length = 0U;

	/* The boot report is in secure RAM, so the application fetches it through IronSide TE
	 * instead of reading it directly.
	 */
	if (ironside_boot_report_get(&r, sizeof(r), &report_length) != 0) {
		integration_kit_uart_puts("boot report: absent\r\n");
		return;
	}

	/* One compatibility check covers the whole boot report. A short length means that this
	 * build is newer than the IronSide TE on the device, so no field past the length was
	 * written. Even a zero in such a field is a claim, such as a fault.present of 0 for a clean
	 * previous boot, so the sample prints none of the fields.
	 */
	if (report_length != sizeof(r)) {
		integration_kit_uart_printf("boot report: short (%u of %u bytes)\r\n",
					    (unsigned int)report_length, (unsigned int)sizeof(r));
		return;
	}

	integration_kit_uart_printf("boot report: irot " VER_FMT "  urot " VER_FMT "  app " VER_FMT
				    "  altimage " VER_FMT "\r\n",
				    VER_ARGS(r.irot_version), VER_ARGS(r.urot_version),
				    VER_ARGS(r.app_version), VER_ARGS(r.altimage_version));

	integration_kit_uart_printf("  flags: update_applied=%u target=0x%x update_status=%u\r\n",
				    (unsigned int)r.update_applied, (unsigned int)r.update_target,
				    (unsigned int)r.update_status);

	integration_kit_uart_printf("  boot: image=%u alt_reason=%u lcs=0x%x\r\n",
				    (unsigned int)r.booted_image, (unsigned int)r.alt_reason,
				    (unsigned int)r.lifecycle);

	/* An application built for another key slot reservation would not reach this line. */
	integration_kit_uart_printf("  ram: ns=0x%x size=0x%x\r\n", (unsigned int)r.ram_ns.addr,
				    (unsigned int)r.ram_ns.size);

	/* The sample reports the fault record and continues to its markers. A sample that must not
	 * continue after a fault uses integration_kit_fault_handle() instead.
	 */
	integration_kit_fault_print(&r.fault);
}

int main(void)
{
	integration_kit_uart_init();
	print_own_version();
	print_boot_report();

	integration_kit_uart_puts(INTEGRATION_KIT_TEST_SUCCESS_LINE("app_version"));
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE("app_version"));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
