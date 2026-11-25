# Changelog

Change history for ironside-te-urot on nrf54lc10a.

## 0.1.0 - 2026-12-07

This release verifies the main and alternative images with ECDSA P-384 and ML-DSA-65 signatures together.
Make sure to reinstall each device with a keyset that holds the new ML-DSA-65 keys, and to sign its main and alternative images with this release's tools.

The URoT storage changes its format in this release, and a UROT update installs no base configuration.
Make sure to reinstall every device with this release instead of updating its UROT.

### Added

- The support for A/B updates of the main image.
  Slot 0 and slot 1 are both main image slots, and the main image runs in place from the active slot, which is executable, while the update slot is writable and never executable.
  IROT and UROT look for an update candidate in slot 1, then in slot 0, and apply at most one per boot.
- [Breaking change] The main image placement check, which refuses a main image unless its header sets the `IMAGE_F_ROM_FIXED` flag with the base of the slot that holds the image as its load address.
  A refused slot request reports `IRONSIDE_SLOT_REQUEST_REFUSED_IMAGE`, and a refused active slot boots the alternative image with `IRONSIDE_ALT_REASON_MAIN_SIGNATURE`.
  Make sure to sign every main image again with `sign.py` or `ironside_bundle.py sign-component` from this release.
- The BOOTFAIL code 0x98 `UROT_STORAGE_WRITE`, with which UROT halts when it cannot store the start of a trial of the active slot, instead of booting the unconfirmed main image outside a trial.
- The fault trigger of the image configuration, which makes UROT boot the alternative image on the boot after a non-secure fault that left a fault record.
- The GET operation of the App boot service, which returns the active slot and the stored slot request.
  A slot request stays stored until a boot that runs the main image applies or refuses it, so GET still returns a request after a boot into the alternative image.
- The failed-trial mark of the active slot, which UROT sets when a trial of the active slot ends without a confirm or fails the secure boot.
  While it is set, a boot that applies no slot request runs the alternative image with `IRONSIDE_ALT_REASON_TRIAL_FAILED`, until the active slot changes or a permanent slot request for the active slot clears it.
- AUTHOP key revocation by UROT update, where the image configuration names the newest AUTHOP generation to revoke.
  On each boot, before the ADAC gate, UROT revokes that generation and every older one and clears any ADAC debug grant.
- The `fault_image` field of the boot report, which names the image that left the fault record.
- The BOOTFAIL code 0x9A `BOOT_STACK_CONTEXT`, which UROT reports when the boot verification stack is entered from an exception handler or after the handover to the non-secure firmware.
- The BOOTFAIL code 0x9B `BOOT_STACK_WIPE`, which UROT reports when the boot verification stack does not read back as zero after it clears the stack before the handover to the non-secure firmware.
- A glitch detector mode service at `0x40008504`.
  With `arg0` 1, the glitch detector stays on between secure service calls, so the calls skip the 22 us startup wait.
  With `arg0` 0, each call turns it on and off again.
  System OFF and a reset turn it off.
- A glitch detector mode read service at `0x40008505`.
  It returns the mode as the status of the call.
- The HFPLL trim secure service, the nRF54L errata [30] workaround, which the App calls while HFXO runs.
- The loading of the selected IKG SEED entry at every boot.
  UROT loads and locks the SEED in CRACEN before it starts the main image or the alternative image, and the new BOOTFAIL code 0x99 reports `IKG_SEED_LOAD` when the SEED cannot be loaded.
- [Breaking change] The IKG SEED selection in the base configuration, which selects Nordic SEED or User SEED as the active CRACEN IKG SEED entry.
  UROT boots only when the three KMU slots of the selected entry are Locked, whatever state the other entry is in, and blocks the KMU slots of the unselected entry that hold a value until reset.
  The BOOTFAIL codes 0x8B and 0x8D now report `IKG_SEED_INVALID` and `IKG_SEED_SELECTION_INVALID`, 0x8C is no longer used, and the new code 0x97 reports `IKG_SEED_BLOCK`.
  Make sure to reinstall the device with an IronSide Integration Kit that writes the selection.
- `MEMCONF.POWER[0].RET`, and `RET2` on the nRF54L15, in the platform register read and write services.
  A write changes only the bits of the RAM sections that do not overlap secure RAM.
- `MEMCONF.POWER[1].RET`, and `RET2` on the nRF54L15, in the platform register read and write services.
  Its `MEM0` bit retains the VPR's context.
- Support for the nRF54LC10A, as a component built for that part (ITE-F-1, ITE-F-2, ITE-F-3, ITE-F-4, ITE-F-5, ITE-F-6, ITE-F-7, ITE-F-8, ITE-F-9, ITE-F-10, ITE-F-11, ITE-F-12, ITE-F-13, ITE-F-14).
- Read access to `UICR.OTP` through the platform register read service (handle `0x40000506`).
- Write access to erased `UICR.OTP` words through the platform register write service (handle `0x40000507`).
  A request that targets a word that is not erased returns `PSA_ERROR_ALREADY_EXISTS` and writes nothing.

### Updated

- [Breaking change] The measurement type of the alternative image's software component in the PSA attestation token, which is now `ALT` instead of `DFU`.
  Make sure that attestation verifiers that match the software components by measurement type expect `ALT`.
- [Breaking change] The partition layout check, which refuses an ALTIMAGE size of 0 and halts the boot.
  Make sure that every device is provisioned with an ALTIMAGE partition.
- [Breaking change] The main image update flow, in which UROT no longer copies a main image candidate and leaves the install to the updater in ALTIMAGE.
  The main image boots from the active slot of a boot state that provisioning writes, and the active slot changes only on a slot request that a non-secure image makes through the main image boot service, permanently or on trial.
  Make sure to reinstall the device with `ironside_install.py --force` from this release, which erases the device and writes the boot state.
- The rollback counter and key-generation ratchet of the main and alternative images, which now happens before any image boots, on the first boot after an image is installed, whichever image that boot runs.
  A main image on trial does not ratchet until the first boot after its confirm.
- The order of the alternative image boot conditions, which is now a failed trial of the active slot, an explicit request, an alternative image trigger, then a failure of the main image's secure boot.
  The triggers are evaluated whether or not the main image is valid, and an explicit request or a trigger boots the main image when the alternative image is not valid.
- The boot entry of the main and alternative images, which is now its vector table at the fixed offset 0x800 into its slot, whatever the header's `ih_hdr_size`.
  An image whose entry lies outside its signed body is refused; images with a 0x800-byte header still boot.
- [Breaking change] The verification of the main and alternative images, which now requires an ECDSA P-384 and an ML-DSA-65 signature that both verify, as IROT requires for UROT.
  UROT refuses an image that carries only an ECDSA P-384 signature.
- [Breaking change] The main and alternative image key records in UICR, which now hold the SHA-256 of the generation's ECDSA P-384 public key followed by its ML-DSA-65 public key.
- [Breaking change] The last whole 32 kB RAM section of APP-RAM that precedes the section holding APP-XRAM, which UROT now uses as the boot verification stack during every boot, clears before the non-secure image starts and keeps out of RAM retention.
  Make sure that the main and alternative images keep no data there across any reset, such as retained or `.noinit` data placed in that section.
- [Breaking change] `ironside_platform_system_off()`, which no longer clears RAM or VPR context retention.
  `RET` resets with every bit set, so an App that never writes it retains all its RAM and the VPR context in System OFF.
  Clear the retention bits the App does not need before calling `ironside_platform_system_off()`.
- [Breaking change] The secure entry at `0x00021000` takes the service handle in `r0` and three arguments in `r1` to `r3`, instead of a pointer to a parameter structure that holds the handle.
  A service that takes IO vectors gets the address of its vectors in `r1`.
  The RRAMC low-power, System OFF and system reset services take plain values, and their handles carry bit 15 (`0x00008000`).
  One RRAMC low-power mode service at `0x40008500` replaces the on and off services at `0x40000503` and `0x40000504`, and takes the RRAM power mode as its first argument: default (0), which powers the RRAM off while idle, or low latency (1), which keeps it in standby.
  System OFF and system reset are at `0x40008501` and `0x40008502`, and system reset takes its reset type as its first argument.
  An application must be rebuilt with the matching IronSide Integration Kit client.
- The RRAMC low-power, System OFF and system reset calls read nothing from non-secure memory and skip the call setup of the other services, so an RRAMC low-power call takes about a third of its previous time.
- The number of PSA multi-part operations that can be in progress at the same time, which is now 4 instead of 3, a password-authenticated key exchange being one of them.
- [Breaking change] The size of a PSA key slot, which is now 192 bytes instead of 160 to hold SPAKE2+ keys, so the 8 base slots take 1536 bytes and a device holds up to 221 slots.
  Make sure to reinstall a device whose base configuration sets a key slot storage size instead of updating its UROT.
- The largest persistent key, which is now 145 bytes of key material instead of 97, the largest key IronSide TE holds, so every key the application can create can also be persistent.
  The URoT storage keeps two keys of that size in reserve, so every UROTSTORAGE size holds 96 bytes less for keys.
- The `ironside_platform_nvm_write()` service and the UROT storage writes, which now fail when the written data does not read back equal.
  `ironside_platform_nvm_write()` then returns `PSA_ERROR_HARDWARE_FAILURE`.
- The RRAMC low-power mode call is never refused with `IRONSIDE_ERROR_CALL_IN_FLIGHT`, so an interrupt handler can set the mode while another call is in flight.
  The call runs without the glitch detector.
- [Breaking change] The security counter of the UROT image, which now holds the security epoch of the release above the version, as `EPOCH << 20 | MAJOR << 16 | MINOR << 8 | PATCH`.
  Make sure to erase and reinstall a device that ran an earlier release, because the device refuses this release as a downgrade.
- [Breaking change] The system reset service, which now requires a reset type: a soft reset through `SYSRESETREQ`, a CTRL-AP soft reset or a CTRL-AP pin reset, each after the errata 63 workaround.
  Make sure to rebuild the application with an IronSide Integration Kit that has reset types, because UROT refuses a reset request without one.
- The BOOTFAIL codes for the completion record of the URoT storage, which are renamed after the check that raises them.
  0x90 is now `UROT_STORAGE_INCOMPLETE`, and 0x93 is now `UROT_STORAGE_COMPLETION_INVALID`.
- The file system of the URoT storage, which is now the granary record store instead of ZMS, which UROT no longer supports, with one copy of each record and the rollback counters and the completion record in a store of their own.
  The rollback counters and the completion record are protected by a CRC-32, so no boot step uses the MKEK, and a key that does not authenticate fails only when it is used.

### Removed

- The format record of the URoT storage, which nothing replaces: the granary record store is the only file system, and its mount refuses a storage that holds anything else.
  UROT instead requires the completion record that provisioning writes last, and refuses to boot with `UROT_STORAGE_INCOMPLETE` when the storage has none.
  UROT no longer raises `UROT_STORAGE_VERSION` (0x92).
