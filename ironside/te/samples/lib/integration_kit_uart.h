/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Console helper of the samples. It drives UARTE20 at 115200 8N1 and only transmits. The DK
 * routes UARTE20 to its virtual serial port 1. Every call returns when the UART has sent its
 * output.
 */
#ifndef INTEGRATION_KIT_UART_H
#define INTEGRATION_KIT_UART_H

#include <stddef.h>

#define INTEGRATION_KIT_UART_PRINTF_FMT(fmt_idx, arg_idx) \
	__attribute__((format(printf, fmt_idx, arg_idx)))

/**
 * @brief Initialize the console UART on the console TX pin of the DK.
 *
 * @note Call it once, before any other function of the helper.
 */
void integration_kit_uart_init(void);

/**
 * @brief Write a NUL-terminated string to the console.
 *
 * @note A string longer than 128 bytes is truncated without an error. Use
 *       @ref integration_kit_uart_printf for a longer line.
 *
 * @param s String to write.
 */
void integration_kit_uart_puts(const char *s);

/**
 * @brief Write a buffer to the console.
 *
 * The buffer can be in NVM or in RAM, and the helper writes all of it. Prefer this function to
 * @ref integration_kit_uart_puts for a string literal of known length.
 *
 * @param buf Bytes to write.
 * @param len Number of bytes in @p buf.
 */
void integration_kit_uart_write(const char *buf, size_t len);

/**
 * @brief Write a printf-style formatted string to the console.
 *
 * The helper has its own formatter, so the build links no libc printf. The output goes to the
 * UART in chunks as it is formatted, so a line of any length is printed whole.
 *
 * The formatter supports only these conversions:
 *
 *   %s      NUL-terminated string
 *   %c      single character
 *   %d %i   signed decimal
 *   %u      unsigned decimal
 *   %x %X   unsigned hexadecimal, lower or upper case
 *   %%      a literal '%'
 *
 * Each numeric conversion takes an optional minimum field width and an optional l, ll or z length
 * modifier. A width with a leading zero pads with zeros ("%02x"), and any other width pads with
 * spaces ("%8u"). The formatter supports no precision, no other flag and no floating point. It
 * prints an unrecognized conversion verbatim and consumes no argument for it, so a typo shows in
 * the output and the remaining arguments stay in place.
 *
 * @note GCC checks the arguments against @p fmt.
 *
 * @param fmt Format string.
 */
void integration_kit_uart_printf(const char *fmt, ...) INTEGRATION_KIT_UART_PRINTF_FMT(1, 2);

/**
 * @brief Write a buffer to the console as lowercase hex, two digits per byte.
 *
 * The output has no separator, prefix or newline, so the caller writes whatever surrounds it.
 *
 * @param data Bytes to write.
 * @param len  Number of bytes in @p data.
 */
void integration_kit_uart_hexdump(const void *data, size_t len);

#endif /* INTEGRATION_KIT_UART_H */
