# Changelog

Change history for ironside-te-dfu-serial on nrf54lm20b.

## 0.5.0 - 2026-12-07

This release changes the OTA encryption format, the SMP image numbers and the IronSide SMP group.
Make sure the host tools that encrypt and upload an update come from the same release as the IronSide DFU image on the device.

### Added

- The main image slot list of the SMP image state response, which gives the image in each main image slot and the slot request that IronSide TE stores.
  The image in the active slot is listed as confirmed unless its trial failed, also while a slot request is stored.
- The SMP image state `test` and `confirm` commands, which request the main image slot that holds the image, on trial or permanently.
  A `confirm` of the image in the update slot switches to it.
- The refusal of an SMP upload into a main image slot that has a stored slot request, with `IMG_MGMT_ERR_NO_FREE_SLOT`, as MCUmgr refuses an upload into a pending slot.
  To upload into the slot, reset the device so that the next boot settles the request.
- The refusal of an SMP image state `test` or `confirm` that would replace a stored slot request for another slot, with `IMG_MGMT_ERR_IMAGE_ALREADY_PENDING`, as MCUmgr refuses one while an image is pending.
  A `test` or `confirm` of the slot of the stored request sets whether it is a trial or permanent.
- The refusal of an SMP upload into the active slot of an image that is not a main image, with `IMG_MGMT_ERR_INVALID_SLOT`, because a UROT or alternative image update candidate there would replace the running main image.
  A main image signed without the slot address in its header is refused the same way, before anything is written.
- The permanent request of slot 0 when a main image upload to slot 0 completes, which makes slot 0 the active slot and ends a failed trial of the main image that the upload replaced.
  To run the new main image on trial, send `test` after the upload.
- The refusal by the overwrite IronSide DFU image of an application update candidate that is larger than slot 0, which it reports as `app candidate: err=-27` on its console and, at the end of an SMP upload, as `IMG_MGMT_ERR_INVALID_IMAGE_TOO_LARGE`.
- [Breaking change] The SMP command ENC_KEY (group 0x17E0, command 2), which takes the wrapped key of the next upload so that IronSide DFU decrypts each chunk as it arrives.
  IronSide DFU refuses an upload that no ENC_KEY command preceded.
- The bootloader info answer of the SMP OS group (group 0, command 8), which names `IronSide` where MCUboot answers `MCUboot`.
  A client reads it to learn that it must send ENC_KEY before an upload.
- The SMP MCUmgr parameters command, which reports the SMP buffer size and count that a client uses to size its upload chunks.
- The SMP slot info command, which lists both App slots with their size and the upload image number that writes each.
- The answer to the SMP bootloader info `mode` query, which is MCUboot mode 7 (firmware loader) with `no-downgrade` false.
  IronSide TE refuses an image with a lower security counter at boot, not at upload.
- The `fault`, `fault_image`, `layout` and `app_boot` fields of the IronSide SMP boot report, which carry the fault report, the partition layout and the App boot state of the IronSide TE boot report.

### Updated

- The SMP upload `image` numbers, which now follow MCUmgr's direct-upload numbering.
  Image 1 writes slot 0, image 2 writes slot 1, and image 0 writes the update slot.
- [Breaking change] The main image uploads that IronSide DFU accepts, which must now be linked for slot 0 and written to slot 0.
  IronSide DFU refuses any other main image when its upload starts, so it no longer stages a main image candidate in the update slot.
  Make sure to upload a main image with `app_update.py --target app`, the default.
- The `image` number 0 of an SMP upload to the in-place IronSide DFU image, which now writes an application in place, as stock MCUmgr clients expect from a firmware loader, and still stages every other image as an update candidate.
  IronSide DFU tells them apart by the image header in the first upload chunk, and refuses a first chunk shorter than the header.
- The key that the SMP command ENC_KEY takes, which now serves the next upload whatever `image` number the two commands name.
- [Breaking change] The `altimage_version` field of the boot report that IronSide DFU returns over SMP, which replaces `dfu_version`, and the `altimage` name of the alternative image version on its console.
  Make sure that SMP clients read `altimage_version`.
- [Breaking change] The IronSide DFU image, which is now linked for a 48 kB ALTIMAGE partition, because its hybrid signature adds 5.3 kB.
  The partition starts at `0x001F1000` on the nRF54LM20, `0x000F1000` on the nRF54LV10A and the nRF54LC10A, and `0x00171000` on the nRF54L15.
  Make sure to install it only on a device whose base configuration sets a 48 kB ALTIMAGE.
- [Breaking change] The OTA encryption format, which is now the MCUboot encrypted image: the image body is encrypted with AES-256-CTR and its key travels wrapped in the `IMAGE_TLV_ENC_KW` TLV, in place of the 57-byte envelope ahead of the image.
- [Breaking change] The `image` number of an SMP upload: 0, the default, now stages an update candidate for any image, and 1 writes the application in place.
- [Breaking change] The SMP group of the BOOT_REPORT and ENC_KEY commands, which is now 0x17E0 in place of 64, the first per-user group, which other software also uses.
- The feeding of a running WDT31, which IronSide DFU now also does when it starts and right before each reset it makes.
  The boot that follows an intentional reset gets the whole timeout.
- [Breaking change] The security counter of the IronSide DFU image, which now holds the security epoch of the release above the version, as `EPOCH << 20 | MAJOR << 16 | MINOR << 8 | PATCH`.
  Make sure to erase and reinstall a device that ran an earlier release, because the device refuses this release as a downgrade.

### Fixed

- An issue where the SMP image state response marked every installed image as permanent.
  MCUmgr sets that flag only on an image that waits to be installed without a test boot, so the response no longer sets it (ITE-I-3, introduced in 0.2.0).
- An issue where IronSide DFU fed the non-secure watchdog (``WDT31``) through RR[0] only.
  As a result, a DFU session that followed an alternative image request ended in a watchdog reset when the application had enabled more reload registers.
  IronSide DFU now feeds every enabled reload register (ITE-I-6, introduced in 0.3.0).

## 0.4.0 - 2026-10-22

### Updated

- The IronSide DFU RAM start, which moved up by 42 kB so that IronSide DFU runs under every PSA key slot storage size.

### Fixed

- An issue where SMP responses longer than one serial frame, such as the boot report, lost bytes on the DK's J-Link virtual serial port.
  The SMP UART now uses hardware flow control.

## 0.3.0 - 2026-10-05

### Added

- The console boot report lists the address and size of each non-secure partition.

### Updated

- The DFU image reads the update destinations, and the slot it runs from, from the IronSide boot report at runtime instead of using build-time addresses, so it follows the partition layout provisioned on the device.
  It requires an IronSide that reports the layout; without one it serves no uploads.

### Fixed

- The DFU image feeds the non-secure watchdog that IronSide TE starts from the image configuration's watchdog setting.
  Before, the watchdog reset the device during an update whenever the timeout was shorter than the update, so a device with a short timeout could not be updated.
  The image feeds it four times per timeout while its SMP server waits for requests, so a request that never completes still lets the watchdog reset the device.
- A secure call the DFU image makes can be preempted by another of its threads without faulting.
  The image stores the exception return state per thread and serializes its secure calls with a mutex.

## 0.2.0 - 2026-09-11

### Updated

- Raised the required IronSide TE UROT version to 0.2.0.
  The serial DFU image is otherwise unchanged, but UROT 0.2.0 is a backwards incompatible release needing a full IronSide TE reinstall, so this image is not released for a device running UROT 0.1.0.

## 0.1.0 - 2026-08-31

### Added

- Initial release (ITE-F-3).
