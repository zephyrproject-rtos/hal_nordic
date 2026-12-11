---
doc_type: user-guide
diataxis: reference
audience: user-facing
personas: [product-developer]
status: stable
scope: >-
  The IronSide TE features and fixed issues by feature level, and the component releases by
  release date. It leaves out the meaning of the feature level and the version identifiers, which
  the artifacts page describes.
---

# IronSide TE releases

This page lists the IronSide TE features, fixed issues, and component releases by feature level and release date.
For the meaning of the feature level, see [Feature level](artifacts-and-bundles.md#feature-level).

This page contains the following sections:

- [Features by feature level](#features-by-feature-level)
- [Fixed issues](#fixed-issues)
- [Release history](#release-history)
  - [Feature level 1](#feature-level-1)
    - [Features and changes](#fl1-features)
    - [Fixes](#fl1-fixes)
    - [Releases](#fl1-releases)
  - [Feature level 0](#feature-level-0)
    - [Features and changes](#fl0-features)
    - [Releases](#fl0-releases)

## Features by feature level

This section lists the IronSide TE features, the feature level that adds each feature on each SoC, and the first IronSide Integration Kit release that supports it.
A feature is available from the feature level in its **From feature level** column and in every higher feature level, unless stated otherwise.
The **From IronSide Integration Kit** column gives the first IronSide Integration Kit release that supports the feature level.

<table>
<tr><th>Feature</th><th>From feature level</th><th>SoC</th><th>From IronSide Integration Kit</th></tr>
<tr><td rowspan="5"><a id="ite-f-1"></a>ITE-F-1: Secure boot of the application firmware, with signature verification and rollback protection</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-2"></a>ITE-F-2: Memory and peripheral isolation of the secure and non-secure domains</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-3"></a>ITE-F-3: Firmware update of the application firmware and IronSide TE through the DFU image over serial SMP</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-4"></a>ITE-F-4: Base, image and provisioning configuration</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-5"></a>ITE-F-5: PSA Crypto secure service</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-6"></a>ITE-F-6: PSA Attestation secure service</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-7"></a>ITE-F-7: Platform secure service, including the reset service and batched register access</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-8"></a>ITE-F-8: DFU boot selection</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-9"></a>ITE-F-9: Boot report, including the partition layout</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-10"></a>ITE-F-10: Executable RAM region</td><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td>Not supported</td><td>Other SoCs</td><td>Not supported</td></tr>
<tr><td rowspan="5"><a id="ite-f-11"></a>ITE-F-11: Secure service calls from non-secure interrupt context</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-12"></a>ITE-F-12: Fault handling and boot failure codes</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-13"></a>ITE-F-13: Debugger access protection</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-14"></a>ITE-F-14: Authenticated debug (ADAC), including the ADAC boot report</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-15"></a>ITE-F-15: Application keys provisioned in the factory</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
<tr><td rowspan="5"><a id="ite-f-16"></a>ITE-F-16: Production programming</td><td>0</td><td>nRF54L15</td><td>2026.08.2</td></tr>
<tr><td>1</td><td>nRF54LC10A</td><td>2026.12.00</td></tr>
<tr><td>0</td><td>nRF54LM20A</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LM20B</td><td>2026.08.2</td></tr>
<tr><td>0</td><td>nRF54LV10A</td><td>2026.08.2</td></tr>
</table>

## Fixed issues

This section lists the fixed issues, the components and SoCs that each issue is fixed on, the release dates of the fixes, and the affected versions.
`affects A to B` gives the inclusive range of affected versions.
`A` is the version that introduced the issue, and `B` is the last version before the fix.
`affects A` means that only version `A` is affected.
N/A means the issue does not affect the component on that SoC.

<table>
<tr><th>Issue</th><th colspan="2">Fixed in</th></tr>
<tr><td rowspan="12">

<a id="ite-i-2"></a>ITE-I-2:<br>An issue where UROT reported a main image or alternative image update as applied and removed the candidate although the copy did not land, which lost the update.
UROT now compares the copied image with the candidate and keeps the candidate on a mismatch, so the next boot retries the copy.

</td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="12">

<a id="ite-i-4"></a>ITE-I-4:<br>An issue where a non-secure watchdog (``WDT31``) that was still running from before the soft reset that starts a main image or alternative image update reset the device in the middle of the copy.
UROT now feeds the ``WDT31`` during the copy only.

</td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-10"></a>ITE-I-10:<br>An issue where a secure service call that passed `NULL` IO vector arrays with a count of 0 made UROT copy from a null pointer, which the C language leaves undefined.

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-11"></a>ITE-I-11:<br>Fixed `ironside_platform_system_off()` resetting the device about 100 ms after it entered System OFF, before any wake source could wake it.
IronSide TE now turns off the glitch detector before it enters System OFF.

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-12"></a>ITE-I-12:<br>A call with an unknown service handle and no input vectors returns `PSA_ERROR_PROGRAMMER_ERROR`, like every other call with an unknown handle, instead of `PSA_ERROR_INVALID_ARGUMENT`.

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-5"></a>ITE-I-5:<br>An issue where UROT started a stopped ``WDT31`` from the image configuration (``wdtstart``) with RR[0] added to the reload registers that an earlier image enabled.
As a result, an image that feeds RR[0] alone ended in a watchdog reset.
UROT now enables only RR[0].

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-7"></a>ITE-I-7:<br>An issue where the boot report gave the alternative image reason `MAIN_SIGNATURE` when no main image was installed, which reads as a rejected image.
UROT now reports `MAIN_UNAVAILABLE` when the main image header has no image magic number.

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-8"></a>ITE-I-8:<br>An issue where a fault record left by a boot that ended in a pin or CTRL-AP hard reset stayed in place and was reported as the cause of the next fault.
UROT now discards a fault record that the reset reason does not allow it to report.

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-9"></a>ITE-I-9:<br>An issue where a secure service call whose IO vectors structure was not 4-byte aligned faulted the secure side and reset the device.
UROT now rejects an IO vectors structure or IO vector array that is not 4-byte aligned with `PSA_ERROR_PROGRAMMER_ERROR`.

</td><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.0.2 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.1.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-3"></a>ITE-I-3:<br>An issue where the SMP image state response marked every installed image as permanent.
MCUmgr sets that flag only on an image that waits to be installed without a test boot, so the response no longer sets it.

</td><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.2.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
<tr><td rowspan="6">

<a id="ite-i-6"></a>ITE-I-6:<br>An issue where IronSide DFU fed the non-secure watchdog (``WDT31``) through RR[0] only.
As a result, a DFU session that followed an alternative image request ended in a watchdog reset when the application had enabled more reload registers.
IronSide DFU now feeds every enabled reload register.

</td><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54L15</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>nRF54LM20B</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>nRF54LV10A</td><td><a href="#fl1-2026-12-07">2026-12-07</a><br>affects 0.3.0 to 0.4.0</td></tr>
<tr><td>Other SoCs</td><td>N/A</td></tr>
</table>

## Release history

This section lists the component releases of each feature level by release date, with the features and changes of each feature level.
A release date with releases in more than one feature level is listed under each feature level.

### Feature level 1

The first IronSide Integration Kit release that supports feature level 1 is 2026.12.00.

<a id="fl1-features"></a>

#### Features and changes

- `ironside-te-irot`
  - All SoCs
    - [Breaking change] The partition layout check, which refuses an ALTIMAGE size of 0 and halts the boot.
      Make sure that every device is provisioned with an ALTIMAGE partition.
    - The boot entry of the UROT image, which is now its vector table at the fixed offset 0x800 into its slot, whatever the header's `ih_hdr_size`.
      An image whose entry lies outside its signed body is refused; images with a 0x800-byte header still boot.
    - A SecureFault in IROT now halts it with the BOOTFAIL error SECUREFAULT.
      It used to escalate to a HardFault and report HARDFAULT.
  - nRF54LC10A
    - Support for the nRF54LC10A, as a component built for that part ([ITE-F-1](#ite-f-1), [ITE-F-12](#ite-f-12), [ITE-F-13](#ite-f-13)).
- `ironside-te-urot`
  - All SoCs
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
    - The format record of the URoT storage, which nothing replaces: the granary record store is the only file system, and its mount refuses a storage that holds anything else.
      UROT instead requires the completion record that provisioning writes last, and refuses to boot with `UROT_STORAGE_INCOMPLETE` when the storage has none.
      UROT no longer raises `UROT_STORAGE_VERSION` (0x92).
  - nRF54LC10A
    - Support for the nRF54LC10A, as a component built for that part ([ITE-F-1](#ite-f-1), [ITE-F-2](#ite-f-2), [ITE-F-3](#ite-f-3), [ITE-F-4](#ite-f-4), [ITE-F-5](#ite-f-5), [ITE-F-6](#ite-f-6), [ITE-F-7](#ite-f-7), [ITE-F-8](#ite-f-8), [ITE-F-9](#ite-f-9), [ITE-F-10](#ite-f-10), [ITE-F-11](#ite-f-11), [ITE-F-12](#ite-f-12), [ITE-F-13](#ite-f-13), [ITE-F-14](#ite-f-14)).
- `ironside-te-dfu-serial`
  - All SoCs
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
  - nRF54LC10A
    - Support for the nRF54LC10A, as a component built for that part ([ITE-F-3](#ite-f-3)).
- `ironside-te-prov-secure`
  - All SoCs
    - [Breaking change] Provisioning ABI version 10, with the `select-ikg-seed` operation.
      The operation selects the IKG SEED entry the run derives from: Nordic SEED, User SEED, or auto, which selects User SEED when it is locked and Nordic SEED otherwise.
      When the selection in the base configuration is erased, it writes the selection, or with `commit` false keeps it for this run only.
      It checks a selection the base configuration carries.
    - [Breaking change] The `complete-urot-storage` operation of provisioning ABI version 10, which writes the completion record of the URoT storage after the rollback counters, the firmware update KEKs and the application keys.
      Make sure to build the provisioning batches with this release, because UROT refuses to boot on a URoT storage without the completion record.
    - The CRACEN IKG SEED entry that the provisioning image derives from, which is now the one the IKG SEED selection in the base configuration selects.
      The other entry can be in any state.
    - `check-ikg-seed` with `seeding` 0, which now accepts a device with one SEED entry locked, whatever state the other entry is in.
    - `check-ikg-seed` with `seeding` 1 and 2, which now require Nordic SEED locked with User SEED not locked, and User SEED locked with Nordic SEED in any state.
    - [Breaking change] The provisioning ABI in `resources/interface.cddl`, which moved to version 8 and reports every result status as a PSA status code.
      Refer to the "Status codes" section of the production programming guide for details.
    - The `provision-counter` operation for the main image and alternative image roles, which now initializes the UROT storage before it writes the counter.
    - [Breaking change] The `revoke-ikg-seed` operation and `check-ikg-seed` with `seeding` 3, because provisioning no longer revokes an IKG SEED entry.
      Make sure to rebuild every batch that uses them.
    - [Breaking change] The `init-urot-storage` operation, which provisioning ABI version 10 no longer accepts.
      Make sure to build the provisioning batches with this release, because a batch that carries the operation does not decode.
  - nRF54LC10A
    - Support for the nRF54LC10A, as a component built for that part ([ITE-F-15](#ite-f-15), [ITE-F-16](#ite-f-16)).
- `ironside-te-prov-nonsecure`
  - All SoCs
    - [Breaking change] The provisioning ABI in `resources/interface.cddl`, which moved to version 8 and reports every result status as a PSA status code.
      Refer to the "Status codes" section of the production programming guide for details.
  - nRF54LC10A
    - Support for the nRF54LC10A, as a component built for that part ([ITE-F-15](#ite-f-15), [ITE-F-16](#ite-f-16)).

<a id="fl1-fixes"></a>

#### Fixes

- [ITE-I-2](#ite-i-2)
- [ITE-I-3](#ite-i-3)
- [ITE-I-4](#ite-i-4)
- [ITE-I-5](#ite-i-5)
- [ITE-I-6](#ite-i-6)
- [ITE-I-7](#ite-i-7)
- [ITE-I-8](#ite-i-8)
- [ITE-I-9](#ite-i-9)
- [ITE-I-10](#ite-i-10)
- [ITE-I-11](#ite-i-11)
- [ITE-I-12](#ite-i-12)

<a id="fl1-releases"></a>

#### Releases

<table>
<tr><th>Release date</th><th colspan="2">Released</th></tr>
<tr><td rowspan="30"><a id="fl1-2026-12-07"></a>2026-12-07<br>Features: <a href="#fl1-features">Features and changes</a><br>Fixes: <a href="#ite-i-2">ITE-I-2</a>, <a href="#ite-i-3">ITE-I-3</a>, <a href="#ite-i-4">ITE-I-4</a>, <a href="#ite-i-5">ITE-I-5</a>, <a href="#ite-i-6">ITE-I-6</a>, <a href="#ite-i-7">ITE-I-7</a>, <a href="#ite-i-8">ITE-I-8</a>, <a href="#ite-i-9">ITE-I-9</a>, <a href="#ite-i-10">ITE-I-10</a>, <a href="#ite-i-11">ITE-I-11</a>, <a href="#ite-i-12">ITE-I-12</a></td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-irot-nrf54l15-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LC10A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lc10a-fl1.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20a-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20b-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lv10a-fl1.md">0.5.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-urot-nrf54l15-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LC10A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lc10a-fl1.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20a-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20b-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lv10a-fl1.md">0.5.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54l15-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LC10A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lc10a-fl1.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20a-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20b-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lv10a-fl1.md">0.5.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-secure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54l15-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LC10A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lc10a-fl1.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20a-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20b-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lv10a-fl1.md">0.5.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-nonsecure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54l15-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LC10A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lc10a-fl1.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20a-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20b-fl1.md">0.5.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lv10a-fl1.md">0.5.0</a></td></tr>
</table>

### Feature level 0

The first IronSide Integration Kit release that supports feature level 0 is 2026.08.2.

<a id="fl0-features"></a>

#### Features and changes

- `ironside-te-irot`
  - nRF54L15, nRF54LM20A, nRF54LM20B and nRF54LV10A
    - Initial release ([ITE-F-1](#ite-f-1), [ITE-F-12](#ite-f-12)).
    - Moved the DECOMISSIONED field from UICR.IRONSIDE.UROT to UICR.IRONSIDE.IROT.
      This is a backwards incompatible change and a full IronSide TE reinstall is needed.
    - When IROT halts, it publishes a BOOTFAIL word in the CTRL-AP mailbox that names the stage and the halt reason.
      The earlier panic identifiers are replaced and not preserved.
      A CPU fault now halts with its own error code ([ITE-F-12](#ite-f-12)).
    - Built on nRF Connect SDK v3.4.1 (previously v3.4.0), which brings Oberon PSA Crypto 2.1.0.
    - IROT no longer disables the voltage glitch detector, which stays at its hardware reset state (enabled) for the whole boot chain and the application.
      A detector trigger resets the device.
    - IROT no longer opens the CPU debug access port.
      Debug access is configured by UROT, so a debugger cannot attach to a device that halts in IROT.
      Read the halt reason from the CTRL-AP mailbox, and recover the device with CTRL-AP ERASEALL ([ITE-F-13](#ite-f-13)).
    - The UROT image verification, which requires both an ECDSA P-384 and an ML-DSA-65 signature and no longer accepts Ed25519.
    - [Breaking change] The IROT RAM layout, which is not compatible with earlier UROT releases.
  - nRF54L15
    - [Breaking change] The IROT partition, which grew from 16 KB to 19 KB, so this IROT boots only a UROT built for the same layout.
- `ironside-te-urot`
  - nRF54L15, nRF54LM20A, nRF54LM20B and nRF54LV10A
    - Added the version sub-claim (RFC 9783 section 4.4.1, key 4) to every software component in the PSA attestation token, taken from the image slot's own header version and rendered fixed-width as `NNN.NNN.NNN+NNN`, which grows the token from 478/494/510 to 529/545/561 bytes for a 32/48/64-byte challenge ([ITE-F-6](#ite-f-6)).
    - Added support for decommissioning via the ADAC LCS_CHANGE command ([ITE-F-14](#ite-f-14)).
    - Added support for a second CRACEN IKG SEED: Nordic SEED occupies KMU slots 250-252 and User SEED 253-255, User SEED overriding Nordic SEED once it is enrolled, and UROT resolves which entry is active during its boot sequence.
    - Added the Nordic vendor ADAC command `BOOT_REPORT_GET` (`0x8002`).
      It returns the boot report of the last boot that reached its boot decision, in the same layout the boot-report service uses.
      It requires a completed ADAC authentication in the same session and answers `UNAUTHORIZED` otherwise.
      No permission bit is needed ([ITE-F-9](#ite-f-9), [ITE-F-14](#ite-f-14)).
    - The boot report carries the non-secure partition layout IronSide resolved from UICR at boot: the address and size of the App, DFUBANK, APPSTORAGE and DFUIMAGE partitions.
      The report grows from 132 to 164 bytes, both from the boot-report service and from ADAC `BOOT_REPORT_GET` ([ITE-F-9](#ite-f-9)).
    - Added the batched platform register services MEM_READ (handle `0x40000506`) and MEM_WRITE (handle `0x40000507`).
      One call takes up to 16 entries.
      Every entry is checked before anything is written, and a write changes only the bits under the entry's mask.
      A call with more entries or with an unaligned address returns `INVALID_ARGUMENT`, and an address or value bit outside the allow-list returns `NOT_PERMITTED`.
      The allow-list covers `OSCILLATORS.PLL.FREQ`/`CURRENTFREQ` (read only), `XOSC32KI.BYPASS`, `XOSC32KI.INTCAP`, `XOSC32M.CONFIG.INTCAP`, `REGULATORS.VREGMAIN.DCDCEN`, and `PIN_CNF` of every GPIO port, where only the `CTRLSEL` field can be written ([ITE-F-7](#ite-f-7)).
    - The image configuration can enable the `REGULATORS` power-fail comparator, setting its `POF`, `THRESHOLD` and `EVENTDISABLE` fields.
      UROT merges them into the live register early in its boot and preserves every other bit, so the register's internal fields stay out of reach of a configuration.
      Releases ship with the comparator off.
      A threshold above the board's supply asserts `POFWARN` permanently, which blocks writes to non-volatile memory ([ITE-F-4](#ite-f-4)).
    - The non-secure PSA Crypto service now accepts `PSA_ALG_CMAC` (full length only; a truncated CMAC is still refused) and `PSA_ALG_ECB_NO_PADDING` (encrypt and decrypt).
      These are the algorithms the Bluetooth LE host needs ([ITE-F-5](#ite-f-5)).
    - Added the system reset service (handle `0x40000601`).
      It applies the nRF54L errata [63] workaround and then resets the device, and the next boot reports the reset reason as SREQ.
      UROT's own soft resets, including the reset after a fault, take the same path ([ITE-F-7](#ite-f-7)).
    - Secure services can now be called from non-secure handler mode as well as thread mode.
      Previously only thread mode was supported, and a call from an ISR could overflow the secure stack and fault.
      For the duration of each call, the CRACEN interrupt is raised one priority level above the caller, so that crypto calls made from a high-priority ISR can complete ([ITE-F-11](#ite-f-11)).
    - The PSA key slot storage size in the base configuration, which sets how many PSA key slots IronSide TE offers and where non-secure RAM starts.
    - The `ram_ns` field of the boot report, which is the non-secure RAM window in effect.
    - Moved the DECOMISSIONED field from UICR.IRONSIDE.UROT to UICR.IRONSIDE.IROT.
      This is a backwards incompatible change and a full IronSide TE reinstall is needed.
    - UROT now refuses to boot unless the six IKG SEED slots are in one of the three states the specification accepts -- Nordic SEED locked with User SEED revoked, both locked, or Nordic SEED revoked with User SEED locked -- otherwise halting with 0xFA1702xx over the CTRL-AP mailbox, whose detail byte reports (Nordic SEED << 4) | User SEED, so a device provisioned before User SEED existed reads (locked, empty) = 0x10 and must have User SEED settled in a provisioning lifecycle before this UROT is installed on it.
    - The non-secure PSA key policy now withholds both IKG SEED slot spans, where User SEED's slots 253-255 were previously reachable from non-secure code during a provisioning lifecycle.
    - The LFXO load capacitance and bypass setting, the HFXO load capacitance, and the main regulator mode (DC/DC or LDO) are now read from three BOARD words in the image configuration.
      Previously they were fixed at the DK values (LFXO 17 pF, HFXO 15 pF, DC/DC).
      All three words are mandatory: if any is unset, UROT halts with `BOARD_UNSET` and neither the application nor IronSide DFU boots.
      Capacitances are set in whole picofarads.
      When the IronSide Integration Kit signs UROT, it fills any unset BOARD word with the DK value and prints a warning ([ITE-F-4](#ite-f-4)).
    - When UROT halts, it publishes a BOOTFAIL word in the CTRL-AP mailbox that names the stage and the halt reason.
      It replaces the `0xFA17` status word, whose reason and detail values are not preserved ([ITE-F-12](#ite-f-12)).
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
    - The condition that starts the decommission sequence, which is now only the exact value that the ADAC LCS Change command commits.
    - The application and IronSide DFU image verification, which uses ECDSA P-384 over SHA-384 instead of Ed25519.
    - The ADAC authentication, which uses ECDSA P-384 (ADAC cryptosystem `0x0A`) instead of Ed25519 (`0x05`).
    - The attestation signer ID of the application and IronSide DFU components, which is now the SHA-256 of the component's verification key digest.
    - The handling of a service call that does not return, which UROT now leaves in flight instead of resetting the device with a watchdog.
      Every later call is refused with `IRONSIDE_ERROR_CALL_IN_FLIGHT` until a reset.
    - [Breaking change] The UROT RAM layout, which is not compatible with earlier IROT releases.
    - The number of PSA key slots on a device with the default storage size (now 8, down from 12).
      Non-secure RAM still starts at `0x20008000`.
    - [Breaking change] The App and IronSide DFU rollback counters, which are now stored in the UROT storage (instead of being stored in KMU slots).
      Make sure to reprovision a device provisioned by an earlier release, starting from the Empty LCS.
    - The replacement and deletion of UROT storage records, which now overwrite the old record, so `psa_destroy_key()` leaves no ciphertext of the key on the device.
    - Removed CTRLAPSOFT as a DFU-entry reset-reason trigger.
    - Removed the single-range platform read service (handle `0x40000500`) and the GPIO pin CTRLSEL service (handle `0x40000505`).
      They are replaced by MEM_READ and by a masked MEM_WRITE of `PIN_CNF.CTRLSEL`.
    - The UROT BOOTFAIL codes `0x86` (`APP_COUNTER_LOCK`) and `0x87` (`DFU_COUNTER_LOCK`).
  - nRF54LM20A, nRF54LM20B and nRF54LV10A
    - Initial release ([ITE-F-1](#ite-f-1), [ITE-F-2](#ite-f-2), [ITE-F-3](#ite-f-3), [ITE-F-4](#ite-f-4), [ITE-F-5](#ite-f-5), [ITE-F-6](#ite-f-6), [ITE-F-7](#ite-f-7), [ITE-F-8](#ite-f-8), [ITE-F-9](#ite-f-9), [ITE-F-10](#ite-f-10), [ITE-F-12](#ite-f-12), [ITE-F-13](#ite-f-13), [ITE-F-14](#ite-f-14)).
  - nRF54L15
    - Initial release ([ITE-F-1](#ite-f-1), [ITE-F-2](#ite-f-2), [ITE-F-3](#ite-f-3), [ITE-F-4](#ite-f-4), [ITE-F-5](#ite-f-5), [ITE-F-6](#ite-f-6), [ITE-F-7](#ite-f-7), [ITE-F-8](#ite-f-8), [ITE-F-9](#ite-f-9), [ITE-F-12](#ite-f-12), [ITE-F-13](#ite-f-13), [ITE-F-14](#ite-f-14)).
    - [Breaking change] The UROT slot, which now starts at `0x00005000` and is 120 KB, so this UROT boots only behind an IROT built for the same layout.
    - UROT no longer applies the nRF54L15 errata [32] and [40] workarounds.
      IronSide TE applies only the errata the user guide lists (31, 37 and 63), and the application and IronSide DFU are responsible for any other errata.
- `ironside-te-dfu-serial`
  - nRF54L15, nRF54LM20A, nRF54LM20B and nRF54LV10A
    - Initial release ([ITE-F-3](#ite-f-3)).
    - The console boot report lists the address and size of each non-secure partition.
    - Raised the required IronSide TE UROT version to 0.2.0.
      The serial DFU image is otherwise unchanged, but UROT 0.2.0 is a backwards incompatible release needing a full IronSide TE reinstall, so this image is not released for a device running UROT 0.1.0.
    - The DFU image reads the update destinations, and the slot it runs from, from the IronSide boot report at runtime instead of using build-time addresses, so it follows the partition layout provisioned on the device.
      It requires an IronSide that reports the layout; without one it serves no uploads.
    - The IronSide DFU RAM start, which moved up by 42 kB so that IronSide DFU runs under every PSA key slot storage size.
- `ironside-te-prov-secure`
  - nRF54L15, nRF54LM20A, nRF54LM20B and nRF54LV10A
    - Initial release ([ITE-F-15](#ite-f-15), [ITE-F-16](#ite-f-16)).
    - The `check-ikg-seed` operation, which checks the IKG SEED slots without writing them.
      `resources/interface.cddl` describes its parameters and results.
    - The provisioning ABI in `resources/interface.cddl` moved to version 3 and no longer accepts version 2 batches, which must be rebuilt: `enroll-ikg-seed` now takes an entry index (0 for Nordic SEED in KMU slots 250-252, 1 for User SEED in 253-255), and `revoke-ikg-seed` joined the vocabulary to permanently retire an entry that holds no seed, which is how a batch settles on the other one.
    - `export-iak-pubkey` and `import-fw-kek` now derive from whichever CRACEN IKG SEED entry the device has selected instead of always from Nordic SEED, so a batch that enrolls User SEED must do so before either operation runs, which the supplied batch builders guarantee.
    - The provisioning ABI in `resources/interface.cddl` moved to version 4 and no longer accepts a version 3 batch, so every batch encoded against version 3 has to be rebuilt: `import-kmu-key` is now spelled `import-key`, because the operation imports any key the packed `psa_key_attributes_t` describes and was never specific to the KMU.
    - A batch may now carry up to 64 operations instead of 16, which is what makes room for an application's own KMU keys alongside the rollback counters and the OTA KEKs.
      A batch still has to fit the command buffer, which is the smaller cap on the parts that have 8 kB of it.
    - `import-key` now also imports AES-128 and AES-192 keys, ChaCha20 keys (including for ChaCha20-Poly1305), HMAC keys for SHA-256 and SHA-384, secp384r1 keys, and ECC key pairs.
      The provisioning image previously did not include these key types, so an install that provisioned one failed with `PSA_ERROR_NOT_SUPPORTED` partway through.
    - [Breaking change] The provisioning ABI in `resources/interface.cddl`, which moved to version 7 and no longer accepts a version 6 batch.
      Make sure to rebuild every batch encoded against version 6.
    - [Breaking change] The provisioning firmware entry point, vector table, and stack top, which all moved above the largest PSA key slot storage size: the entry point is `0x20012800` (was `0x20008000`), the vector table `0x20013000` (was `0x20008800`), and the stack top moves up by the same 42 kB.
      Make sure that tools that start the provisioning firmware, such as J-Link scripts, use the new addresses.
    - [Breaking change] The `provision-counter` operation for the App and IronSide DFU roles, which writes the counter to the UROT storage.
      Make sure that `init-urot-storage` comes earlier in the batch, or the operation reports `PSA_ERROR_BAD_STATE`.
- `ironside-te-prov-nonsecure`
  - nRF54L15, nRF54LM20A, nRF54LM20B and nRF54LV10A
    - Initial release ([ITE-F-15](#ite-f-15), [ITE-F-16](#ite-f-16)).
    - The provisioning ABI in `resources/interface.cddl` moved to version 3 and no longer accepts a version 2 batch, so every batch encoded against version 2 has to be rebuilt; version 3 carries the two CRACEN IKG SEED entries (`enroll-ikg-seed` now names an entry, and `revoke-ikg-seed` is new), both secure-only operations this non-secure image reports as unsupported.
    - The provisioning ABI in `resources/interface.cddl` moved to version 4 and no longer accepts a version 3 batch, so every batch encoded against version 3 has to be rebuilt: `import-kmu-key` is now spelled `import-key`, because the operation imports any key the packed `psa_key_attributes_t` describes and was never specific to the KMU.
    - A batch may now carry up to 64 operations instead of 16, which is what makes room for an application's own KMU keys alongside the rollback counters and the OTA KEKs.
      A batch still has to fit the command buffer, which is the smaller cap on the parts that have 8 kB of it.
    - [Breaking change] The provisioning ABI in `resources/interface.cddl`, which moved to version 7 and no longer accepts a version 6 batch, and this image reports `UNSUPPORTED` for the new `check-ikg-seed` operation.
      Make sure to rebuild every batch encoded against version 6.
    - [Breaking change] The provisioning firmware entry point, vector table, and stack top, which all moved above the largest PSA key slot storage size: the entry point is `0x20012800` (was `0x20008000`), the vector table `0x20013000` (was `0x20008800`), and the stack top moves up by the same 42 kB.
      Make sure that tools that start the provisioning firmware, such as J-Link scripts, use the new addresses.

<a id="fl0-releases"></a>

#### Releases

<table>
<tr><th>Release date</th><th colspan="2">Released</th></tr>
<tr><td rowspan="25"><a id="fl0-2026-10-22"></a>2026-10-22</td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-irot-nrf54l15-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20a-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20b-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lv10a-fl0.md">0.4.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-urot-nrf54l15-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20a-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20b-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lv10a-fl0.md">0.4.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54l15-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20a-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20b-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lv10a-fl0.md">0.4.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-secure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54l15-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20a-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20b-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lv10a-fl0.md">0.4.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-nonsecure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54l15-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20a-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20b-fl0.md">0.4.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lv10a-fl0.md">0.4.0</a></td></tr>
<tr><td rowspan="25"><a id="fl0-2026-10-05"></a>2026-10-05</td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-irot-nrf54l15-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20a-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20b-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lv10a-fl0.md">0.3.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-urot-nrf54l15-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20a-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20b-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lv10a-fl0.md">0.3.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54l15-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20a-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20b-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lv10a-fl0.md">0.3.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-secure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54l15-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20a-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20b-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lv10a-fl0.md">0.3.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-nonsecure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54l15-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20a-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20b-fl0.md">0.3.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lv10a-fl0.md">0.3.0</a></td></tr>
<tr><td rowspan="25"><a id="fl0-2026-09-11"></a>2026-09-11</td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-irot-nrf54l15-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20a-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20b-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lv10a-fl0.md">0.2.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-urot-nrf54l15-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20a-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20b-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lv10a-fl0.md">0.2.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54l15-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20a-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20b-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lv10a-fl0.md">0.2.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-secure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54l15-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20a-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20b-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lv10a-fl0.md">0.2.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-nonsecure</code></th></tr>
<tr><td>nRF54L15</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54l15-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20a-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20b-fl0.md">0.2.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lv10a-fl0.md">0.2.0</a></td></tr>
<tr><td rowspan="20"><a id="fl0-2026-08-31"></a>2026-08-31</td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20a-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20b-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-irot-nrf54lv10a-fl0.md">0.1.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20a-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20b-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-urot-nrf54lv10a-fl0.md">0.1.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20a-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20b-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lv10a-fl0.md">0.1.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-secure</code></th></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20a-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20b-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lv10a-fl0.md">0.1.0</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-nonsecure</code></th></tr>
<tr><td>nRF54LM20A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20a-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20b-fl0.md">0.1.0</a></td></tr>
<tr><td>nRF54LV10A</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lv10a-fl0.md">0.1.0</a></td></tr>
<tr><td rowspan="2"><a id="fl0-2026-08-26"></a>2026-08-26</td><th colspan="2"><code>ironside-te-dfu-serial</code></th></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-dfu-serial-nrf54lm20b-fl0.md">0.0.2</a></td></tr>
<tr><td rowspan="8"><a id="fl0-2026-08-23"></a>2026-08-23<br>Features: <a href="#fl0-features">Features and changes</a></td><th colspan="2"><code>ironside-te-irot</code></th></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-irot-nrf54lm20b-fl0.md">0.0.2</a></td></tr>
<tr><th colspan="2"><code>ironside-te-urot</code></th></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-urot-nrf54lm20b-fl0.md">0.0.2</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-secure</code></th></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-secure-nrf54lm20b-fl0.md">0.0.2</a></td></tr>
<tr><th colspan="2"><code>ironside-te-prov-nonsecure</code></th></tr>
<tr><td>nRF54LM20B</td><td><a href="component-changelogs/ironside-te-prov-nonsecure-nrf54lm20b-fl0.md">0.0.2</a></td></tr>
</table>
