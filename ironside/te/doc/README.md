---
doc_type: user-guide
diataxis: explanation
audience: user-facing
personas: [product-developer]
status: stable
scope: >-
  The overview of IronSide TE, how it boots, its key concepts, the list of user guide pages, and
  answers to common questions. It leaves out the procedures and the reference details, which are
  on the topic pages.
---

# IronSide Trusted Execution User Guide

This guide describes the following topics:

* The IronSide Trusted Execution (IronSide TE) firmware and IronSide Integration Kit
* How to install IronSide TE
* How to integrate IronSide TE and IronSide Integration Kit into the firmware and build system of a project
* How to configure IronSide TE behavior through the base and image configurations
* How to interact with IronSide TE through the tools that IronSide Integration Kit provides
* How to prepare device firmware update (DFU) artifacts that are compatible with IronSide TE

To bring up a new device and run a first application on it, start with the [IronSide Integration Kit quick start](quick-start.md).
For how to program and provision devices on a production line, see the [IronSide TE production programming guide](SPEC-production-programming.md).

This page gives an overview of IronSide TE, describes how it boots, and explains the key concepts of the boot flow.
For the pages that make up the rest of the guide, see [Guide contents](#guide-contents).

## Overview

**IronSide TE** is a set of prebuilt firmware images that provides a secure-by-default security solution for applications.

IronSide TE includes an immutable root of trust (IROT) and an updatable root of trust (UROT):

* IROT serves as a first-stage bootloader.
* UROT serves as a second-stage bootloader and provides secure services.

IronSide TE boots one of two non-secure images, the *main image* or the *alternative image*.
The main image is the application.
UROT boots the alternative image instead of the main image when the main image is not valid, on an explicit request, or on a trigger.
IronSide TE also includes IronSide DFU, the recommended alternative image.
You can replace it with a custom alternative image, but this guide assumes that you use IronSide DFU unless stated otherwise.

The following figure shows how these images are placed in the non-volatile memory.

![Non-volatile memory from low to high address: IROT and UROT, marked Secure, then SLOT0, which holds the main image, and SLOT1, marked Non-Secure, the UROT storage, marked Secure, and the alternative image (IronSide DFU), marked Non-Secure.](images/nvm-overview.svg)

Together, these images provide the following features:

* Trusted execution environment isolation with secure services
* A hardware-accelerated Platform Security Architecture (PSA) Crypto interface
* In-place and A/B firmware updates
* Lifecycle state management
* Authenticated debug
* Authenticated erase operations

You develop for IronSide TE using **IronSide Integration Kit**, which contains host-side tools, OS-agnostic C libraries, application firmware samples, and build system code.

## How IronSide TE boots

The system consists of the following images:

* IROT: The immutable root of trust.
  It is protected by hardware configuration, and it verifies, updates, and boots the UROT image.
  It runs in secure mode.
* UROT: The updatable root of trust.
  It verifies and boots the non-secure image, installs alternative image updates, and makes the secure transition into the booted image.
  It also provides secure services to the main image and the alternative image.
  It runs in secure mode.
* Alternative image: Typically the firmware updater image, which provides the transport for downloading firmware update candidates and installs main image updates.
  Its boot conditions are configurable, which makes it suitable for recovery operations.
  It runs in non-secure mode.
  IronSide DFU is the alternative image that IronSide TE provides.
* Main image: The user image, which contains the application logic.
  This is the image that boots, except in fault or update situations.
  It runs in non-secure mode.
* SLOT1: Not strictly an image, but a shared partition that the non-secure image writes update candidate images to.
  SLOT1 is also the second main image slot, and update candidates are written to the update slot, the main image slot that is not active.

After a reset, the system boots in the following sequence:

1. The system boots into IROT.
2. IROT checks whether SLOT1 or SLOT0 contains a valid update candidate for UROT.
   If it does, IROT verifies and installs the candidate.
3. IROT verifies and boots UROT.
4. UROT checks the same slot for an alternative image candidate, and verifies and installs it.
5. UROT updates the stored rollback counters of newly installed main and alternative images.
6. UROT decides whether to boot the alternative image or the main image.
   The decision depends on the configured alternative image boot conditions, the active main image slot, and the validity of both images.
7. UROT configures the secure and non-secure permissions.
8. UROT boots the non-secure image by making a transition to non-secure mode at the start vector of that image.

From then on, the running non-secure image transitions back into UROT through secure service calls.

The following figure shows the secure boot flow.

![Secure boot flowchart: IROT installs a valid UROT update candidate and boots UROT if UROT is valid, and otherwise reports an IROT error to the mailbox. UROT installs valid update candidates, enters ADAC mode when requested, and boots the main image or the alternative image depending on image validity and alternative image triggers. When no image is valid, UROT reports an error to the mailbox.](images/secure_boot.svg)

## Key concepts

The boot flow relies on the following concepts besides the images listed above:

**Keyset**: The collection of keys that IronSide TE uses: the signing keys of the three updatable images, the authenticated operation (AUTHOP) key for the debug port, and the firmware encryption key encryption key (KEK), each in three generations.
For details, see [IronSide TE keyset](architecture.md#ironside-te-keyset).

**Update candidate**: A signed image that the running non-secure image writes to the update slot, the main image slot that is not active.
IROT verifies and installs a UROT candidate, and UROT verifies and installs an alternative image candidate.
With A/B updates, a main image runs from the slot that it is written to, and no copy is needed.
For details, see [Firmware updates](architecture.md#firmware-updates).

**Alternative image boot conditions**: The conditions under which UROT boots the alternative image instead of the main image, for example an invalid main image signature or a configured GPIO trigger.
For details, see [Alternative image boot conditions](architecture.md#alternative-image-boot-conditions).

For the other terms used in this guide, see the [Glossary](architecture.md#glossary).

## Guide contents

The following pages describe the tasks in the order you perform them:

* [Installing and updating firmware](installing-and-updating-firmware.md): Create a keyset, install IronSide TE on a development device, build application firmware for its bundle and install it, update or reinstall them, and update devices in the field.
* [IronSide Integration Kit samples](../samples/README.md): Build and run the application firmware samples.
  To build them from source, first set up the [sample build prerequisites](../samples/PREREQUISITES.md).
* [Limiting debugger access](debugger-access.md): Move a device to a lifecycle state that restricts the debugger, and use authenticated debug on it.

The following page explains the concepts behind IronSide TE:

* [IronSide TE architecture](architecture.md): The keyset, isolation, the applied system configuration, firmware updates and the alternative image, lifecycle states, authenticated debug, fault handling, and the glossary.

The following pages are reference material:

* [Configuring IronSide TE](configuring-ironside-te.md): The base, image, and provisioning configuration, including the partition layout.
* [Secure services and boot failure codes](secure-services.md): The PSA Crypto, PSA Attestation, platform, and boot-control services, how they affect interrupts, concurrency, and latency, and the BOOTFAIL codes that IronSide TE reports when it halts during boot.
* [IronSide Integration Kit versioning](integration-kit.md): The IronSide Integration Kit version and the IronSide TE feature level that it supports.
* [IronSide TE artifacts](artifacts-and-bundles.md): The IronSide TE firmware version and feature level, component archives and their manifest, and IronSide bundles.
* [IronSide TE releases](ironside-te-releases.md): The IronSide TE features, the fixed issues, and the component releases, by feature level and release date.

For how to prepare an IronSide bundle and its production programming artifacts, see the [IronSide TE production programming guide](SPEC-production-programming.md).

## FAQ

### Development keys

*"Is it possible to use one set of keys for development and one for production?"* <!-- rumdl-disable-line MD036 -->

Yes.
Distribute the first generation of all keys in the keyset, and use the second generation for production firmware.
All keys used by IronSide TE have multiple generations, and because the vendor owns all the keys, the vendor fully controls this process.
