# Changelog

Change history for ironside-integration-kit.

## Prototype compatibility disclaimer

IronSide TE prototype releases (with major version 0, such as 0.4.0) do not have compatibility promises.
You must re-install IronSide TE to use the latest prototype release.

See "Reinstalling IronSide TE" in the user guide for re-installation of IronSide TE.

## 2026.12.00 - 2026-12-07

This release signs the main and alternative images with ECDSA P-384 and ML-DSA-65 keys together.
Make sure to run `iron_keychain.py new` on each keyset to add the ML-DSA-65 keys, and to reinstall each device with that keyset.

This release changes the OTA encryption format, the SMP image numbers and the IronSide SMP group.
Make sure the host tools that encrypt and upload an update come from the same release as the IronSide DFU image on the device.

### Added

- The `--app-slot` option of `build.py`, which links a sample for slot 0 (`slot0`, the default) or for slot 1 (`slot1`), and the `IRONSIDE_NVM_APP_SLOT_ADDR` and `IRONSIDE_NVM_APP_SLOT_SIZE` definitions of `ironside_client/layout.h`, which give the slot the application is built for.
- The `--alt-trigger-fault` and `--no-alt-trigger-fault` options of `ironside_bundle.py update-config` and the image profile keys `alt-trigger-fault` and `no-alt-trigger-fault`, which set the fault trigger.
  With the fault trigger enabled, IronSide TE boots the alternative image on the boot after a non-secure fault that left a fault record.
- The `ironside-te-altimage` component, which fills the alternative image role like the released IronSide DFU components, for an alternative image of your own or IronSide DFU linked for another ALTIMAGE size.
  Package it with `create_component_archive.py --component altimage`.
- The App boot API of the Client, `ironside_client/services/app_boot.h`: `ironside_app_slot_request()` requests the App slot for the next boot that runs the main image, permanently or once on trial, and `ironside_app_trial_confirm()` keeps an App that boots on trial.
- The `active_slot`, `app_on_trial` and `slot_request` fields of `struct ironside_boot_report`, the `IRONSIDE_ALT_REASON_TRIAL_FAILED` reason, and the `IRONSIDE_SLOT_REQUEST_*` values.
  The report is 192 bytes.
- The `--app-layout` option of `ironside_bundle.py update-config`, which sets the slot 1 size from the other partition sizes, for A/B updates (`ab`) or for in-place updates (`in-place`).
- The `ironside_bundle.py check` and `update-config` warning about a slot 1 size that fits neither App layout.
- The `ironside_bundle.py check` failure for a slot 1 that is too small to hold a UROT or alternative image update candidate.
  The `update-config` command warns about it.
- The `--ab` option of `build.py`, which limits the App to the size of the smaller App slot, so that its builds for slot 0 and slot 1 both fit.
- The `ironside_app_slot_state_get()` function of the App boot API, which reads the active slot and the stored slot request, the `IRONSIDE_APP_SLOT_ON_TRIAL` value of a request that boots on trial now, and the `IRONSIDE_APP_SLOT_TRIAL_FAILED` value of a failed trial of the active slot, and the `IRONSIDE_APP_SLOT_FLAG_ACTIVE_FAILED` flag that reports the failed trial while a request is stored.
  After a failed trial of the active slot, the alternative image boots until the active slot changes or a permanent request for the active slot is made.
- The `next`, `slot0` and `slot1` targets and the `--activate` option of `app_update.py`, for an IronSide DFU that makes A/B updates.
  The command uploads one build to the slot it is linked for, or of the builds for both slots the one for the target slot (`next` by default), and requests that slot permanently (the default), on trial, or not at all.
  It refuses to upload one build to the active slot unless that slot is named with `--target`, because the upload overwrites the running App.
- AUTHOP key revocation by UROT update, set with `ironside_bundle.py update-config --authop-revoke-gen`.
  A UROT update with the setting revokes the named AUTHOP generation and every older one on each device it reaches.
- The `fault_image` field of `struct ironside_boot_report`, which names the image that left the fault record.
- The `release_date` field in the `manifest.json` of firmware component archives on the `release` channel, which records the release date of the version.
  The `ironside_bundle.py show` command prints it for every archive, and `ironside_download.py` prints it for the `ironside-te-irot` and `ironside-te-urot` archives, or for every archive with `--verbose`.
- The change history of each IronSide TE component for each SoC and feature level, in `doc/component-changelogs/`.
- The `doc/ironside-te-releases.md` page, which lists the IronSide TE features by feature level, the fixed issues, and the component releases of each feature level by release date.
- `ironside_platform_glitchdet_mode_set()`, which with `IRONSIDE_PLATFORM_GLITCHDET_MODE_ALWAYS_ON` keeps the glitch detector on between calls, so later calls skip the 22 us wait for the detector to start.
  The detector draws significant current while it stays on.
  `ironside_platform_system_off()` and a reset select the default mode again.
- `ironside_platform_glitchdet_mode_get()`, which reads the glitch detector mode.
- `ironside_platform_hfpll_trim()` in `client/include/ironside_client/services/platform.h` trims the HFPLL against HFXO, which is the nRF54L errata [30] workaround.
  Call it while HFXO runs, and only with an IronSide TE that has the HFPLL trim.
- The `mainimage_mldsa65_g<gen>` and `altimage_mldsa65_g<gen>` keys of a keyset, which are the ML-DSA-65 keys that sign the main and alternative images.
  They pair with the ECDSA P-384 keys `mainimage_g<gen>` and `altimage_g<gen>`.
- `IRONSIDE_RAM_SECTION_SIZE`, `IRONSIDE_RAM_BOOT_STACK_ADDR` and `IRONSIDE_RAM_BOOT_STACK_SIZE` in the layout header, the boot verification stack, which is the RAM section that ends where the section holding APP-XRAM starts, and whose content does not survive any reset.
- The `--ikg-seed-select` option of `ironside_bundle.py update-config`, which takes `nordic`, `user` or `auto` and sets the IKG SEED selection of the base configuration.
  The default, `auto`, lets the provisioning firmware set the IKG SEED selection to User SEED when User SEED is Locked and to Nordic SEED otherwise.
  `ironside_install.py` accepts it.
- [Breaking change] `build-production-hex` refuses a bundle that names Nordic SEED while `provision-user-seed` is `yes`.
  Make sure to set the IKG SEED selection with `ironside_bundle.py update-config --ikg-seed-select` to `user` or `auto` before you build production programming artifacts for such a bundle.
- The `IRONSIDE_CLIENT_SUPPORTED_FEATURE_LEVEL` macro in `client/include/ironside_client/feature_level.h`, which gives the highest IronSide TE feature level whose features this IronSide Integration Kit supports.
  The IronSide Integration Kit `manifest.json` records the same feature level as `supported_feature_level`.
- The IronSide TE feature level of each firmware component archive, as `feature_level` in `manifest.json` and in the file name.
  The file name carries it as an `_fl<feature_level>_` field after the component identifier, such as `ironside-te-urot_fl1_nrf54lm20b-0.3.0.zip`.
- The feature level of each component in the listings of `ironside_download.py` and `ironside_bundle.py show`.
- Support for the nRF54LC10A: its part entry, partition and provisioning layouts, sample builds and a pre-built `hello_world_app_nRF54LC10-DK.hex`.
- The `IRONSIDE_CLIENT_PSA_CRYPTO_MAX_OPERATIONS` definition in `ironside_client/psa/crypto_extra.h`, the number of multi-part operations IronSide TE holds in progress at once.
- The `psa_purge_key()` function, which returns `PSA_SUCCESS` without a secure call.
  IronSide TE already removes a persistent key's material from RAM at the end of every call that uses it.
- `UICR.OTP` data in the App component, which production programming writes with the rest of UICR.
  `create_component_archive.py` keeps the `UICR.OTP` words that the application HEX carries beside the firmware.
- Read access to `UICR.OTP` from non-secure code through `ironside_platform_mem_read()`.
- Write access to erased `UICR.OTP` words from non-secure code through `ironside_platform_mem_write()`.
  A call that targets a word that is not erased returns `PSA_ERROR_ALREADY_EXISTS` and writes nothing.

### Updated

- The `ironside_bundle.py sign-component` and `check` slot checks, which test an application image against slot 0 or slot 1, whichever the image is linked for, and refuse an application image that does not start at the base of either slot.
- [Breaking change] The names of the alternative image in the Client, which replace the DFU names: `ironside_client/services/alt_request.h` with `ironside_alt_request_set()`, `ironside_alt_request_get()` and `ironside_alt_request_clear()`, the `alt_reason` and `altimage_version` fields and the `altimage` region of `struct ironside_boot_report`, the `IRONSIDE_ALT_REASON_*` values, with `IRONSIDE_ALT_REASON_MAIN_SIGNATURE`, `IRONSIDE_ALT_REASON_MAIN_ROLLBACK` and `IRONSIDE_ALT_REASON_MAIN_UNAVAILABLE` for the main image reasons, `IRONSIDE_BOOTED_MAINIMAGE` and `IRONSIDE_BOOTED_ALTIMAGE`, and the `IRONSIDE_NVM_ALTIMAGE_*` and `IRONSIDE_BASECONF_PARTITIONS_ALTIMAGE_SIZE4KB` definitions.
  The values and the layout of the report do not change.
  Make sure to use the new names in application code.
- [Breaking change] The names of the alternative image in the host tools, which replace the DFU names: the `--altimage-size-kb`, `--alt-trigger-gpio`, `--no-alt-trigger-gpio` and `--alt-trigger-resetreas` options and the matching profile keys, the `alt` role of `--component`, `--role` and `--counters`, the `mainimage` and `altimage` values of `adac.py boot-mode`, the `altimage` partition of the `read_partitions.py` report, the `alt` names in the `ironside_bundle.py show` output, and the `mainimage` and `altimage` names of the booted image in the `adac.py boot-report` output.
  Make sure to use the new names in profiles and scripts, and to prepare bundles again with this release of the tools.
- [Breaking change] The `--component` option of `create_component_archive.py`, which replaces `--role` and names the component to package, as the other bundle tools do, and the `ironside-te-mainimage` component, which replaces `ironside-te-app` for the main image.
  Make sure to pass `--component mainimage` in scripts that package the main image, and to package it again for a bundle.
- [Breaking change] The ALTIMAGE size, which `ironside_bundle.py update-config --altimage-size-kb` no longer accepts as 0.
  The alternative image is the updater that installs the main image.
  Make sure that every bundle provisions an ALTIMAGE partition.
- [Breaking change] The App images that `sign.py` and `ironside_bundle.py sign-component` sign, which now set the `IMAGE_F_ROM_FIXED` header flag with the base of the slot the App is linked for as the load address.
  IronSide TE boots an App only from the slot its header names, and `app_update.py` uses the header to pick the build for a slot, also from an `--ota-image` artifact.
  Make sure to sign every App again with this release.
- [Breaking change] The `app_update.py` targets, which now follow the App update method that IronSide DFU reports in the SMP bootloader info `mode` answer.
  IronSide DFU from this release makes in-place updates, so `app_update.py` refuses the `candidate` target with it.
  Make sure to use `--target app`, the default.
- `ironside_update.py` warns that a UROT or alternative image candidate replaces the App image in the update slot, when that slot holds one.
- `ironside_bundle.py check` warns about, and `build-production-hex` and `ironside_install.py` refuse, a bundle App linked for slot 1, because installation makes slot 0 the active slot.
  `sign.py` signs an App HEX linked into slot 1 against the slot 1 size.
- The version headings of the firmware component changelogs, which now state the release date of each version.
- The upload in `ironside_update.py` and `app_update.py`, which now sends each chunk as large as the SMP buffer that IronSide DFU reports, so an update uploads faster.
- [Breaking change] `sign.py`, which now writes a 32-byte `ih_hdr_size`, so the gap up to the vector table at 0x800 is image body, signed and encrypted with it.
  Make sure the device runs IROT and UROT from this release before installing an image signed this way, because an earlier IROT or UROT boots it at the wrong address.
- `IRONSIDE_IMAGE_HEADER_SIZE` of the client's `image.h`, renamed `IRONSIDE_IMAGE_ENTRY_OFFSET` because the value is where IronSide TE boots the vector table, not the header size.
- `ironside_bundle.py check` and `show`, which count the application key space for the RRAM record store of the URoT storage.
  They refuse a UROTSTORAGE larger than 32 kB, and `update-config --urotstorage-size-kb` refuses to set one.
- [Breaking change] The signing of the main and alternative images, which now adds an ECDSA P-384 and an ML-DSA-65 signature and both public keys, 5510 bytes of TLVs instead of 241.
  The `-k`/`--key` option of `sign.py` is removed, because one PEM file cannot hold both keys.
  Make sure that a flow that signed with a single PEM file, such as one read from a CI secret, passes `--keyset dir:<path>` instead, with a directory that holds `mainimage_g<gen>.pem` and `mainimage_mldsa65_g<gen>.pem`, or `altimage_g<gen>.pem` and `altimage_mldsa65_g<gen>.pem` for an alternative image, under exactly these names.
- [Breaking change] The default ALTIMAGE partition size, which is now 48 kB instead of 32 kB.
  SLOT1, APPSTORAGE, UROTSTORAGE and ALTIMAGE each move 16 kB toward the start of the NVM, and the SLOT0 partition is 16 kB smaller.
  The IronSide DFU image no longer fits in 32 kB once it carries the hybrid signature.
- The bundle check of `ironside_bundle.py`, which now names a main or alternative image signed with ECDSA only, which IronSide TE refuses.
  Sign such an image again with `ironside_bundle.py sign-component`.
- The provisioning batches, which now select the IKG SEED entry before the first operation that derives from it.
- [Breaking change] The `ikg-seed` provisioning configuration, which is now `provision-user-seed` with the values `no` and `yes`.
  `yes` enrolls User SEED and leaves Nordic SEED as it is, and provisioning no longer revokes an IKG SEED entry.
  Make sure to create bundles again with this release and set `--provision-user-seed` with `ironside_bundle.py update-config`, because a bundle that carries `ikg-seed` is refused.
- [Breaking change] The key ids of a keyset, which name each key by its role: `altimage_g<gen>`, `mainimage_g<gen>` and `authopkey_g<gen>` instead of `dfu_p384_g<gen>`, `app_p384_g<gen>` and `authopkey_p384_g<gen>`, `urot_p384_g<gen>` and `urot_mldsa65_g<gen>` instead of `hybrid_p384_g<gen>` and `hybrid_mldsa65_g<gen>`, and `fw_kek_g<gen>` instead of `ota_kek_g<gen>`.
  This release cannot read the keys of a keyset that an earlier release created, including the AUTHOP key that authenticates the erase of a device in the PRoT Provisioning or Secured state.
  Make sure to erase each such device with `adac.py erase-all` of the release that installed it before you update, and to create a new keyset with `iron_keychain.py new` and reinstall IronSide TE with it after the update.
- The `iron_keychain.py list` output, which shows the key type and the use of each IronSide key, and the `ironside_bundle.py show` output, which names what each role's verification key verifies.
- The IronSide Integration Kit version, which now writes its counter with two digits, such as `2026.11.00`, so that a listing of release names sorts by date.
- [Breaking change] `dfu_encrypt.py`, which now writes an MCUboot encrypted image with the image key in the `IMAGE_TLV_ENC_KW` TLV, in place of the 57-byte envelope.
- `sign.py`, which now sets `IMAGE_F_ENCRYPTED_AES256` and adds the `IMAGE_TLV_SHA256` image hash to every image it signs.
- `dfu_upload.py`, which now sends the wrapped image key before the upload, because IronSide DFU refuses an upload without it.
  It first checks that the device's bootloader info names IronSide.
- [Breaking change] The required `mcu-manager` version, which is now 0.12.3 or later.
  Make sure that `nrfutil mcu-manager --version` reports 0.12.3 or later.
- `smp_boot_report.py` and `dfu_upload.py`, which now address IronSide DFU's SMP group 0x17E0 in place of 64.
- [Breaking change] The client calls IronSide TE with the service handle and three register arguments instead of a pointer to `struct ironside_client_call_params`, and needs an IronSide TE release with the same change.
  `ironside_client_call()` keeps its signature.
  The new `ironside_client_call_values()` calls a service that takes plain values, and `IRONSIDE_CLIENT_HANDLE_VALUES` (`0x00008000`) marks the handles of those services.
  `IRONSIDE_CLIENT_PLATFORM_RRAMC_LOWPOWERCONFIG_HANDLE` (`0x40008500`) replaces the RRAMC low-power on and off handles and takes an `enum ironside_platform_rram_power_mode` value as its first argument.
  The System OFF and system reset handles change to `0x40008501` and `0x40008502`.
- [Breaking change] The PSA key slot storage size that `ironside_bundle.py update-config --key-slot-storage-size-bytes` and the base-profile key `key-slot-storage-size-bytes` accept, which is now 1536 to 42496 bytes at 192 bytes per slot.
  Make sure to rebuild the application for its bundle, since the non-secure RAM start for a given storage size moves down by 256 bytes.
- The space for application keys that `ironside_bundle.py show` and `check` report, which is now 96 bytes less in every UROTSTORAGE size.
  A persistent key holds up to 145 bytes of key material instead of 97, and IronSide TE keeps two keys of that size in reserve.
- [Breaking change] The provisioning scripts now encode provisioning ABI version 8 and report result statuses by their PSA status code names.
  Make sure to use the provisioning firmware from the matching IronSide TE release.
- `read_partitions.py` now also shows the RAM layout that the key slot storage size of the base configuration gives, for a device or for base configuration artifacts.
  The RAM layout includes VPRCTX-RAM and the reserved top of RAM.
- The artifact argument of `read_partitions.py` now takes several artifacts and merges them.
  Pass the IROT and UROT images together to get the partition sizes and the key slot storage size.
- [Breaking change] `ironside_platform_rram_power_mode_set()` replaces `ironside_platform_rramc_lowpowerconfig_on()` and `ironside_platform_rramc_lowpowerconfig_off()`.
  It takes an `enum ironside_platform_rram_power_mode`: `IRONSIDE_PLATFORM_RRAM_POWER_MODE_LOW_LATENCY` keeps the RRAM in standby, as `_on()` did, and `IRONSIDE_PLATFORM_RRAM_POWER_MODE_DEFAULT` powers it off while idle, as `_off()` did.
  `IRONSIDE_CLIENT_PLATFORM_RRAMC_LP_STANDBY` and `IRONSIDE_CLIENT_PLATFORM_RRAMC_LP_POWER_OFF` are removed.
- `ironside_platform_rram_power_mode_set()` is never refused with `IRONSIDE_ERROR_CALL_IN_FLIGHT`, so an interrupt handler can call it while another call is in flight.
  They need an IronSide TE release with the same change.
- The security counter that `sign.py` and `ironside_bundle.py sign-component` give a UROT or alternative image that has image metadata, when you pass `--version`.
  They now keep the counter that the image already carries, because it holds the security epoch of the release.
- The security counter of UROT and alternative images in the `ironside_bundle.py` output, which now shows it as a security epoch and a version.
- [Breaking change] The definitions of the `alt_request.h`, `boot_report.h`, `devmgmt.h`, `platform.h` and `psa/initial_attestation.h` functions, which are now compiled in `services.c` instead of being inline in the client headers.
  An application must build `services.c` as well.
  The headers only declare these functions, and the `ironside_client/internal/` headers for these services are gone.
  `struct ironside_client_platform_mem_write_pair` is defined in `platform.h`.
- [Breaking change] The location of the `alt_request.h`, `boot_report.h`, `devmgmt.h` and `platform.h` headers, which are now in `ironside_client/services/`.
  The new `ironside_client/services.h` header includes all four.
- [Breaking change] The names of the APP and DFUBANK partitions, which are now SLOT0 and SLOT1: the `--slot1-size-kb` option and base-profile key, the `slot0` and `slot1` fields of `struct ironside_boot_report` and of the `adac.py boot-report` output, the `IRONSIDE_NVM_SLOT0_*` and `IRONSIDE_NVM_SLOT1_*` definitions of the Client, the `IRONSIDE_BASECONF_PARTITIONS_SLOT1_SIZE4KB` definition of the bundle configuration header, and the `slot0` and `slot1` rows of the `read_partitions.py` report.
  Make sure to use the new names in profiles, scripts and application code.
- [Breaking change] `ironside_platform_system_reset()`, which now takes an `enum ironside_platform_reset_type` argument that selects a soft reset, a CTRL-AP soft reset or a CTRL-AP pin reset, and works only with an IronSide TE that has reset types.
  Make sure to pass `IRONSIDE_PLATFORM_RESET_SYSTEM` for the reset the function issued before, and to update UROT together with the application.

### Removed

- The `-H/--header-size` option of `sign.py`, because IronSide TE boots every image from the fixed entry offset 0x800.
- [Breaking change] The `--build-only` option of `app_update.py` and `ironside_update.py`.
  Make sure to write OTA packages with `ironside_bundle.py build-ota-package` instead.

### Fixed

- An issue where `iron_keychain.py` suggested installing the `keyrings.alt` package when the session had no usable OS keyring.
  `iron_keychain.py` now reports a missing or locked OS keyring and suggests a directory-based keyset as the alternative.
  The quick start now checks that the OS keyring is usable in its first step.
- An issue where `ironside_bundle.py build-production-hex` left out the application that the bundle carries.
  The single-phase HEX and the first two-phase HEX now hold the signed application, and an unsigned one is refused.
- The documentation of `ironside_alt_request_set()`, `ironside_alt_request_clear()`, `ironside_alt_request_get()`, `ironside_platform_mem_read()` and `ironside_platform_mem_write()` gives `PSA_ERROR_PROGRAMMER_ERROR` (-129) as the status when the running IronSide TE predates the service, which is what IronSide TE returns for an unknown handle, instead of `PSA_ERROR_NOT_SUPPORTED`.

## 2026.10.1 - 2026-10-22

This IronSide Integration Kit release is the fourth prototype release and is intended to be used with IronSide TE 0.4.0 for all components for all supported SoCs.

### Highlights

Notable new features are:

- ECDSA P-384 keys for the application, IronSide DFU and ADAC, and ECDSA P-384 with ML-DSA-65 for UROT
- Configurable PSA key slot storage size
- IKG SEED check before provisioning, which is the new default
- New name: IronSide Integration Kit, formerly IronSDK
- New nRF54L15 layout, with a 19 KB IROT

### Added

- The application key space report of `ironside_bundle.py show` and `check`, which shows whether the application keys fit in the space a device has for them.
- The `--key-slot-storage-size-bytes` option of `ironside_bundle.py update-config` and the base-profile key `key-slot-storage-size-bytes`, which set the PSA key slot storage size.
- The `ironside_bundle.py export-config --app-header` command, which writes the bundle configuration header that an application is built against.
- The `--ram` option of `read_partitions.py`, which reads the RAM layout a device booted with from the boot report.
- The `ram_ns` field of `struct ironside_boot_report`, which is the non-secure RAM window in effect.

### Updated

- The keyset key types, which are ECDSA P-384 for the application, IronSide DFU and AUTHOP keys, and ECDSA P-384 with ML-DSA-65 for UROT.
- The `sign.py` signatures, which use the new key types and are deterministic.
  `-k` takes an ECDSA P-384 key for the application and IronSide DFU.
- The `adac.py` authentication, which uses ECDSA P-384 (ADAC cryptosystem `0x0A`) and takes an ECDSA P-384 key with `--authop-key`.
- [Breaking change] The default `ikg-seed` provisioning configuration, which is now `check` instead of `nordic`.
  Make sure to set `--ikg-seed` with `ironside_bundle.py update-config` for a bundle that provisions new devices.
- The IKG SEED checks during provisioning, which stop before anything is written to a device that is seeded differently from the bundle configuration.
- The maximum number of application keys in a provisioning batch (now 48, down from 50).
- The product name, which is IronSide Integration Kit instead of IronSDK.
  The release archive is `ironside-integration-kit_<version>.zip`, unpacking to a directory of the same name, and its `manifest.json` names `ironside-integration-kit`.
- The names in the sample library and the build, which follow the new product name.
  The `ironsdk_*()` functions and the `ironsdk_*.h` headers are `integration_kit_*()` and `integration_kit_*.h`, the console markers `IRONSDK_TEST_*` are `INTEGRATION_KIT_TEST_*`, the `IRONSDK_*` environment and CMake variables are `IRONSIDE_INTEGRATION_KIT_*`, and the Zephyr module is `ironside-integration-kit`, so its directory variable is `ZEPHYR_IRONSIDE_INTEGRATION_KIT_MODULE_DIR`.
- The nRF54L15 layout, which places UROT at `0x00005000` with a 120 KB slot.
- The handling of a service call that does not return, which IronSide TE now leaves in flight instead of resetting the device with a watchdog.
  See "Calls that the application keeps from returning" in the user guide.
- [Breaking change] The PSA Crypto wrappers, which are compiled in `client/src/psa_crypto.c` instead of being inline.
  Make sure to add every source in `client/src/` to the application build.
- The `ironside_client/psa/crypto_extra.h` header, which no longer includes `crypto_values.h`.
- [Breaking change] The `ironside_client/layout.h` header, which requires the bundle configuration header and derives the partition addresses, the non-secure RAM start and the PSA key slot count from it.
  Make sure to build the application for the bundle the device is installed from.
- The provisioning firmware start addresses in the factory J-Link scripts and the production programming guide, which are now entry point `0x20012800` and vector table `0x20013000`.
- The `uart.py` port selection, which takes `--serial-number` and no longer asks which port to use.
  It refuses to choose between several probes.

### Removed

- [Breaking change] The `IRONSIDE_RESET_REASON_*` macros.
  Make sure to test the boot report's `reset_reason` field with the MDK `RESET_RESETREAS_*_Msk` masks instead.
- The `--port-by-path` option of `app_update.py` and `ironside_update.py`.
  `--port` takes the port name as given and no longer accepts a glob.

### Fixed

- An issue where `ironside_download.py` and `ironside_bundle.py init` hung when the OS keyring was locked and the session had no display, for example over SSH.
  They now fall back to `~/.netrc` or a browser sign-in.
- An issue where `app_update.py`, `ironside_update.py` and `smp_boot_report.py` could open the console port instead of the DFU SMP port on Windows and time out.
  The scripts now take the ports from the probe's own virtual serial port numbering.
- An issue where `smp_boot_report.py` did not accept `--serial-number`, which its error message suggests when several boards are attached.
- An issue where `smp_boot_report.py` timed out with "no SMP response" on an incomplete or corrupted response.
  It now reports the incomplete or corrupted response.

## 2026.10.0 - 2026-10-05

This IronSDK release is the third prototype release and is intended to be used with IronSide TE 0.3.0 for all components for all supported SoCs.

IronSide TE 0.3.0, and all other prototype releases (with major version 0) do not have compatiblity promises and it is therefore required to re-install IronSide TE.

See the user guide for re-installation of IronSide TE.

Notable new features are:

- ADAC boot report
- Reset service (must be used instead of NVIC_SystemReset)
- Secure services callable from non-secure interrupt context
- Provisioning of application keys with provisioning image

This release includes security fixes.

### Added

- `adac.py boot-report` authenticates over ADAC and prints the boot report of the last completed boot, using the new ADAC vendor command `BOOT_REPORT_GET`.
- `add_application_key.py` stores one of an application's own KMU keys in a key set.
  `ironside_bundle.py update-keys` provisions whatever application keys the key set holds.
- `ironside_bundle.py update-keys` provisions an application's own keys into its KMU slots, taking them from the key set `--keyset` names, alongside the verification keys and the OTA KEKs.
- Batched platform register services: `ironside_platform_mem_read()`, `ironside_platform_mem_write()`, and the single-register helpers `ironside_platform_reg_read()` / `ironside_platform_reg_write()`.
  One call takes at most 16 entries, and a write changes only the bits under its entry's mask.
- `--board-lfxo CAP_PF[,bypass]`, `--board-hfxo CAP_PF` and `--board-vreg dcdc|ldo` on `ironside_bundle.py update-config`, and the matching `board-lfxo`, `board-hfxo` and `board-vreg` keys in the image-configuration profile.
  They set the crystal load capacitances and the main regulator mode IronSide programs at boot, which no longer default to the DK values in the firmware.
  IronSide refuses to boot without them.
  `sign.py` fills any unset value with the DK value (LFXO 17 pF, HFXO 15 pF, DC/DC) and prints a warning.
- `struct ironside_boot_report` gains `app`, `dfubank`, `appstorage` and `dfuimage`, each a `struct ironside_boot_region` holding the address and size of that partition in the layout provisioned on the device.
  The struct grows to 164 bytes.
  Against an IronSide that does not report the layout, `ironside_boot_report_get()` returns a `report_length` shorter than the struct, which the caller treats as an error.
  `adac.py boot-report` prints the layout.
- New script `read_boot_error.py` decodes the BOOTFAIL word IronSide TE now publishes in the CTRL-AP mailbox when a stage halts: the stage and the halt reason.
  `--json` reports each field by value and by name.
- `--pof CODE[,noevent]` and `--no-pof` on `ironside_bundle.py update-config`, and the matching `pof` and `no-pof` keys in the image-configuration profile.
  `CODE` is the raw `REGULATORS.POFCON.THRESHOLD` code 0 to 15, whose voltage is specific to the part.
- The IronSDK now ships the production programming guide and the J-Link command files it uses, in `factory/`.
- The PSA Crypto service accepts `PSA_ALG_CMAC` (full length only) and `PSA_ALG_ECB_NO_PADDING` from the application, as the Bluetooth LE host requires.
  The client headers now define `PSA_ALG_ECB_NO_PADDING`.
- `ironside_platform_system_reset()` in `client/include/ironside_client/platform.h` resets the device through IronSide, which applies the nRF54L errata [63] workaround first.
  The reset reason on the next boot is SREQ.
  A Zephyr image that enables `CONFIG_IRONSIDE_CLIENT` gets it through `sys_reboot()` with no source change.

### Updated

- The hidden `--kms` alias for `--keyset` is gone from every tool.
  A script that still passes `--kms` fails with `unrecognized arguments` rather than reading a key source nobody meant.
- Editing the provisioning configuration needs no key source, but it has to happen before `update-keys`.
  After a later `update-config`, the tool names the members whose files are stale and `check` fails until `update-keys` runs again.
  `check` reviews a bundle without key access.
  `ironside_install.py` builds the install batch itself, so its key set now also supplies the OTA KEKs.
- `ironside_platform_mem_read()` now takes an array of secure addresses and returns one `uint32_t` per element (the retired single-range `{addr, len}` form used to handle `0x40000500`).
- The IronSDK user guide states that every firmware image in a bundle is an Intel HEX file and that a DFU image must start at the DFUIMAGE base, and its bundle listings show a 32 kB DFUIMAGE instead of 96 kB.
- The user guide's Isolation section now covers memory as well as peripherals: which parts of non-volatile memory and RAM a non-secure image can read, write and execute, how that depends on the booted image and the lifecycle state, the rules for NVM writes, secure-service buffers and DMA, and where an application reads the provisioned partition layout.
- `IRONSIDE_CLIENT_APPLICATION_KDK_ID` is renamed `IRONSIDE_CLIENT_MEXT_ID`, with no alias for the old name.
  The key ID is unchanged.
  The `psa_application_kdk` sample is renamed `psa_mext`.
- Secure services may be called from any non-secure context, thread or interrupt, one call at a time.
  The contract was previously thread context only.
  A second, concurrent call - including one made from an ISR that preempts a call already in flight - is refused with `IRONSIDE_ERROR_CALL_IN_FLIGHT` (-249, defined in the new header `ironside_client/error.h`) rather than producing an undefined result.
  IronSide previously returned `PSA_ERROR_BAD_STATE`.
- The recommended override for `ironside_client_lock_acquire`/`ironside_client_lock_release` is a blocking mutex that both hooks bypass in interrupt and pre-kernel context, where no lock that waits can be taken.
  A thread caller that takes the mutex is never the call that gets refused; an interrupt caller must handle `IRONSIDE_ERROR_CALL_IN_FLIGHT` by retrying later or deferring the work to a thread.
  An application whose interrupt-context caller can not tolerate a refusal may mask interrupts for the duration of every call instead, at the cost of that call's full duration in interrupt latency.
- IronSide makes `SYSRESETREQ` secure-only, so `NVIC_SystemReset()` or a direct AIRCR write from a non-secure image no longer resets the device.
  A bare-metal application must call `ironside_platform_system_reset()` instead.
  IronSide TE and IronSide DFU must be installed from the same release: an older IronSide DFU cannot reset itself after an upload under this IronSide TE.

### Removed

- `ironside_platform_gpio_pin_ctrlsel_set()` and the `IRONSIDE_PLATFORM_GPIO_CTRLSEL_*` macros.
  Route pads through a `GPIO.PIN_CNF` read-modify-write using the batched write service instead.
- The `reset-config` and `reset-keys` subcommands of `ironside_bundle.py`, and its `-k`/`--key PEM` option.
  A script that uses them now fails with an argument error.

### Fixed

- `ironside_bundle.py check`, `build-production-hex` and `ironside_install.py` refuse a bundle whose DFU image does not start at the DFUIMAGE base the bundle's partition layout gives.
  They previously installed it, and the DFU image did not start on any DFUIMAGE size it was not linked for.
  `update-config` and `import-config` warn about the mismatch.
- The samples' nrfx dependency now points at `github.com/nordicsemi/nrfx`, tag v4.2.1.
  Its earlier pin no longer resolved, so a fresh checkout of the sample dependencies failed.

## 2026.09.0 - 2026-09-11

This IronSDK release is the second prototype release and is intended to be used with IronSide TE 0.2.0.

IronSide TE 0.2.0, and all other prototype releases (with major version 0) do not have compatiblity promises and it is therefore required to re-install IronSide TE.

See the user guide for re-installation of IronSide TE.

Notable new features are:

- 54L15 support
- CTRLSEL service
- Sample demonstrating VPR support

### Added

- A PSA attestation token now carries the RFC 9783 boot-seed claim (`PSA_INITIAL_ATTEST_CLAIM_BOOT_SEED`, label 268), 32 public bytes that are the same in every token of a boot session and different across a reset, which grows `PSA_INITIAL_ATTEST_MAX_TOKEN_SIZE` to 620 bytes.
- Added support for the nRF54L15, which the SDK tools and samples now build for alongside the nRF54LM20A, nRF54LM20B and nRF54LV10A.
- `ironside_platform_gpio_pin_ctrlsel_set()` in `client/include/ironside_client/platform.h`: a request that selects which module drives a pad (`GPIO.PIN_CNF[n].CTRLSEL` -- the GPIO block, the VPR or GRTC) and reports the applied selection back, which an application cannot do itself because that field is admitted and read only from a secure transaction.
- PSA Crypto is now published as the standard PSA Crypto header set -- `crypto_types.h`, `crypto_values.h`, `crypto_struct.h`, `crypto_sizes.h` and `crypto_extra.h` (the `IRONSIDE_CLIENT_*` extensions) beside the `crypto.h` that already existed, all under `client/include/ironside_client/psa/` -- so code written against another implementation ports file for file, and including `crypto.h` alone still gives the whole API.
- `PSA_KEY_TYPE_DERIVE` is now declared; key-derivation secrets were already supported, but the constant was missing, so an application could only name that key type by writing its raw numeric value.

### Updated

- Each software component in a PSA attestation token now reports its version (software-components sub-claim key 4), which grows `PSA_INITIAL_ATTEST_MAX_TOKEN_SIZE` in `client/include/ironside_client/psa/initial_attestation.h`, so an application that sizes its token buffer with it needs a rebuild.
- The provisioning member of a prepared bundle is now container version 3, its configuration map having gained the IKG SEED entry, so a bundle prepared by an earlier tool reads as unreadable -- run `ironside_bundle.py update-keys` again.
- Added the nrfutil mcu-manager subcommand to the SDK tooling requirements.

### Removed

- Removed every byte offset into a PSA attestation token from `client/include/ironside_client/psa/initial_attestation.h`, so an application must now decode the token with a CBOR parser and look claims up by their `PSA_INITIAL_ATTEST_CLAIM_*` label -- against the token format the new `client/psa_attest_token.cddl` describes, as the `psa_initial_attestation` sample now does with the small standalone decoder in `samples/psa_initial_attestation/attest_cbor.c`.
- Removed the ctrlapsoft value from --dfu-trigger-resetreas, following its removal as a DFU-entry trigger in IronSide TE.

### Fixed

- Fixed the PSA attestation token's implementation-id claim (RFC 9783 label 2396), which reported a provisioned UICR field and so read as 32 bytes of 0xff on any device nobody supplied a value for: UROT now composes it from the part (FICR.INFO) and the IROT version, in the layout `scripts/lib/impl_id.py` encodes, so `update-config --psa-implementation-id`, the `psa-implementation-id` bundle-profile field and `scripts/lib/uicr.py`'s `IMPLEMENTATIONID_OFF`/`IMPLEMENTATIONID_LEN` are gone.
- Fixed the software-component measurements in a PSA attestation token, which covered a whole firmware partition rather than the image in it: each is now SHA-256 over the image's signed region, which `scripts/lib/mcuboot_image.py`'s `signed_region_sha256()` computes from a released image, so a verifier can hold the claim against a reference value.

## 2026.08.4 - 2026-08-31

### Added

- Initial release
