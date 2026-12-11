#!/usr/bin/env python3
# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
"""Install a signed application on a device running IronSide TE.

The input is produced by sign.py. This command encrypts it with the OTA KEK,
boots IronSide DFU, uploads the artifact, and resets the device. It does not sign
or change the image metadata.

HEX input is converted to the firmware byte stream. Any UICR data is omitted
because UICR is write-once and is provisioned during installation.

Each IronSide DFU build serves one App update method, and the command reads
which one from the device:

* An A/B update runs the image in place from the slot it is written to. The
  next target writes the slot that is not active, and slot0 and slot1 name a
  slot. Give the builds for both slots, and the command uploads the one linked
  for the target slot. After the upload, the command requests the slot
  permanently by default, or on trial with --activate trial.
* An overwrite update takes one build linked for slot 0. The candidate target
  stages it in slot 1, and IronSide DFU copies it into slot 0 once the upload is
  complete, so an interrupted upload leaves the installed application in place.
  A candidate must fit slot 1, and slot 1 must not be the active slot.
* An in-place update takes one build linked for slot 0, and the app target
  writes it directly to slot 0. The released IronSide DFU makes in-place
  updates.

The default target is the first the method takes: next, candidate or app. An A/B
update given one build writes the slot that build is linked for instead, and is
refused when that slot is the active slot, because the upload would overwrite the
running App. Name the slot with --target to overwrite it anyway.

No target checks the image; IronSide TE verifies it on the next boot. The
command checks that the image is linked for the slot it runs from, which sign.py
records in the image header.

A successful upload does not confirm that the new application booted because its
version is not readable from the host.
"""

import argparse
import logging as log
import sys
import tempfile
from pathlib import Path

SCRIPTS = Path(__file__).resolve().parent
sys.path.insert(0, str(SCRIPTS))
from lib import app_slots  # noqa: E402
from lib import mcuboot_encrypt  # noqa: E402
from lib import mcuboot_image as mci  # noqa: E402
from lib import serial_port, update_flow  # noqa: E402
from lib.smp_serial import SmpError, SmpSerial  # noqa: E402
from lib.update_flow import fail  # noqa: E402

# The input must already be signed for the application role.
ROLE = "app"

AB_TARGETS = ("next", "slot0", "slot1")
OVERWRITE_TARGETS = ("candidate",)
IN_PLACE_TARGETS = ("app",)

# The upload targets of each App update method; the first is the default.
METHOD_TARGETS = {
    app_slots.MODE_AB: AB_TARGETS,
    app_slots.MODE_OVERWRITE: OVERWRITE_TARGETS,
    app_slots.MODE_IN_PLACE: IN_PLACE_TARGETS,
}

ACTIVATE_MODES = ("permanent", "trial", "none")
ACTIVATE_DEFAULT = "permanent"

# At most one build per App slot.
MAX_IMAGES = 2


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(
        description="Install a signed App through IronSide DFU. Pass a signed "
        "HEX or binary image to encrypt and upload it. Use --ota-image to upload "
        "an existing update artifact. IronSide DFU names its App update method. "
        "For an A/B update, give the builds for slot 0 and slot 1: the command "
        "uploads the one linked for the target slot and requests that slot. For an "
        "overwrite or in-place update, give one build linked for slot 0."
    )
    ap.add_argument(
        "image",
        type=Path,
        nargs="+",
        help="signed App as HEX or binary, or an encrypted "
        f"{mcuboot_encrypt.OTA_ARTIFACT_SUFFIX} file with --ota-image. For an A/B "
        "update, one build per slot.",
    )
    update = ap.add_argument_group("App update")
    update.add_argument(
        "--target",
        choices=AB_TARGETS + OVERWRITE_TARGETS + IN_PLACE_TARGETS,
        help="upload destination (default: next, candidate or app, by the update "
        "method of IronSide DFU; for an A/B update of one build, the slot it is linked "
        "for). For an A/B update, next writes the slot that is not "
        "active, and slot0 and slot1 write that slot. For an overwrite update, "
        "candidate stages the update in slot 1 first. For an in-place update, app "
        "writes slot 0.",
    )
    update.add_argument(
        "--activate",
        choices=ACTIVATE_MODES,
        help="with --target next, slot0 or slot1, how to request the target slot after "
        f"the upload (default: {ACTIVATE_DEFAULT}). permanent makes it the active slot at "
        "the next boot. trial boots it once, and the App keeps it only if it confirms the "
        "trial. none requests nothing.",
    )
    update_flow.add_arguments(
        ap,
        out_dir_help="OTA output path or directory (default: temporary directory)",
        dry_run_help="print commands without encrypting or accessing the device",
        ota_dir=False,
        signing=False,
    )
    args = ap.parse_args(argv)

    update_flow.validate_args(args, ap)
    if len(args.image) > MAX_IMAGES:
        ap.error(f"give at most {MAX_IMAGES} images, one per App slot")
    if len(args.image) > 1 and args.out_dir and mcuboot_encrypt.is_ota_artifact(args.out_dir):
        ap.error("with more than one image, -o/--out-dir must be a directory")

    # Keep the update transcript free of log metadata.
    log.basicConfig(format="%(message)s", level=log.DEBUG if args.verbose else log.INFO)

    builds = []
    for image in args.image:
        if not args.ota_image:
            if not image.is_file():
                return fail(f"Image not found: {image}")
            why = wrong_role(image)
            if why:
                return fail(why)
        what = describe(image)
        log.info("App: %s%s", image, f" ({what})" if what else "")
        builds.append(prepare(image, args))

    why = update_flow.not_installed(args)
    if why:
        return fail(why)

    port = update_flow.enter_agent(args)
    if args.dry_run or args.plan_only:
        return preview(builds, port, args)

    try:
        with SmpSerial.open(port, update_flow.SMP_BAUD) as smp:
            slots = app_slots.read_app_slots(smp)
    except SmpError as exc:
        return fail(f"cannot read the App slots from IronSide DFU: {exc}")

    plan = select_upload(slots, builds, args)
    if isinstance(plan, str):
        return fail(plan)
    ota, target, activate = plan

    update_flow.upload(ROLE, ota, port, args, target, activate=activate)
    update_flow.wait_for_apply(ROLE, args, target)

    requested = {"permanent": ", requested permanently", "trial": ", requested on trial"}
    log.info("uploaded App to %s%s", target, requested.get(activate or "", ""))
    log.debug("the running version is not host-readable; nothing was verified")
    return 0


class Build:
    """One input image: its OTA artifact, and where it is linked to run."""

    def __init__(self, image: Path, ota: Path, load_addr: int | None):
        self.image = image
        self.ota = ota
        # None when the header records no slot, or in a dry run.
        self.load_addr = load_addr


def wrong_role(image: Path) -> str:
    """Return why image cannot be installed as an application, or an empty string."""
    try:
        tlv = mci.find_protected_tlv(image, mci.TLV_IROT_IMAGE_ID)
    except (mci.SignError, OSError) as exc:
        log.debug("could not read the image id from %s: %s", image, exc)
        return ""
    if tlv is None or not tlv:
        return ""
    was = next((r for r, v in mci.IMAGE_ID.items() if v == tlv[0]), None)
    if was == ROLE:
        return ""
    named = f"the {was.upper()} role" if was else f"image id {tlv[0]}"
    return (
        f"{image} is signed as {named}, not as an App. Use sign.py "
        "--role app or install the component with ironside_update.py."
    )


def describe(image: Path) -> str:
    """Return the signed image version and security counter when readable."""
    bits = []
    try:
        data, _ = mci.read_image(image)
        bits.append("v" + mci.version_display(mci.parse_version_header(data)))
    except Exception as exc:
        log.debug("could not read the version from %s: %s", image, exc)
    try:
        # security_counter_of() only accepts images that have not been signed.
        tlv = mci.find_protected_tlv(image, mci.TLV_SEC_CNT)
        if tlv is not None and len(tlv) == 4:
            bits.append(f"counter 0x{int.from_bytes(tlv, 'little'):08x}")
    except Exception as exc:
        log.debug("could not read the security counter from %s: %s", image, exc)
    return ", ".join(bits)


def prepare(image: Path, args) -> Build:
    """Encrypt @image unless it is an OTA artifact, and read its slot address."""
    load_addr = None if args.dry_run else app_slots.load_address(image)
    if args.ota_image:
        return Build(image, image, load_addr)
    out_dir, ota = resolve_output_paths(args.out_dir, image)
    ota = update_flow.encrypt_image(
        ROLE,
        to_binary(image, out_dir, dry_run=args.dry_run),
        ota,
        keyset=args.keyset,
        kek_gen=args.kek_gen,
        verbose=args.verbose,
        dry_run=args.dry_run,
    )
    log.debug("artifacts: %s", out_dir)
    return Build(image, ota, load_addr)


def resolve_output_paths(out: Path | None, image: Path) -> tuple[Path, Path]:
    """Return the work directory and encrypted artifact path."""
    if out is None:
        work_dir = Path(tempfile.mkdtemp(prefix="app-update-"))
        return work_dir, work_dir / f"{image.stem}{mcuboot_encrypt.OTA_ARTIFACT_SUFFIX}"
    if mcuboot_encrypt.is_ota_artifact(out):
        out.parent.mkdir(parents=True, exist_ok=True)
        return out.parent, out
    out.mkdir(parents=True, exist_ok=True)
    return out, out / f"{image.stem}{mcuboot_encrypt.OTA_ARTIFACT_SUFFIX}"


def to_binary(image: Path, out_dir: Path, *, dry_run: bool = False) -> Path:
    """Return the upload byte stream, converting HEX input and omitting UICR."""
    if image.suffix.lower() != ".hex":
        return image
    out = out_dir / f"{image.stem}.signed.bin"
    if dry_run:
        return out
    data, base = mci.read_image(image)
    mci.write_image(out, data, base)
    log.info("converted %s to a %d-byte binary image", image.name, len(data))
    return out


def preview(builds: list, port: str, args) -> int:
    """Print the upload of a run that does not read the device."""
    target = args.target or "the default target"
    log.info("  read the App slots from IronSide DFU on %s", port)
    names = ", ".join(build.ota.name for build in builds)
    log.info("  upload the build of %s linked for %s, then reset", names, target)
    log.info("%s", "dry run complete" if args.dry_run else "plan complete, no device changes")
    return 0


def select_upload(slots: app_slots.AppSlots, builds: list, args):
    """Return (OTA artifact, upload target, activate mode or None) for @slots, or a
    string saying why no build can be uploaded."""
    targets = METHOD_TARGETS[slots.mode]
    target = args.target or default_target(slots, builds, targets)
    if target not in targets:
        return (
            f"IronSide DFU makes {app_slots.UPDATE_METHODS[slots.mode]} App updates, "
            f"which take --target {', '.join(targets)}, not {target}."
        )
    if target in AB_TARGETS:
        return select_ab_upload(slots, builds, args, target)
    return select_slot0_upload(slots, builds, args, target)


def default_target(slots: app_slots.AppSlots, builds: list, targets: tuple) -> str:
    """The method's first target, except that an A/B update of one build goes to the
    slot that build is linked for. select_ab_upload() refuses that slot when it is
    the active slot."""
    if slots.mode == app_slots.MODE_AB and len(builds) == 1:
        for slot in slots.slots:
            if builds[0].load_addr == slot.base:
                return f"slot{slot.index}"
    return targets[0]


def select_slot0_upload(slots: app_slots.AppSlots, builds: list, args, target: str):
    if args.activate is not None:
        return f"--activate applies to --target {', '.join(AB_TARGETS)}, not to {target}."
    if len(builds) != 1:
        return f"--target {target} writes slot 0's App: give one image, linked for slot 0."
    if target == "candidate" and slots.slots[1].is_active:
        return (
            "slot 1 is the active slot, so it holds the running App and cannot stage a "
            "candidate. Use --target next, slot0 or slot1."
        )
    if target == "app" and slots.slots[0].upload_image is None:
        return "IronSide DFU runs from slot 0 and cannot write it."
    build = builds[0]
    why = misplaced(build, slots.slots[0])
    return why or (build.ota, target, None)


def select_ab_upload(slots: app_slots.AppSlots, builds: list, args, target: str):
    slot = slots.non_active() if target == "next" else slots.slots[int(target[-1])]
    if slot.upload_image is None:
        return f"IronSide DFU runs from slot {slot.index} and cannot write it."

    build = pick_build(builds, slot)
    if isinstance(build, str):
        return build
    if slot.is_active:
        other = 1 - slot.index
        if args.target is None:
            return (
                f"{build.image.name} is linked for slot {slot.index}, the active slot, which "
                f"holds the running App and the fallback of an update. Build the App for "
                f"slot {other} and upload it with --target next, or give --target "
                f"slot{slot.index} to overwrite the running App."
            )
        log.warning(
            "slot %d is the active slot: the upload overwrites the running App, "
            "and the device has no other App to fall back to", slot.index
        )
    activate = args.activate or ACTIVATE_DEFAULT
    log.info("target: slot %d, %s", slot.index, build.image.name)
    return build.ota, f"slot{slot.index}", None if activate == "none" else activate


def pick_build(builds: list, slot: app_slots.AppSlot):
    """The build linked for @slot, or a string saying why there is none."""
    linked = [build for build in builds if build.load_addr == slot.base]
    if linked:
        return linked[0]
    unplaced = [build for build in builds if build.load_addr is None]
    if unplaced:
        return no_slot_recorded(unplaced[0])
    return (
        f"no image is linked for slot {slot.index} (0x{slot.base:08X}). "
        f"Build the App for it with build.py --app-slot slot{slot.index}."
    )


def misplaced(build: Build, slot: app_slots.AppSlot) -> str:
    """Why @build would not run from @slot, or an empty string."""
    if build.load_addr == slot.base:
        return ""
    if build.load_addr is None:
        return no_slot_recorded(build)
    return (
        f"{build.image.name} is linked for the slot at 0x{build.load_addr:08X}, not slot "
        f"{slot.index} at 0x{slot.base:08X}, which the App runs from."
    )


def no_slot_recorded(build: Build) -> str:
    return (
        f"{build.image.name} records no App slot in its header, so IronSide TE does not "
        "boot it. Sign it again with sign.py --role app."
    )


if __name__ == "__main__":
    try:
        sys.exit(main())
    except serial_port.SerialPortError as exc:
        sys.exit(fail(str(exc)))
