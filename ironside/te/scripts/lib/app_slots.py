# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
"""Read the App slots of a device running IronSide DFU, and place App images in them.

IronSide DFU reports each App slot's size and upload image in its answer to the
slot info command, and the STATE read lists the App image in each slot and marks
the active slot confirmed. Slot 0 starts at the same address on every
part, and slot 1 follows it. The bootloader info mode query names the App update
method the IronSide DFU build serves.
"""

from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path

from lib import mcuboot_image as mci
from lib import uicr
from lib.smp_serial import (
    GROUP_IMAGE,
    GROUP_OS,
    IMG_ID_SLOT_INFO,
    IMG_ID_STATE,
    OS_ID_BOOTLOADER_INFO,
    SmpError,
    SmpSerial,
)

# The image number of the App in the slot info and STATE answers.
APP_IMAGE = 0

# The MCUboot modes IronSide DFU answers the bootloader info mode query with, one
# per App update method.
MODE_OVERWRITE = 2
MODE_AB = 5
MODE_IN_PLACE = 7
UPDATE_METHODS = {MODE_OVERWRITE: "overwrite", MODE_AB: "A/B", MODE_IN_PLACE: "in-place"}


@dataclass(frozen=True)
class AppSlot:
    """One App slot. @upload_image is None for a slot IronSide DFU does not write."""

    index: int
    base: int
    size: int
    upload_image: int | None
    image_hash: bytes | None
    is_active: bool

    def holds(self, addr: int) -> bool:
        return self.base <= addr < self.base + self.size


@dataclass(frozen=True)
class AppSlots:
    """The App slots of a device, and the App update method of its IronSide DFU."""

    slots: tuple[AppSlot, ...]
    mode: int

    def active(self) -> AppSlot | None:
        """The active slot, or None when no slot is reported active."""
        return next((slot for slot in self.slots if slot.is_active), None)

    def non_active(self) -> AppSlot | None:
        """The slot that is not active, which IronSide DFU writes for upload image
        0: slot 1 when slot 0 is active or no slot is reported active."""
        active = self.active()
        if active is None:
            return self.slots[1]
        return next(slot for slot in self.slots if slot is not active)

    def slot_of(self, addr: int) -> AppSlot | None:
        """The slot that holds @addr, or None."""
        return next((slot for slot in self.slots if slot.holds(addr)), None)


def read_app_slots(smp: SmpSerial) -> AppSlots:
    """Read the App slots from IronSide DFU.

    Raises SmpError when the device does not report them or an update method.
    """
    info = smp.read_map(GROUP_IMAGE, IMG_ID_SLOT_INFO)
    app = next((i for i in info.get("images", []) if i.get("image") == APP_IMAGE), None)
    if app is None or len(app.get("slots", [])) != 2:
        raise SmpError(f"IronSide DFU reports no App slots: {info}")
    listed = {
        entry["slot"]: entry
        for entry in smp.read_map(GROUP_IMAGE, IMG_ID_STATE).get("images", [])
        if entry.get("image") == APP_IMAGE
    }
    slots = []
    base = uicr.SLOT0_BASE
    for reported in sorted(app["slots"], key=lambda s: s["slot"]):
        index = reported["slot"]
        state = listed.get(index, {})
        slots.append(
            AppSlot(
                index=index,
                base=base,
                size=reported["size"],
                upload_image=reported.get("upload_image_id"),
                image_hash=state.get("hash"),
                is_active=bool(state.get("confirmed")),
            )
        )
        base += reported["size"]
    mode = smp.read_map(GROUP_OS, OS_ID_BOOTLOADER_INFO, {"query": "mode"}).get("mode")
    if mode not in UPDATE_METHODS:
        raise SmpError(f"IronSide DFU reports no App update method: mode {mode!r}")
    return AppSlots(slots=tuple(slots), mode=mode)


def load_address(image: Path) -> int | None:
    """The base of the slot signed image @image is linked for, which its header
    records, or None when the header records none.

    IronSide TE boots an App only from the slot at that address. The header is not
    encrypted, so an OTA artifact records it too.
    """
    data, _ = mci.read_image(image)
    return mci.load_addr_of(data)


def image_hash(image: Path) -> bytes:
    """The SHA256 TLV of signed or encrypted image @image, which IronSide DFU
    identifies a slot's image by."""
    data, _ = mci.read_image(image)
    return mci.split_unprotected_tlvs(data)[1][mci.TLV_SHA256]
