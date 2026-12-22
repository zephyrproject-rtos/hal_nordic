/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */
#include <integration_kit_uart.h>
#include <nrfx.h>
#include <nrfx_uarte.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Console TX pin of each DK. Every supported DK routes UARTE20 to its virtual serial port 1, but
 * the pin differs. An image with a wrong pin still builds, flashes and boots. It then transmits
 * into a pin that the DK does not route, so the board looks as if it failed to boot.
 */
#if defined(NRF54LM20A_XXAA) || defined(NRF54LM20B_XXAA)
/* Pin P1.16. */
#define UART_TX_PIN (32u + 16u)
#elif defined(NRF54LV10A_XXAA) || defined(NRF54LC10A_XXAA) || defined(NRF54L15_XXAA)
/* Pin P1.4. */
#define UART_TX_PIN (32u + 4u)
#else
#error "unknown SoC -- define the MDK device macro and the DK's console TX pin"
#endif

static nrfx_uarte_t uart = NRFX_UARTE_INSTANCE(NRF_UARTE20);

/* RAM buffer through which the UARTE driver bounces a TX buffer outside RAM for EasyDMA. In
 * blocking mode the driver caches one byte at a time, so the buffer can be small.
 */
static uint8_t uart_tx_cache[64];

void integration_kit_uart_init(void)
{
	nrfx_uarte_config_t cfg =
		NRFX_UARTE_DEFAULT_CONFIG(UART_TX_PIN, NRF_UARTE_PSEL_DISCONNECTED);

	cfg.tx_cache.p_buffer = uart_tx_cache;
	cfg.tx_cache.length = sizeof(uart_tx_cache);
	(void)nrfx_uarte_init(&uart, &cfg, NULL);
}

void integration_kit_uart_puts(const char *s)
{
	static char ram[128];
	size_t len = strlen(s);

	if (len > sizeof(ram)) {
		len = sizeof(ram);
	}
	memcpy(ram, s, len);
	(void)nrfx_uarte_tx(&uart, (const uint8_t *)ram, len, NRFX_UARTE_TX_BLOCKING);
}

void integration_kit_uart_write(const char *buf, size_t len)
{
	(void)nrfx_uarte_tx(&uart, (const uint8_t *)buf, len, NRFX_UARTE_TX_BLOCKING);
}

/* Output chunk of the formatter, sent to the UART each time it fills and once at the end of a
 * call. It lives on the stack, so EasyDMA reads it from RAM directly.
 */
struct fmt_out {
	char buf[64];
	size_t len;
};

static void fmt_flush(struct fmt_out *o)
{
	if (o->len != 0U) {
		(void)nrfx_uarte_tx(&uart, (const uint8_t *)o->buf, o->len, NRFX_UARTE_TX_BLOCKING);
		o->len = 0U;
	}
}

static void fmt_ch(struct fmt_out *o, char c)
{
	if (o->len == sizeof(o->buf)) {
		fmt_flush(o);
	}
	o->buf[o->len++] = c;
}

static void fmt_str(struct fmt_out *o, const char *s)
{
	while (*s != '\0') {
		fmt_ch(o, *s++);
	}
}

/* Zero padding goes after the sign ("-0042") and space padding before it ("  -42"). Both match
 * printf.
 */
static void fmt_num(struct fmt_out *o, unsigned long long uv, unsigned int base, bool upper,
		    bool neg, unsigned int width, bool zero_pad)
{
	static const char lower_digits[] = "0123456789abcdef";
	static const char upper_digits[] = "0123456789ABCDEF";
	const char *digits = upper ? upper_digits : lower_digits;
	/* Digits in reverse order. A 64-bit value has at most 20 decimal or 16 hex digits. */
	char rev[20];
	size_t n = 0U;
	size_t emitted = 0U;

	do {
		rev[n++] = digits[uv % base];
		uv /= base;
	} while (uv != 0ULL);

	emitted = n + (neg ? 1U : 0U);

	if (zero_pad) {
		if (neg) {
			fmt_ch(o, '-');
		}
		for (; emitted < width; emitted++) {
			fmt_ch(o, '0');
		}
	} else {
		for (; emitted < width; emitted++) {
			fmt_ch(o, ' ');
		}
		if (neg) {
			fmt_ch(o, '-');
		}
	}
	while (n != 0U) {
		fmt_ch(o, rev[--n]);
	}
}

void integration_kit_uart_printf(const char *fmt, ...)
{
	struct fmt_out o = { .len = 0U };
	va_list ap;

	va_start(ap, fmt);

	while (*fmt != '\0') {
		/* Start of the conversion, printed verbatim if it is not recognized. */
		const char *spec = fmt;
		unsigned int width = 0U;
		unsigned int longness = 0U;
		bool zero_pad = false;

		if (*fmt != '%') {
			fmt_ch(&o, *fmt++);
			continue;
		}
		fmt++;

		if (*fmt == '0') {
			zero_pad = true;
			fmt++;
		}
		while (*fmt >= '0' && *fmt <= '9') {
			width = (width * 10U) + (unsigned int)(*fmt++ - '0');
		}
		while (*fmt == 'l') {
			longness++;
			fmt++;
		}
		if (*fmt == 'z') {
			/* size_t is 32 bits wide on this ABI, the same as long. */
			longness = 1U;
			fmt++;
		}

		switch (*fmt) {
		case '%':
			fmt_ch(&o, '%');
			fmt++;
			break;
		case 'c':
			/* A char argument is promoted to int. */
			fmt_ch(&o, (char)va_arg(ap, int));
			fmt++;
			break;
		case 's':
			fmt_str(&o, va_arg(ap, const char *));
			fmt++;
			break;
		case 'd':
		case 'i': {
			long long sv = 0;

			if (longness >= 2U) {
				sv = va_arg(ap, long long);
			} else if (longness == 1U) {
				sv = (long long)va_arg(ap, long);
			} else {
				sv = (long long)va_arg(ap, int);
			}
			bool neg = sv < 0;
			/* Negating LLONG_MIN is undefined, so the magnitude is computed
			 * unsigned.
			 */
			unsigned long long uv = neg ? (unsigned long long)(-(sv + 1)) + 1ULL :
						      (unsigned long long)sv;

			fmt_num(&o, uv, 10U, false, neg, width, zero_pad);
			fmt++;
			break;
		}
		case 'u':
		case 'x':
		case 'X': {
			unsigned int base = (*fmt == 'u') ? 10U : 16U;
			bool upper = (*fmt == 'X');
			unsigned long long uv = 0U;

			if (longness >= 2U) {
				uv = va_arg(ap, unsigned long long);
			} else if (longness == 1U) {
				uv = (unsigned long long)va_arg(ap, unsigned long);
			} else {
				uv = (unsigned long long)va_arg(ap, unsigned int);
			}

			fmt_num(&o, uv, base, upper, false, width, zero_pad);
			fmt++;
			break;
		}
		default:
			while (spec != fmt) {
				fmt_ch(&o, *spec++);
			}
			if (*fmt != '\0') {
				fmt_ch(&o, *fmt++);
			}
			break;
		}
	}

	va_end(ap);
	fmt_flush(&o);
}

void integration_kit_uart_hexdump(const void *data, size_t len)
{
	const uint8_t *b = (const uint8_t *)data;
	struct fmt_out o = { .len = 0U };

	/* One output chunk serves the whole dump, so the UART sends one transfer per full chunk
	 * rather than one per byte.
	 */
	for (size_t i = 0; i < len; i++) {
		fmt_num(&o, b[i], 16U, false, false, 2U, true);
	}

	fmt_flush(&o);
}
