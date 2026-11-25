/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Client core. A call is a plain indirect branch to the fixed secure gateway entry address. The
 * SG instruction that enters the secure state is in the IronSide TE veneer, so the caller needs
 * no -mcmse and links no IronSide TE artifact.
 */

#include <ironside_client/internal/client.h>
#include <ironside_client/integration.h>

/* ironside_client_call_values() reaches only the handles that carry the bit. */
_Static_assert((IRONSIDE_CLIENT_PLATFORM_RRAMC_LOWPOWERCONFIG_HANDLE &
		IRONSIDE_CLIENT_HANDLE_VALUES) != 0,
	       "RRAMC low-power mode takes values");
_Static_assert((IRONSIDE_CLIENT_PLATFORM_SYSTEM_OFF_HANDLE & IRONSIDE_CLIENT_HANDLE_VALUES) != 0,
	       "System OFF takes values");
_Static_assert((IRONSIDE_CLIENT_PLATFORM_SYSTEM_RESET_HANDLE & IRONSIDE_CLIENT_HANDLE_VALUES) != 0,
	       "system reset takes values");
_Static_assert((IRONSIDE_CLIENT_PLATFORM_HFPLL_TRIM_HANDLE & IRONSIDE_CLIENT_HANDLE_VALUES) != 0,
	       "HFPLL trim takes values");
_Static_assert((IRONSIDE_CLIENT_PLATFORM_GLITCHDET_MODE_SET_HANDLE &
		IRONSIDE_CLIENT_HANDLE_VALUES) != 0,
	       "glitch detector mode takes values");
_Static_assert((IRONSIDE_CLIENT_PLATFORM_GLITCHDET_MODE_GET_HANDLE &
		IRONSIDE_CLIENT_HANDLE_VALUES) != 0,
	       "glitch detector mode read takes values");

__attribute__((weak)) void ironside_client_lock_acquire(void)
{
}

__attribute__((weak)) void ironside_client_lock_release(void)
{
}

int32_t ironside_client_call(const struct ironside_client_call_params *params)
{
	const struct ironside_client_call_vectors vectors = {
		.in_vec = params->in_vec,
		.in_len = params->in_len,
		.out_vec = params->out_vec,
		.out_len = params->out_len,
	};
	int32_t status = PSA_ERROR_GENERIC_ERROR;

	ironside_client_lock_acquire();
	status = IRONSIDE_CLIENT_ENTRY(params->handle, (uint32_t)(uintptr_t)&vectors, 0U, 0U);
	ironside_client_lock_release();

	return status;
}
