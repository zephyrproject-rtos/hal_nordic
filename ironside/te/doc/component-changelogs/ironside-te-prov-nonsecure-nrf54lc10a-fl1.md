# Changelog

Change history for ironside-te-prov-nonsecure on nrf54lc10a.

## 0.1.0 - 2026-12-07

### Added

- Support for the nRF54LC10A, as a component built for that part (ITE-F-15, ITE-F-16).

### Updated

- [Breaking change] The provisioning ABI in `resources/interface.cddl`, which moved to version 8 and reports every result status as a PSA status code.
  Refer to the "Status codes" section of the production programming guide for details.
