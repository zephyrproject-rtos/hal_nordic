# Changelog

Change history for ironside-te-urot on nrf54l15.

## 0.5.0 - 2026-12-07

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

### Fixed

- An issue where the boot report gave the alternative image reason `MAIN_SIGNATURE` when no main image was installed, which reads as a rejected image.
  UROT now reports `MAIN_UNAVAILABLE` when the main image header has no image magic number (ITE-I-7, introduced in 0.2.0).
- An issue where a fault record left by a boot that ended in a pin or CTRL-AP hard reset stayed in place and was reported as the cause of the next fault.
  UROT now discards a fault record that the reset reason does not allow it to report (ITE-I-8, introduced in 0.2.0).
- An issue where a non-secure watchdog (``WDT31``) that was still running from before the soft reset that starts a main image or alternative image update reset the device in the middle of the copy.
  UROT now feeds the ``WDT31`` during the copy only (ITE-I-4, introduced in 0.2.0).
- An issue where UROT started a stopped ``WDT31`` from the image configuration (``wdtstart``) with RR[0] added to the reload registers that an earlier image enabled.
  As a result, an image that feeds RR[0] alone ended in a watchdog reset.
  UROT now enables only RR[0] (ITE-I-5, introduced in 0.2.0).
- An issue where a secure service call whose IO vectors structure was not 4-byte aligned faulted the secure side and reset the device.
  UROT now rejects an IO vectors structure or IO vector array that is not 4-byte aligned with `PSA_ERROR_PROGRAMMER_ERROR` (ITE-I-9, introduced in 0.2.0).
- An issue where a secure service call that passed `NULL` IO vector arrays with a count of 0 made UROT copy from a null pointer, which the C language leaves undefined (ITE-I-10, introduced in 0.2.0).
- Fixed `ironside_platform_system_off()` resetting the device about 100 ms after it entered System OFF, before any wake source could wake it.
  IronSide TE now turns off the glitch detector before it enters System OFF (ITE-I-11, introduced in 0.3.0).
- A call with an unknown service handle and no input vectors returns `PSA_ERROR_PROGRAMMER_ERROR`, like every other call with an unknown handle, instead of `PSA_ERROR_INVALID_ARGUMENT` (ITE-I-12, introduced in 0.2.0).
- An issue where UROT reported a main image or alternative image update as applied and removed the candidate although the copy did not land, which lost the update.
  UROT now compares the copied image with the candidate and keeps the candidate on a mismatch, so the next boot retries the copy (ITE-I-2, introduced in 0.2.0).

## 0.4.0 - 2026-10-22

This release is not compatible with earlier releases.
Make sure to install IROT, UROT and UICR together from this release.

### Added

- The PSA key slot storage size in the base configuration, which sets how many PSA key slots IronSide TE offers and where non-secure RAM starts.
- The `ram_ns` field of the boot report, which is the non-secure RAM window in effect.

### Updated

- The condition that starts the decommission sequence, which is now only the exact value that the ADAC LCS Change command commits.
- The application and IronSide DFU image verification, which uses ECDSA P-384 over SHA-384 instead of Ed25519.
- The ADAC authentication, which uses ECDSA P-384 (ADAC cryptosystem `0x0A`) instead of Ed25519 (`0x05`).
- The attestation signer ID of the application and IronSide DFU components, which is now the SHA-256 of the component's verification key digest.
- [Breaking change] The UROT slot, which now starts at `0x00005000` and is 120 KB, so this UROT boots only behind an IROT built for the same layout.
- The handling of a service call that does not return, which UROT now leaves in flight instead of resetting the device with a watchdog.
  Every later call is refused with `IRONSIDE_ERROR_CALL_IN_FLIGHT` until a reset.
- [Breaking change] The UROT RAM layout, which is not compatible with earlier IROT releases.
- The number of PSA key slots on a device with the default storage size (now 8, down from 12).
  Non-secure RAM still starts at `0x20008000`.
- [Breaking change] The App and IronSide DFU rollback counters, which are now stored in the UROT storage (instead of being stored in KMU slots).
  Make sure to reprovision a device provisioned by an earlier release, starting from the Empty LCS.
- The replacement and deletion of UROT storage records, which now overwrite the old record, so `psa_destroy_key()` leaves no ciphertext of the key on the device.

### Removed

- The UROT BOOTFAIL codes `0x86` (`APP_COUNTER_LOCK`) and `0x87` (`DFU_COUNTER_LOCK`).

### Fixed

- An issue where a secure call that waits for CRACEN hung when the non-secure `AIRCR.PRIGROUP` was 6 or 7.
  The CRACEN interrupt priority raised for each call now accounts for the caller's group priority.

## 0.3.0 - 2026-10-05

### Added

- Added the Nordic vendor ADAC command `BOOT_REPORT_GET` (`0x8002`).
  It returns the boot report of the last boot that reached its boot decision, in the same layout the boot-report service uses.
  It requires a completed ADAC authentication in the same session and answers `UNAUTHORIZED` otherwise.
  No permission bit is needed (ITE-F-9, ITE-F-14).
- The boot report carries the non-secure partition layout IronSide resolved from UICR at boot: the address and size of the App, DFUBANK, APPSTORAGE and DFUIMAGE partitions.
  The report grows from 132 to 164 bytes, both from the boot-report service and from ADAC `BOOT_REPORT_GET` (ITE-F-9).
- Added the batched platform register services MEM_READ (handle `0x40000506`) and MEM_WRITE (handle `0x40000507`).
  One call takes up to 16 entries.
  Every entry is checked before anything is written, and a write changes only the bits under the entry's mask.
  A call with more entries or with an unaligned address returns `INVALID_ARGUMENT`, and an address or value bit outside the allow-list returns `NOT_PERMITTED`.
  The allow-list covers `OSCILLATORS.PLL.FREQ`/`CURRENTFREQ` (read only), `XOSC32KI.BYPASS`, `XOSC32KI.INTCAP`, `XOSC32M.CONFIG.INTCAP`, `REGULATORS.VREGMAIN.DCDCEN`, and `PIN_CNF` of every GPIO port, where only the `CTRLSEL` field can be written (ITE-F-7).
- The image configuration can enable the `REGULATORS` power-fail comparator, setting its `POF`, `THRESHOLD` and `EVENTDISABLE` fields.
  UROT merges them into the live register early in its boot and preserves every other bit, so the register's internal fields stay out of reach of a configuration.
  Releases ship with the comparator off.
  A threshold above the board's supply asserts `POFWARN` permanently, which blocks writes to non-volatile memory (ITE-F-4).
- The non-secure PSA Crypto service now accepts `PSA_ALG_CMAC` (full length only; a truncated CMAC is still refused) and `PSA_ALG_ECB_NO_PADDING` (encrypt and decrypt).
  These are the algorithms the Bluetooth LE host needs (ITE-F-5).
- Added the system reset service (handle `0x40000601`).
  It applies the nRF54L errata [63] workaround and then resets the device, and the next boot reports the reset reason as SREQ.
  UROT's own soft resets, including the reset after a fault, take the same path (ITE-F-7).
- Secure services can now be called from non-secure handler mode as well as thread mode.
  Previously only thread mode was supported, and a call from an ISR could overflow the secure stack and fault.
  For the duration of each call, the CRACEN interrupt is raised one priority level above the caller, so that crypto calls made from a high-priority ISR can complete (ITE-F-11).

### Updated

- The LFXO load capacitance and bypass setting, the HFXO load capacitance, and the main regulator mode (DC/DC or LDO) are now read from three BOARD words in the image configuration.
  Previously they were fixed at the DK values (LFXO 17 pF, HFXO 15 pF, DC/DC).
  All three words are mandatory: if any is unset, UROT halts with `BOARD_UNSET` and neither the application nor IronSide DFU boots.
  Capacitances are set in whole picofarads.
  When the IronSide Integration Kit signs UROT, it fills any unset BOARD word with the DK value and prints a warning (ITE-F-4).
- When UROT halts, it publishes a BOOTFAIL word in the CTRL-AP mailbox that names the stage and the halt reason.
  It replaces the `0xFA17` status word, whose reason and detail values are not preserved (ITE-F-12).
- The voltage glitch detector is disabled before the Application or DFU image starts.
  UROT enables it only while it handles a call from the non-secure image.
- Built on nRF Connect SDK v3.4.1 (previously v3.4.0), which brings Oberon PSA Crypto 2.1.0.
- A secure call made while another call is in flight, including one from an ISR that preempts it, now returns `-249` (`IRONSIDE_ERROR_CALL_IN_FLIGHT`) instead of `PSA_ERROR_BAD_STATE`.
- The NVM write service now masks non-secure interrupts for one 16-byte RRAM write line at a time instead of one 256-byte chunk, so the worst-case non-secure interrupt latency during a write is one line's write time.
  Large writes take somewhat longer.
- The voltage glitch detector is no longer disabled at boot and stays at its hardware reset state (enabled) when the application runs.
  `GLITCHDET` is secure, so the application cannot change it.
  A detector trigger resets the device.
- `SYSRESETREQ` is now secure-only (`AIRCR.SYSRESETREQS` is set), so `NVIC_SystemReset()` or a direct AIRCR write from a non-secure image no longer resets the device.
  A non-secure image has to reset through the system reset service.
  IronSide DFU must come from the same release as this UROT, because an older IronSide DFU cannot reset itself after an upload.

### Removed

- Removed the single-range platform read service (handle `0x40000500`) and the GPIO pin CTRLSEL service (handle `0x40000505`).
  They are replaced by MEM_READ and by a masked MEM_WRITE of `PIN_CNF.CTRLSEL`.
- UROT no longer applies the nRF54L15 errata [32] and [40] workarounds.
  IronSide TE applies only the errata the user guide lists (31, 37 and 63), and the application and IronSide DFU are responsible for any other errata.

### Fixed

- Fixed the System OFF service, which reset the device with reset reason SREQ instead of entering System OFF.

## 0.2.0 - 2026-09-11

### Added

- Initial release (ITE-F-1, ITE-F-2, ITE-F-3, ITE-F-4, ITE-F-5, ITE-F-6, ITE-F-7, ITE-F-8, ITE-F-9, ITE-F-12, ITE-F-13, ITE-F-14).
- Added the version sub-claim (RFC 9783 section 4.4.1, key 4) to every software component in the PSA attestation token, taken from the image slot's own header version and rendered fixed-width as `NNN.NNN.NNN+NNN`, which grows the token from 478/494/510 to 529/545/561 bytes for a 32/48/64-byte challenge (ITE-F-6).
- Added support for decommissioning via the ADAC LCS_CHANGE command (ITE-F-14).
- Added support for a second CRACEN IKG SEED: Nordic SEED occupies KMU slots 250-252 and User SEED 253-255, User SEED overriding Nordic SEED once it is enrolled, and UROT resolves which entry is active during its boot sequence.

### Updated

- Moved the DECOMISSIONED field from UICR.IRONSIDE.UROT to UICR.IRONSIDE.IROT.
  This is a backwards incompatible change and a full IronSide TE reinstall is needed.
- UROT now refuses to boot unless the six IKG SEED slots are in one of the three states the specification accepts -- Nordic SEED locked with User SEED revoked, both locked, or Nordic SEED revoked with User SEED locked -- otherwise halting with 0xFA1702xx over the CTRL-AP mailbox, whose detail byte reports (Nordic SEED << 4) | User SEED, so a device provisioned before User SEED existed reads (locked, empty) = 0x10 and must have User SEED settled in a provisioning lifecycle before this UROT is installed on it.
- The non-secure PSA key policy now withholds both IKG SEED slot spans, where User SEED's slots 253-255 were previously reachable from non-secure code during a provisioning lifecycle.

### Removed

- Removed CTRLAPSOFT as a DFU-entry reset-reason trigger.

### Fixed

- Fixed the PSA attestation token's software-component measurements, which hashed a whole partition slot -- including the tail an update does not erase, so two devices running identical firmware could report different values: each is now SHA-256 over the image's signed region (header, body and protected TLVs), the same bytes IronSide verifies before booting the image, with a slot holding no parseable image measuring as the hash of zero bytes.
- Fixed the PSA attestation token's profile-definition claim, which named a URI RFC 9783 section 4.5.2.1 does not permit, to `tag:psacertified.org,2023:psa#ironside-----`, padded to the previous claim length so the token size is unchanged.
