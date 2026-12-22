# Changelog

Change history for ironside-te-prov-secure on nrf54lc10a.

## 0.1.0 - 2026-12-07

### Added

- [Breaking change] Provisioning ABI version 10, with the `select-ikg-seed` operation.
  The operation selects the IKG SEED entry the run derives from: Nordic SEED, User SEED, or auto, which selects User SEED when it is locked and Nordic SEED otherwise.
  When the selection in the base configuration is erased, it writes the selection, or with `commit` false keeps it for this run only.
  It checks a selection the base configuration carries.
- Support for the nRF54LC10A, as a component built for that part (ITE-F-15, ITE-F-16).
- [Breaking change] The `complete-urot-storage` operation of provisioning ABI version 10, which writes the completion record of the URoT storage after the rollback counters, the firmware update KEKs and the application keys.
  Make sure to build the provisioning batches with this release, because UROT refuses to boot on a URoT storage without the completion record.

### Updated

- The CRACEN IKG SEED entry that the provisioning image derives from, which is now the one the IKG SEED selection in the base configuration selects.
  The other entry can be in any state.
- `check-ikg-seed` with `seeding` 0, which now accepts a device with one SEED entry locked, whatever state the other entry is in.
- `check-ikg-seed` with `seeding` 1 and 2, which now require Nordic SEED locked with User SEED not locked, and User SEED locked with Nordic SEED in any state.
- [Breaking change] The provisioning ABI in `resources/interface.cddl`, which moved to version 8 and reports every result status as a PSA status code.
  Refer to the "Status codes" section of the production programming guide for details.
- The `provision-counter` operation for the main image and alternative image roles, which now initializes the UROT storage before it writes the counter.

### Removed

- [Breaking change] The `revoke-ikg-seed` operation and `check-ikg-seed` with `seeding` 3, because provisioning no longer revokes an IKG SEED entry.
  Make sure to rebuild every batch that uses them.
- [Breaking change] The `init-urot-storage` operation, which provisioning ABI version 10 no longer accepts.
  Make sure to build the provisioning batches with this release, because a batch that carries the operation does not decode.
