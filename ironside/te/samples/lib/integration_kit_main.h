/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */
#ifndef INTEGRATION_KIT_SAMPLES_LIB_INTEGRATION_KIT_MAIN_H_
#define INTEGRATION_KIT_SAMPLES_LIB_INTEGRATION_KIT_MAIN_H_

/**
 * @brief Run the application.
 *
 * The startup code has no code after its call to main(). A return from main() executes data
 * and faults, and IronSide TE then resets the device.
 *
 * @note main() must not return. The noreturn attribute makes the compiler warn when main() can
 *       return.
 */
__attribute__((noreturn)) int main(void);

#endif /* INTEGRATION_KIT_SAMPLES_LIB_INTEGRATION_KIT_MAIN_H_ */
