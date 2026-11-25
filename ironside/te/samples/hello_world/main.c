/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Bare-metal nrfx application that prints a greeting over UART and uses no IronSide TE service.
 * The greeting and the test markers after it are the whole test. The application then lights
 * the four LEDs of the DK one at a time, forever. IronSide TE hands every GPIO pin to the
 * non-secure side before it boots the application, so the application drives the LEDs itself.
 */

#include <hal/nrf_gpio.h>
#include <integration_kit_uart.h>
#include <integration_kit_test.h>
#include <stddef.h>

/* The four green LEDs of each DK, active high, in LED0 to LED3 order. The pins differ between the
 * DKs, and two of the nRF54LM20 DK pins do not exist on the nRF54LV10A. Each LED names its port
 * register, so the GPIO calls take a port and never decode a pin number, whose invalid-port path
 * static analysis cannot rule out for these constant pins.
 */
struct led {
	NRF_GPIO_Type *port;
	uint32_t pin;
};

#if defined(NRF54LM20A_XXAA) || defined(NRF54LM20B_XXAA)
static const struct led leds[] = {
	{ NRF_P1, 22U },
	{ NRF_P1, 25U },
	{ NRF_P1, 27U },
	{ NRF_P1, 28U },
};
#elif defined(NRF54LV10A_XXAA) || defined(NRF54LC10A_XXAA)
static const struct led leds[] = {
	{ NRF_P1, 24U },
	{ NRF_P1, 10U },
	{ NRF_P1, 25U },
	{ NRF_P1, 22U },
};
#elif defined(NRF54L15_XXAA)
static const struct led leds[] = {
	{ NRF_P2, 9U },
	{ NRF_P1, 10U },
	{ NRF_P2, 7U },
	{ NRF_P1, 14U },
};
#else
#error "hello_world: unknown SoC -- define the MDK device macro and the DK's LED pins"
#endif

#define LED_ON_US 200000U

int main(void)
{
	static const char msg[] = "Hello world from the IronSide Integration Kit\r\n";
	static const char ok[] = INTEGRATION_KIT_TEST_SUCCESS_LINE("hello_world");
	static const char done[] = INTEGRATION_KIT_TEST_FINISHED_LINE("hello_world");

	integration_kit_uart_init();

	integration_kit_uart_write(msg, sizeof(msg) - 1U);
	integration_kit_uart_write(ok, sizeof(ok) - 1U);
	integration_kit_uart_write(done, sizeof(done) - 1U);

	for (size_t i = 0U; i < NRFX_ARRAY_SIZE(leds); i++) {
		nrf_gpio_port_out_clear(leds[i].port, 1U << leds[i].pin);
		nrf_gpio_port_dir_output_set(leds[i].port, 1U << leds[i].pin);
	}

	for (size_t i = 0U;; i = (i + 1U) % NRFX_ARRAY_SIZE(leds)) {
		nrf_gpio_port_out_set(leds[i].port, 1U << leds[i].pin);
		NRFX_DELAY_US(LED_ON_US);
		nrf_gpio_port_out_clear(leds[i].port, 1U << leds[i].pin);
	}
}
