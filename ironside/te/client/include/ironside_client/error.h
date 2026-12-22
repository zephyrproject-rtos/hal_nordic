/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Status codes that IronSide TE defines. */

#ifndef IRONSIDE_CLIENT_ERROR_H
#define IRONSIDE_CLIENT_ERROR_H

#include <ironside_client/psa/error.h>

/**
 * @brief Status of a call refused because another call is in flight.
 *
 * The call did not run, and the operation object of the caller is unchanged. Retry once the call
 * in flight returns, as @ref ironside_client_calling_contract describes.
 */
#define IRONSIDE_ERROR_CALL_IN_FLIGHT ((psa_status_t) - 249)

#endif /* IRONSIDE_CLIENT_ERROR_H */
