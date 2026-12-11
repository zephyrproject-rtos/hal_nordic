/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Pad that the sample drives and the VIO index that carries it, shared by the application and the
 * FLPR code so that both name the same pin. The FLPR code includes this header through the C
 * preprocessor for the assembler, so it holds plain integer defines with no C and no integer
 * suffixes. The VIO index that reaches a pin differs between parts, so both numbers must come
 * from the pin assignment of the target part.
 */

#ifndef VPR_PAD_H
#define VPR_PAD_H

/* Each pad is free on its DK. The nRF54L15 has the VIO map of the nRF54LM20, and VIO 4 is the
 * first pad of the VIO range on the nRF54LV10A and the nRF54LC10A.
 */
#if defined(NRF54LM20A_XXAA) || defined(NRF54LM20B_XXAA) || defined(NRF54L15_XXAA)
#define PAD_PORT 2
#define PAD_PIN  5
#define PAD_VIO  5
#elif defined(NRF54LV10A_XXAA) || defined(NRF54LC10A_XXAA)
#define PAD_PORT 1
#define PAD_PIN  15
#define PAD_VIO  4
#else
#error "pick the pad and its VIO index for this part"
#endif

#endif /* VPR_PAD_H */
