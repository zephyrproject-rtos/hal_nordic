/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Runs code on the FLPR, the VPR core, and gives it a pin to drive. GPIO.PIN_CNF[n].CTRLSEL, which
 * hands a pin to the VPR, accepts a write only from a secure transaction. A non-secure store to it
 * is dropped without a fault or an error, and the field reads back as 0.
 *
 * The sample runs three steps:
 *  1. Select the VPR with a non-secure store, start the FLPR, and check that the pad stays low.
 *  2. Request the selection from IronSide TE and check that the pad follows the FLPR.
 *  3. Stop the FLPR and return the pad to the GPIO block.
 */

#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <ironside_client/layout.h>
#include <ironside_client/psa/error.h>
#include <ironside_client/services/platform.h>
#include <nrf.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Secure alias of GPIO.PIN_CNF[n] for an absolute pin, or 0 for a port that the part lacks. The
 * platform service takes secure addresses.
 */
static uint32_t pin_cnf_addr(uint32_t pin)
{
	uint32_t port = pin / 32U;
	uint32_t idx = pin % 32U;
	uint32_t base = 0U;

	switch (port) {
	case 0:
		base = NRF_P0_S_BASE;
		break;
	case 1:
		base = NRF_P1_S_BASE;
		break;
#if defined(NRF_P2_S_BASE)
	case 2:
		base = NRF_P2_S_BASE;
		break;
#endif
#if defined(NRF_P3_S_BASE)
	case 3:
		base = NRF_P3_S_BASE;
		break;
#endif
	default:
		return 0U;
	}

	return base + offsetof(NRF_GPIO_Type, PIN_CNF) + (idx * sizeof(uint32_t));
}

static int32_t pin_ctrlsel_set(uint32_t pin, uint32_t ctrlsel, uint32_t *applied)
{
	uint32_t addr = pin_cnf_addr(pin);
	uint32_t value = (ctrlsel << GPIO_PIN_CNF_CTRLSEL_Pos) & GPIO_PIN_CNF_CTRLSEL_Msk;
	uint32_t readback = 0U;
	int32_t rc = PSA_ERROR_GENERIC_ERROR;

	if (addr == 0U) {
		return -133;
	}

	rc = ironside_platform_reg_write(addr, value, &readback);
	if (rc == 0 && applied != NULL) {
		*applied = (readback & GPIO_PIN_CNF_CTRLSEL_Msk) >> GPIO_PIN_CNF_CTRLSEL_Pos;
	}

	return rc;
}

#define SAMPLE_NAME "vpr_launch"

#include "vpr_pad.h"

/* Port of the pad, taken from PAD_PORT instead of a second test of the part. */
#if PAD_PORT == 2
#define PAD_REG NRF_P2
#else
#define PAD_REG NRF_P1
#endif /* PAD_PORT == 2 */

/* Absolute pin number, as the MDK, nrfx and the platform service number pins. */
#define PIN ((PAD_PORT * 32U) + PAD_PIN)

/* Mailbox shared with the FLPR code. Both sides take its address from the client layout. The
 * application linker script always reserves the APP-XRAM window at the top of non-secure RAM.
 * This image defines no APP-XRAM region, so both sides can name the window without a linker
 * section. Word 0 holds the FLPR state and word 1 the next request of the application.
 */
#define MBOX       ((volatile uint32_t *)(uintptr_t)IRONSIDE_RAM_XRAM_ADDR)
/* FLPR state "VPRL", which says that the VIO drives the pad high. */
#define MBOX_HIGH  0x5650524CUL
/* FLPR state "VLOW", which says that the VIO drives the pad low. */
#define MBOX_LOW   0x564C4F57UL
#define ACK_GO_LOW 1UL

/* Spin count after which a stuck FLPR fails the test instead of hanging it. A running FLPR
 * answers within microseconds.
 */
#define SPIN_LIMIT 2000000UL

/* flpr_stub[], the FLPR code that the build assembles for this part with the RISC-V toolchain. */
#include "flpr_stub.inc"

static bool wait_mbox(uint32_t want)
{
	for (uint32_t i = 0; i < SPIN_LIMIT; i++) {
		if (MBOX[0] == want) {
			return true;
		}
	}

	return false;
}

static unsigned pad_level(void)
{
	return (PAD_REG->IN >> PAD_PIN) & 1U;
}

#if defined(VPR_VPRSTATUS_CPUSTATUS_Msk)
static uint32_t flpr_cpu_status(void)
{
	return (NRF_VPR00->VPRSTATUS & VPR_VPRSTATUS_CPUSTATUS_Msk) >> VPR_VPRSTATUS_CPUSTATUS_Pos;
}

static bool flpr_is_running(void)
{
	return flpr_cpu_status() == VPR_VPRSTATUS_CPUSTATUS_RUNNING;
}

static bool flpr_is_waiting(void)
{
	return flpr_cpu_status() == VPR_VPRSTATUS_CPUSTATUS_WAITING;
}
#else
/* The nRF54L15 MDK has no VPRSTATUS, so the FLPR state cannot be read back. The FLPR code parks
 * in WFI right after its last mailbox write. These functions wait long enough for that and report
 * the state as unknown, 0xFF.
 */
static uint32_t flpr_cpu_status(void)
{
	return 0xFFU;
}

static bool flpr_is_running(void)
{
	for (volatile uint32_t i = 0; i < SPIN_LIMIT; i++) {
		/* Wait for the FLPR to reach WFI. */
	}

	return false;
}

static bool flpr_is_waiting(void)
{
	for (volatile uint32_t i = 0; i < SPIN_LIMIT; i++) {
		/* Wait for the FLPR to reach WFI. */
	}

	return true;
}
#endif /* defined(VPR_VPRSTATUS_CPUSTATUS_Msk) */

/* CPURUN only selects the state that the FLPR takes after a core reset, so clearing it leaves a
 * running FLPR running. Once the FLPR code sleeps, a core reset through NDMRESET of the debug
 * module brings the FLPR back stopped. The function returns false if the FLPR is not in the
 * WAITING state afterwards.
 */
static bool stop_flpr(void)
{
	uint32_t i = 0U;

	NRF_VPR00->CPURUN = (VPR_CPURUN_EN_Stopped << VPR_CPURUN_EN_Pos);

	for (i = 0; i < SPIN_LIMIT; i++) {
		if (!flpr_is_running()) {
			break;
		}
	}

	if (i == SPIN_LIMIT) {
		return false;
	}

	NRF_VPR00->DEBUGIF.DMCONTROL =
		(VPR_DEBUGIF_DMCONTROL_NDMRESET_Active << VPR_DEBUGIF_DMCONTROL_NDMRESET_Pos) |
		(VPR_DEBUGIF_DMCONTROL_DMACTIVE_Enabled << VPR_DEBUGIF_DMCONTROL_DMACTIVE_Pos);
	NRF_VPR00->DEBUGIF.DMCONTROL =
		(VPR_DEBUGIF_DMCONTROL_NDMRESET_Inactive << VPR_DEBUGIF_DMCONTROL_NDMRESET_Pos) |
		(VPR_DEBUGIF_DMCONTROL_DMACTIVE_Disabled << VPR_DEBUGIF_DMCONTROL_DMACTIVE_Pos);

	for (i = 0; i < SPIN_LIMIT; i++) {
		if (flpr_is_waiting()) {
			return true;
		}
	}

	return false;
}

int main(void)
{
	bool ok = true;

	integration_kit_uart_init();
	integration_kit_uart_printf("vpr_launch: run code on the FLPR and give it P%u.%02u\r\n",
				    (unsigned)PAD_PORT, (unsigned)PAD_PIN);

	/* The input buffer stays connected, so IN reads back the level of the pad whoever drives it.
	 * The pad starts low, so a leftover level cannot pass for the FLPR raising it.
	 */
	PAD_REG->PIN_CNF[PAD_PIN] = (GPIO_PIN_CNF_DIR_Output << GPIO_PIN_CNF_DIR_Pos) |
				    (GPIO_PIN_CNF_INPUT_Connect << GPIO_PIN_CNF_INPUT_Pos);
	PAD_REG->OUTCLR = (1UL << PAD_PIN);

	MBOX[0] = 0;
	MBOX[1] = 0;

	/* 1. Select the VPR with a non-secure store, as if the field belonged to the application.
	 * The hardware drops the store.
	 */
	integration_kit_uart_puts("  1. the App selects the VPR on the pad itself\r\n");
	PAD_REG->PIN_CNF[PAD_PIN] |= (GPIO_PIN_CNF_CTRLSEL_VPR << GPIO_PIN_CNF_CTRLSEL_Pos);

	/* VPR00 is non-secure, so the application starts the FLPR with plain register writes. The
	 * FLPR runs its code in place from the NVM slot of the application, so nothing is copied.
	 */
	NRF_VPR00->INITPC = (uint32_t)(uintptr_t)flpr_stub;
	NRF_VPR00->CPURUN = (VPR_CPURUN_EN_Running << VPR_CPURUN_EN_Pos);

	if (!wait_mbox(MBOX_HIGH)) {
		integration_kit_uart_printf("     FAIL: the FLPR never reported in "
					    "(INITPC=0x%08x, mbox=0x%08x)\r\n",
					    (unsigned)NRF_VPR00->INITPC, (unsigned)MBOX[0]);
		ok = false;
	} else if (pad_level() != 0U) {
		integration_kit_uart_puts(
			"     FAIL: the pad followed the FLPR with no request made\r\n");
		ok = false;
	} else {
		integration_kit_uart_puts(
			"     the FLPR runs and drives its VIO high, and the pad "
			"stays low\r\n"
			"     -> the App's own CTRLSEL write did nothing, silently\r\n");
	}

	/* 2. Request the selection from IronSide TE, then let the FLPR move the pad. */
	integration_kit_uart_puts("  2. ask IronSide for the same selection\r\n");
	uint32_t applied = 0xFFFFFFFFu;
	int32_t rc = pin_ctrlsel_set(PIN, GPIO_PIN_CNF_CTRLSEL_VPR, &applied);

	integration_kit_uart_printf("     ctrlsel_set(VPR) -> status %d, selection now %u\r\n",
				    (int)rc, (unsigned)applied);

	if (rc != 0 || applied != GPIO_PIN_CNF_CTRLSEL_VPR) {
		integration_kit_uart_puts("     FAIL: the request did not apply the selection\r\n");
		ok = false;
	} else if (pad_level() != 1U) {
		integration_kit_uart_puts(
			"     FAIL: pad did not go high when the VPR took the pad\r\n");
		ok = false;
	} else {
		integration_kit_uart_puts("     the pad is high: the VPR has it\r\n");

		/* The pad now follows the FLPR. Ask the FLPR to drive it low. */
		MBOX[1] = ACK_GO_LOW;
		if (!wait_mbox(MBOX_LOW)) {
			integration_kit_uart_puts("     FAIL: the FLPR did not acknowledge\r\n");
			ok = false;
		} else if (pad_level() != 0U) {
			integration_kit_uart_puts(
				"     FAIL: pad stayed high after the FLPR drove it "
				"low\r\n");
			ok = false;
		} else {
			integration_kit_uart_puts(
				"     and it went low again with the FLPR's next VIO "
				"write\r\n");
		}
	}

	/* Stop the FLPR and return the pad to the GPIO block. An application that leaves a core
	 * running and a pad routed elsewhere hands the next image a machine it did not configure.
	 */
	if (stop_flpr()) {
		integration_kit_uart_puts("  FLPR stopped\r\n");
	} else {
		integration_kit_uart_printf("  FAIL: the FLPR did not stop (CPUSTATUS=%u)\r\n",
					    (unsigned)flpr_cpu_status());
		ok = false;
	}
	(void)pin_ctrlsel_set(PIN, GPIO_PIN_CNF_CTRLSEL_GPIO, NULL);
	integration_kit_uart_puts("  pad returned to the GPIO block\r\n");

	if (ok) {
		integration_kit_uart_puts(INTEGRATION_KIT_TEST_SUCCESS_LINE(SAMPLE_NAME));
	} else {
		integration_kit_uart_puts(INTEGRATION_KIT_TEST_FAIL_LINE);
	}
	integration_kit_uart_puts(INTEGRATION_KIT_TEST_FINISHED_LINE(SAMPLE_NAME));

	for (;;) {
		__asm__ volatile("wfi");
	}
}
