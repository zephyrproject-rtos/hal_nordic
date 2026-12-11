# Changelog

Change history for ironside-te-irot on nrf54lc10a.

## 0.1.0 - 2026-12-07

### Added

- Support for the nRF54LC10A, as a component built for that part (ITE-F-1, ITE-F-12, ITE-F-13).

### Updated

- [Breaking change] The partition layout check, which refuses an ALTIMAGE size of 0 and halts the boot.
  Make sure that every device is provisioned with an ALTIMAGE partition.
- The boot entry of the UROT image, which is now its vector table at the fixed offset 0x800 into its slot, whatever the header's `ih_hdr_size`.
  An image whose entry lies outside its signed body is refused; images with a 0x800-byte header still boot.
- A SecureFault in IROT now halts it with the BOOTFAIL error SECUREFAULT.
  It used to escalate to a HardFault and report HARDFAULT.
