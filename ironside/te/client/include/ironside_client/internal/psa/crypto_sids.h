/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/* Function SID that each PSA Crypto wrapper puts on the wire. It is not part of the client API. */

#ifndef IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_SIDS_H
#define IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_SIDS_H

#include <stdint.h>

/** SID of psa_hash_compute(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_COMPUTE_SID                 ((uint16_t)0x0300)
/** SID of psa_hash_compare(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_COMPARE_SID                 ((uint16_t)0x0301)
/** SID of psa_hash_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_SETUP_SID                   ((uint16_t)0x0302)
/** SID of psa_hash_update(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_UPDATE_SID                  ((uint16_t)0x0303)
/** SID of psa_hash_clone(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_CLONE_SID                   ((uint16_t)0x0304)
/** SID of psa_hash_finish(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_FINISH_SID                  ((uint16_t)0x0305)
/** SID of psa_hash_verify(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_VERIFY_SID                  ((uint16_t)0x0306)
/** SID of psa_hash_abort(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_HASH_ABORT_SID                   ((uint16_t)0x0307)
/** SID of psa_generate_random(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_GENERATE_RANDOM_SID              ((uint16_t)0x0100)
/** SID of psa_get_key_attributes(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_GET_KEY_ATTRIBUTES_SID           ((uint16_t)0x0200)
/** SID of psa_import_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_IMPORT_KEY_SID                   ((uint16_t)0x0203)
/** SID of psa_destroy_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_DESTROY_KEY_SID                  ((uint16_t)0x0204)
/** SID of psa_export_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_EXPORT_KEY_SID                   ((uint16_t)0x0205)
/** SID of psa_export_public_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_EXPORT_PUBLIC_KEY_SID            ((uint16_t)0x0206)
/** SID of psa_purge_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PURGE_KEY_SID                    ((uint16_t)0x0207)
/** SID of psa_copy_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_COPY_KEY_SID                     ((uint16_t)0x0208)
/** SID of psa_generate_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_GENERATE_KEY_SID                 ((uint16_t)0x0209)
/** SID of psa_mac_compute(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_COMPUTE_SID                  ((uint16_t)0x0400)
/** SID of psa_mac_verify(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_VERIFY_SID                   ((uint16_t)0x0401)
/** SID of psa_mac_sign_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_SIGN_SETUP_SID               ((uint16_t)0x0402)
/** SID of psa_mac_verify_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_VERIFY_SETUP_SID             ((uint16_t)0x0403)
/** SID of psa_mac_update(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_UPDATE_SID                   ((uint16_t)0x0404)
/** SID of psa_mac_sign_finish(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_SIGN_FINISH_SID              ((uint16_t)0x0405)
/** SID of psa_mac_verify_finish(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_VERIFY_FINISH_SID            ((uint16_t)0x0406)
/** SID of psa_mac_abort(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_MAC_ABORT_SID                    ((uint16_t)0x0407)
/** SID of psa_sign_message(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_SIGN_MESSAGE_SID                 ((uint16_t)0x0700)
/** SID of psa_verify_message(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_VERIFY_MESSAGE_SID               ((uint16_t)0x0701)
/** SID of psa_sign_hash(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_SIGN_HASH_SID                    ((uint16_t)0x0702)
/** SID of psa_verify_hash(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_VERIFY_HASH_SID                  ((uint16_t)0x0703)
/** SID of psa_aead_encrypt(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_ENCRYPT_SID                 ((uint16_t)0x0600)
/** SID of psa_aead_decrypt(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_DECRYPT_SID                 ((uint16_t)0x0601)
/** SID of psa_aead_encrypt_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_ENCRYPT_SETUP_SID           ((uint16_t)0x0602)
/** SID of psa_aead_decrypt_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_DECRYPT_SETUP_SID           ((uint16_t)0x0603)
/** SID of psa_aead_generate_nonce(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_GENERATE_NONCE_SID          ((uint16_t)0x0604)
/** SID of psa_aead_set_nonce(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_SET_NONCE_SID               ((uint16_t)0x0605)
/** SID of psa_aead_set_lengths(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_SET_LENGTHS_SID             ((uint16_t)0x0606)
/** SID of psa_aead_update_ad(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_UPDATE_AD_SID               ((uint16_t)0x0607)
/** SID of psa_aead_update(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_UPDATE_SID                  ((uint16_t)0x0608)
/** SID of psa_aead_finish(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_FINISH_SID                  ((uint16_t)0x0609)
/** SID of psa_aead_verify(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_VERIFY_SID                  ((uint16_t)0x060a)
/** SID of psa_aead_abort(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_AEAD_ABORT_SID                   ((uint16_t)0x060b)
/** SID of psa_cipher_encrypt(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_ENCRYPT_SID               ((uint16_t)0x0500)
/** SID of psa_cipher_decrypt(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_DECRYPT_SID               ((uint16_t)0x0501)
/** SID of psa_cipher_encrypt_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_ENCRYPT_SETUP_SID         ((uint16_t)0x0502)
/** SID of psa_cipher_decrypt_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_DECRYPT_SETUP_SID         ((uint16_t)0x0503)
/** SID of psa_cipher_generate_iv(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_GENERATE_IV_SID           ((uint16_t)0x0504)
/** SID of psa_cipher_set_iv(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_SET_IV_SID                ((uint16_t)0x0505)
/** SID of psa_cipher_update(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_UPDATE_SID                ((uint16_t)0x0506)
/** SID of psa_cipher_finish(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_FINISH_SID                ((uint16_t)0x0507)
/** SID of psa_cipher_abort(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_CIPHER_ABORT_SID                 ((uint16_t)0x0508)
/** SID of psa_raw_key_agreement(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_RAW_KEY_AGREEMENT_SID            ((uint16_t)0x0900)
/** SID of psa_key_derivation_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_SETUP_SID         ((uint16_t)0x0901)
/** SID of psa_key_derivation_get_capacity(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_GET_CAPACITY_SID  ((uint16_t)0x0902)
/** SID of psa_key_derivation_set_capacity(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_SET_CAPACITY_SID  ((uint16_t)0x0903)
/** SID of psa_key_derivation_input_bytes(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_INPUT_BYTES_SID   ((uint16_t)0x0904)
/** SID of psa_key_derivation_input_integer(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_INPUT_INTEGER_SID ((uint16_t)0x0906)
/** SID of psa_key_derivation_input_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_INPUT_KEY_SID     ((uint16_t)0x0905)
/** SID of psa_key_derivation_key_agreement(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_KEY_AGREEMENT_SID ((uint16_t)0x0907)
/** SID of psa_key_derivation_output_bytes(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_OUTPUT_BYTES_SID  ((uint16_t)0x0908)
/** SID of psa_key_derivation_output_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_OUTPUT_KEY_SID    ((uint16_t)0x0909)
/** SID of psa_key_derivation_abort(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_DERIVATION_ABORT_SID         ((uint16_t)0x090a)
/** SID of psa_pake_setup(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_SETUP_SID                   ((uint16_t)0x0a00)
/** SID of psa_pake_set_role(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_SET_ROLE_SID                ((uint16_t)0x0a01)
/** SID of psa_pake_set_user(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_SET_USER_SID                ((uint16_t)0x0a02)
/** SID of psa_pake_set_peer(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_SET_PEER_SID                ((uint16_t)0x0a03)
/** SID of psa_pake_set_context(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_SET_CONTEXT_SID             ((uint16_t)0x0a04)
/** SID of psa_pake_output(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_OUTPUT_SID                  ((uint16_t)0x0a05)
/** SID of psa_pake_input(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_INPUT_SID                   ((uint16_t)0x0a06)
/** SID of psa_pake_get_shared_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_GET_SHARED_KEY_SID          ((uint16_t)0x0a07)
/** SID of psa_pake_abort(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_PAKE_ABORT_SID                   ((uint16_t)0x0a08)
/** SID of psa_unwrap_key(). */
#define IRONSIDE_CLIENT_PSA_CRYPTO_KEY_WRAPPING_UNWRAP_SID          ((uint16_t)0x0b01)

#endif /* IRONSIDE_CLIENT_INTERNAL_PSA_CRYPTO_SIDS_H */
