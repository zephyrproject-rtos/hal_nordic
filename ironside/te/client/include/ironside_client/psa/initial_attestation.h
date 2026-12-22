/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_PSA_INITIAL_ATTESTATION_H
#define IRONSIDE_CLIENT_PSA_INITIAL_ATTESTATION_H

#include <stddef.h>
#include <stdint.h>
#include <ironside_client/psa/error.h>

/**
 * @defgroup ironside_client_psa_initial_attestation PSA Initial Attestation
 *
 * Standard PSA Initial Attestation entry points of the PSA Certified Attestation API 2.0 for a
 * non-secure image. RFC 9783 defines the token format.
 *
 * Decode a token with a CBOR parser and look its claims up by label. The header publishes no byte
 * offset into a token. The psa_initial_attestation sample decodes a whole token.
 * @{
 */

/** Challenge size of 32 bytes. */
#define PSA_INITIAL_ATTEST_CHALLENGE_SIZE_32 32u
/** Challenge size of 48 bytes. */
#define PSA_INITIAL_ATTEST_CHALLENGE_SIZE_48 48u
/** Challenge size of 64 bytes. */
#define PSA_INITIAL_ATTEST_CHALLENGE_SIZE_64 64u

/** Major version of the PSA Certified Attestation API that the client follows. */
#define PSA_INITIAL_ATTEST_API_VERSION_MAJOR 2
/** Minor version of the PSA Certified Attestation API that the client follows. */
#define PSA_INITIAL_ATTEST_API_VERSION_MINOR 0
/** Size in bytes of the largest token, which is the buffer size to use. */
#define PSA_INITIAL_ATTEST_MAX_TOKEN_SIZE    620u

/* COSE constants for verifying the signature of a token.
 *
 * The signature is ECDSA P-256 over the COSE Sig_structure
 * ["Signature1", protected_bstr, external_aad, payload_bstr] with a zero-length external_aad. A
 * verifier concatenates PSA_INITIAL_ATTEST_SIG1_PREAMBLE, the protected byte string as encoded,
 * PSA_INITIAL_ATTEST_EMPTY_AAD_BYTE and the payload byte string as encoded. A CBOR parser returns
 * each of these byte strings, so the verifier does no byte arithmetic over the token.
 *
 * Verification needs the public part of the Identity Attestation Key (IAK) of the device, which is
 * extracted and registered at manufacturing. Verification is therefore the job of a remote
 * verifier, not of the App.
 */
/** CBOR head of the 4-element Sig_structure array and its "Signature1" text string. */
#define PSA_INITIAL_ATTEST_SIG1_PREAMBLE \
	{ 0x84, 0x6A, 'S', 'i', 'g', 'n', 'a', 't', 'u', 'r', 'e', '1' }
/** Length of PSA_INITIAL_ATTEST_SIG1_PREAMBLE in bytes. */
#define PSA_INITIAL_ATTEST_SIG1_PREAMBLE_LEN 12U
/** Encoding of the zero-length external_aad byte string. */
#define PSA_INITIAL_ATTEST_EMPTY_AAD_BYTE    0x40U
/** Length of the signature in bytes, raw r || s. */
#define PSA_INITIAL_ATTEST_SIGNATURE_LEN     64U

/* Claim labels, as the CBOR claims map of the token spells them. Search a token for them, and use
 * them to name a claim the way RFC 9783 does. The map holds exactly
 * PSA_INITIAL_ATTEST_CLAIM_COUNT entries with no duplicates: the seven claims that RFC 9783 marks
 * MUST, the one it marks MAY that IronSide TE carries (boot-seed), and one vendor claim
 * (device-uuid).
 *
 * The order of the map entries is not part of the token contract. CBOR requires no canonical key
 * order, and RFC 9783 imposes none, so search by label.
 */
/** Number of claims in the claims map. */
#define PSA_INITIAL_ATTEST_CLAIM_COUNT             9U
/** Label of the nonce claim. */
#define PSA_INITIAL_ATTEST_CLAIM_NONCE             10
/** Label of the instance-id claim. */
#define PSA_INITIAL_ATTEST_CLAIM_INSTANCE_ID       256
/** Label of the profile-definition claim. */
#define PSA_INITIAL_ATTEST_CLAIM_PROFILE           265
/** Label of the boot-seed claim. */
#define PSA_INITIAL_ATTEST_CLAIM_BOOT_SEED         268
/** Label of the client-id claim. */
#define PSA_INITIAL_ATTEST_CLAIM_CLIENT_ID         2394
/** Label of the security-lifecycle claim. */
#define PSA_INITIAL_ATTEST_CLAIM_LIFECYCLE         2395
/** Label of the implementation-id claim. */
#define PSA_INITIAL_ATTEST_CLAIM_IMPLEMENTATION_ID 2396
/** Label of the software-components claim. */
#define PSA_INITIAL_ATTEST_CLAIM_SW_COMPONENTS     2399
/** Label of the device-uuid vendor claim. */
#define PSA_INITIAL_ATTEST_CLAIM_DEVICE_UUID       (-1000000)

/**
 * @brief Length in bytes of the instance-id claim value.
 *
 * The instance-id claim (PSA_INITIAL_ATTEST_CLAIM_INSTANCE_ID) is the ueid claim of the Entity
 * Attestation Token. Its value is the Universal Entity ID type byte 0x01 (RAND) followed by the
 * SHA-256 hash of the IAK public key. It binds each token to an identity. A device has one IAK for
 * its life, so a verifier also uses the claim, without its type byte, as the key to look the device
 * up in its registry. A device that is re-keyed at RMA attests under a different instance-id while
 * it remains the same die. The device-uuid claim names the die.
 */
#define PSA_INITIAL_ATTEST_INSTANCE_ID_LEN 33U

/**
 * @brief Length in bytes of the boot-seed claim value.
 *
 * The boot-seed claim (PSA_INITIAL_ATTEST_CLAIM_BOOT_SEED) is the value that IronSide TE created at
 * boot. It is the same in every token of one boot session and different in every other boot
 * session, so a caller can tell whether a token it holds describes the run it is in.
 *
 * The boot seed is public. It travels in the clear in every token, and RFC 9711 section 4.2.13
 * states that a boot seed "is not a secret and MUST NOT be used for any purpose where a secret seed
 * is needed, such as seeding a random number generator". It labels a boot session. It is not key
 * material.
 */
#define PSA_INITIAL_ATTEST_BOOT_SEED_LEN 32U

/**
 * @brief Length in bytes of the device-uuid claim value.
 *
 * The device-uuid claim (PSA_INITIAL_ATTEST_CLAIM_DEVICE_UUID) is the 128-bit unique identifier of
 * the die that the token came from, as 16 raw bytes.
 */
#define PSA_INITIAL_ATTEST_DEVICE_UUID_LEN 16U

/**
 * @brief Value of the client-id claim for every caller of this API.
 *
 * The client-id claim (PSA_INITIAL_ATTEST_CLAIM_CLIENT_ID) is a CBOR negative integer, so a parser
 * returns the value itself. RFC 9783 gives negative IDs to callers outside the secure processing
 * environment, and the device has one non-secure security domain. The claim therefore does not say
 * which non-secure image asked.
 */
#define PSA_INITIAL_ATTEST_CLIENT_ID_NONSECURE (-1)

/* Implementation-id claim (PSA_INITIAL_ATTEST_CLAIM_IMPLEMENTATION_ID): 32 bytes that name the PSA
 * RoT implementation of the device by its part and the version of IROT, the immutable boot stage of
 * IronSide TE. The claim identifies the implementation and not the instance, so no per-die register
 * is an input. The device-uuid claim names the die.
 *
 * The value is transparent by design. The IMPL_ID offsets are offsets into the claim value, not
 * into the token. A CBOR parser returns the 32 bytes and does not resolve what is inside them.
 *
 * Read the scheme version first. A later layout takes a new number and does not reinterpret this
 * one, so a reader that does not know the number it finds must treat the 32 bytes as opaque.
 * PART, VARIANT and CONFIGID are the device information words in big-endian order, so VARIANT
 * reads as four ASCII characters on a part whose VARIANT is printable. RAM and RRAM are sizes in
 * kB, big-endian. The IROT version is four bytes: major, minor, patch and tweak. The bytes from
 * PSA_INITIAL_ATTEST_IMPL_ID_RESERVED_OFFSET on are reserved for future fields, so ignore them and
 * do not require a value. The IronSide Integration Kit host scripts compose and decode the same 32
 * bytes.
 */
/** Length in bytes of the implementation-id claim value. */
#define PSA_INITIAL_ATTEST_IMPLEMENTATION_ID_LEN       32U
/** Offset of the scheme version. */
#define PSA_INITIAL_ATTEST_IMPL_ID_SCHEME_OFFSET       0U
/** Scheme version of the layout that these offsets describe. */
#define PSA_INITIAL_ATTEST_IMPL_ID_SCHEME_V1           1U
/** Offset of PART. */
#define PSA_INITIAL_ATTEST_IMPL_ID_PART_OFFSET         1U
/** Offset of VARIANT. */
#define PSA_INITIAL_ATTEST_IMPL_ID_VARIANT_OFFSET      5U
/** Offset of CONFIGID. */
#define PSA_INITIAL_ATTEST_IMPL_ID_CONFIGID_OFFSET     9U
/** Offset of the RAM size. */
#define PSA_INITIAL_ATTEST_IMPL_ID_RAM_KB_OFFSET       13U
/** Offset of the RRAM size. */
#define PSA_INITIAL_ATTEST_IMPL_ID_RRAM_KB_OFFSET      15U
/** Offset of the IROT version. */
#define PSA_INITIAL_ATTEST_IMPL_ID_IROT_VERSION_OFFSET 17U
/** Offset of the first reserved byte. */
#define PSA_INITIAL_ATTEST_IMPL_ID_RESERVED_OFFSET     21U

/**
 * @brief Length in bytes of the profile-definition claim value.
 *
 * The profile-definition claim (PSA_INITIAL_ATTEST_CLAIM_PROFILE) is the claim-set profile that the
 * token follows, as text under the PSA tag URI that a verification service dispatches on. Its
 * length is fixed, trailing padding included. The padding keeps the token size constant for a given
 * challenge size.
 */
#define PSA_INITIAL_ATTEST_PROFILE_LEN 43U

/* Software-components claim (PSA_INITIAL_ATTEST_CLAIM_SW_COMPONENTS): one record for each image
 * that IronSide TE measures, always all three and always in the order UROT, main image, alternative
 * image. Read the measurement-type of a record (RFC 9783 sub-claim key 1) to tell which image it
 * describes, instead of relying on its position.
 *
 * Each record carries the measurement (SHA-256 over the signed region of the image, key 2), the
 * version from the image header (key 4), and the SHA-256 of the key record that the signature was
 * verified with (key 5). The measurement algorithm is not a field of the record. It is SHA-256 for
 * the whole token, fixed by the ES256 COSE algorithm in the protected header.
 *
 * The version is text, three characters per field ("001.002.003+004"). The fixed width keeps the
 * token size a property of the token format and not of the installed firmware. Strip the zero
 * padding to compare it with a version printed the ordinary way.
 */
/** Number of software component records. */
#define PSA_INITIAL_ATTEST_SW_COMPONENT_COUNT 3U
/** Length in bytes of the measurement of a record. */
#define PSA_INITIAL_ATTEST_SW_MEASUREMENT_LEN 32U
/** Length in bytes of the signer ID of a record. */
#define PSA_INITIAL_ATTEST_SW_SIGNER_ID_LEN   32U
/** Length in bytes of the version text of a record. */
#define PSA_INITIAL_ATTEST_SW_VERSION_LEN     15U

/* PSA security lifecycle major states supported by IronSide TE.
 *
 * Only the four deployable states can appear in the security-lifecycle claim of a token. A device
 * that resolves to UNKNOWN or DECOMMISSIONED is issued no token, and
 * psa_initial_attest_get_token() returns PSA_ERROR_NOT_PERMITTED. The other two states are defined
 * because they appear on channels that report the device state without attesting it. These
 * channels are the psa_lifecycle TLV of ADAC Discovery and the lifecycle field of the boot report
 * over SMP. A decoder shared with those channels needs names for them.
 */
/** Unknown state. It never appears in a token. */
#define PSA_LIFECYCLE_UNKNOWN              0x0000U
/** Assembly and Test. */
#define PSA_LIFECYCLE_ASSEMBLY_AND_TEST    0x1000U
/** PSA RoT Provisioning. */
#define PSA_LIFECYCLE_PSA_ROT_PROVISIONING 0x2000U
/** Secured. */
#define PSA_LIFECYCLE_SECURED              0x3000U
/** Non-PSA RoT Debug. */
#define PSA_LIFECYCLE_NON_PSA_ROT_DEBUG    0x4000U
/** Decommissioned. It never appears in a token. */
#define PSA_LIFECYCLE_DECOMMISSIONED       0x6000U

/**
 * @brief Get the size of the token for a challenge size.
 *
 * @param challenge_size One of PSA_INITIAL_ATTEST_CHALLENGE_SIZE_{32,48,64}.
 * @param token_size     Receives the exact buffer size that psa_initial_attest_get_token() needs,
 *                       on success.
 *
 * @retval PSA_SUCCESS                   on success.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p challenge_size is not 32, 48 or 64.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
psa_status_t psa_initial_attest_get_token_size(size_t challenge_size, size_t *token_size);

/**
 * @brief Get a signed attestation token.
 *
 * @param auth_challenge Challenge from the caller, in non-secure RAM. The token carries it
 *                       unchanged in its nonce claim.
 * @param challenge_size Length of @p auth_challenge, one of
 *                       PSA_INITIAL_ATTEST_CHALLENGE_SIZE_{32,48,64}.
 * @param token_buf      Buffer for the token, in non-secure RAM.
 * @param token_buf_size Size of @p token_buf in bytes.
 * @param token_size     Receives the number of bytes written, on success.
 *
 * @retval PSA_SUCCESS                   on success. @p token_buf holds the token, and
 *                                       @p token_size its length.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p challenge_size is not 32, 48 or 64.
 * @retval PSA_ERROR_BUFFER_TOO_SMALL    if @p token_buf_size is too small.
 * @retval PSA_ERROR_NOT_PERMITTED       if the lifecycle state of the device does not resolve to
 *                                       one of the four deployable states. The device is then not
 *                                       an authentic, deployed device that a token can attest.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
psa_status_t psa_initial_attest_get_token(const uint8_t *auth_challenge, size_t challenge_size,
					  uint8_t *token_buf, size_t token_buf_size,
					  size_t *token_size);

/** @} */

#endif /* IRONSIDE_CLIENT_PSA_INITIAL_ATTESTATION_H */
