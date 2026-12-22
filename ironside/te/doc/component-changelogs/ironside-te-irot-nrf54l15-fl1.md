# Changelog

Change history for ironside-te-irot on nrf54l15.

## 0.5.0 - 2026-12-07

### Updated

- [Breaking change] The partition layout check, which refuses an ALTIMAGE size of 0 and halts the boot.
  Make sure that every device is provisioned with an ALTIMAGE partition.
- The boot entry of the UROT image, which is now its vector table at the fixed offset 0x800 into its slot, whatever the header's `ih_hdr_size`.
  An image whose entry lies outside its signed body is refused; images with a 0x800-byte header still boot.
- A SecureFault in IROT now halts it with the BOOTFAIL error SECUREFAULT.
  It used to escalate to a HardFault and report HARDFAULT.

### Fixed

- An issue where a non-secure watchdog (``WDT31``) that was still running from before the soft reset that starts a UROT update reset the device in the middle of the copy.
  IROT now feeds the ``WDT31`` during the copy only (ITE-I-4, introduced in 0.2.0).
- An issue where IROT reported a UROT update as applied and removed the candidate although the copy did not land, which left a corrupt UROT image that halted IROT on every boot.
  IROT now compares the copied image with the candidate and keeps the candidate on a mismatch, so the next boot retries the copy (ITE-I-2, introduced in 0.2.0).

## 0.4.0 - 2026-10-22

This release is not compatible with earlier releases.
Make sure to install IROT, UROT and UICR together from this release.

### Updated

- The UROT image verification, which requires both an ECDSA P-384 and an ML-DSA-65 signature and no longer accepts Ed25519.
- [Breaking change] The IROT partition, which grew from 16 KB to 19 KB, so this IROT boots only a UROT built for the same layout.
- [Breaking change] The IROT RAM layout, which is not compatible with earlier UROT releases.

## 0.3.0 - 2026-10-05

### Updated

- When IROT halts, it publishes a BOOTFAIL word in the CTRL-AP mailbox that names the stage and the halt reason.
  The earlier panic identifiers are replaced and not preserved.
  A CPU fault now halts with its own error code (ITE-F-12).
- Built on nRF Connect SDK v3.4.1 (previously v3.4.0), which brings Oberon PSA Crypto 2.1.0.
- IROT no longer disables the voltage glitch detector, which stays at its hardware reset state (enabled) for the whole boot chain and the application.
  A detector trigger resets the device.
- IROT no longer opens the CPU debug access port.
  Debug access is configured by UROT, so a debugger cannot attach to a device that halts in IROT.
  Read the halt reason from the CTRL-AP mailbox, and recover the device with CTRL-AP ERASEALL (ITE-F-13).

## 0.2.0 - 2026-09-11

### Added

- Initial release (ITE-F-1, ITE-F-12).

### Updated

- Moved the DECOMISSIONED field from UICR.IRONSIDE.UROT to UICR.IRONSIDE.IROT.
  This is a backwards incompatible change and a full IronSide TE reinstall is needed.
