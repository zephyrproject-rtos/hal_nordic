# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
"""IronSide boot report: the wire layout, its field names and a text rendering.

The layout is the 192-byte little-endian struct ironside_boot_report that the
boot-report service returns and that ADAC BOOT_REPORT_GET returns unwrapped. The
SMP transport carries the same fields as a CBOR map with the keys to_dict()
produces.
"""

import ctypes as c

BOOT_REPORT_KEYS = (
    "update_applied",
    "update_target",
    "update_status",
    "booted_image",
    "alt_reason",
    "lifecycle",
    "irot_version",
    "urot_version",
    "app_version",
    "altimage_version",
    "reset_reason",
)
VERSION_KEYS = ("irot_version", "urot_version", "app_version", "altimage_version")

BOOTED_IMAGE = {
    0: "none",
    1: "mainimage",
    2: "altimage",
}

ALT_REASON = {
    0: "none",  # main image booted
    1: "adac_boot_mode",
    2: "request_service",
    3: "main_signature",  # main image signature/header rejected
    4: "main_rollback",
    5: "main_unavailable",
    6: "trigger_resetreas",
    7: "trigger_gpio",
    8: "trigger_fault",
    9: "trial_failed",
}

# Matches adac.py PSA_LIFECYCLE.
PSA_LIFECYCLE = {
    0x1000: "assembly",
    0x2000: "prot-provisioning",
    0x3000: "secured",
    0x4000: "non-prot-debug",
    0x6000: "decommissioned",
}

UPDATE_APPLIED = {
    0: "no",
    1: "yes",
}

UPDATE_STATUS = {
    0: "none",
    1: "applied",
    2: "rejected_signature",
    3: "rejected_rollback",
    4: "rejected_size",
    5: "rejected_sec_cnt",
    6: "counter_store",
    7: "write_failed",
}

SLOT_REQUEST = {
    0: "none",
    1: "applied",
    2: "refused_image",
    3: "refused_rollback",
    4: "refused_storage",
    5: "reverted",
}

APP_SLOT_NONE = 0xFFFFFFFF
APP_BOOT_KEYS = ("active_slot", "app_on_trial", "slot_request")


class ImageVersion(c.LittleEndianStructure):
    """struct ironside_image_version."""

    _pack_ = 1
    _fields_ = [
        ("major", c.c_uint8),
        ("minor", c.c_uint8),
        ("patch", c.c_uint8),
        ("tweak", c.c_uint8),
    ]


class FaultReport(c.LittleEndianStructure):
    """struct ironside_fault_report."""

    _pack_ = 1
    _fields_ = [
        ("present", c.c_uint32),
        ("source", c.c_uint32),
        ("flags", c.c_uint32),
        ("count", c.c_uint32),
        ("exception", c.c_uint32),
        ("cfsr", c.c_uint32),
        ("bfar", c.c_uint32),
        ("mmfar", c.c_uint32),
        ("sfsr", c.c_uint32),
        ("sfar", c.c_uint32),
        ("cfsr_ns", c.c_uint32),
        ("mmfar_ns", c.c_uint32),
        ("frame", c.c_uint32 * 8),
        ("frame_sp", c.c_uint32),
        ("mpc_address", c.c_uint32),
        ("mpc_access", c.c_uint32),
    ]


class BootRegion(c.LittleEndianStructure):
    """struct ironside_boot_region."""

    _pack_ = 1
    _fields_ = [
        ("addr", c.c_uint32),
        ("size", c.c_uint32),
    ]


LAYOUT_KEYS = ("slot0", "slot1", "appstorage", "altimage", "ram_ns")


class BootReport(c.LittleEndianStructure):
    """struct ironside_boot_report."""

    _pack_ = 1
    _fields_ = [
        ("update_applied", c.c_uint32),
        ("update_target", c.c_uint32),
        ("update_status", c.c_uint32),
        ("booted_image", c.c_uint32),
        ("alt_reason", c.c_uint32),
        ("lifecycle", c.c_uint32),
        ("irot_version", ImageVersion),
        ("urot_version", ImageVersion),
        ("app_version", ImageVersion),
        ("altimage_version", ImageVersion),
        ("fault", FaultReport),
        ("reset_reason", c.c_uint32),
        ("slot0", BootRegion),
        ("slot1", BootRegion),
        ("appstorage", BootRegion),
        ("altimage", BootRegion),
        ("ram_ns", BootRegion),
        ("fault_image", c.c_uint32),
        ("active_slot", c.c_uint32),
        ("app_on_trial", c.c_uint32),
        ("slot_request", c.c_uint32),
    ]


SIZE = c.sizeof(BootReport)


def parse(data: bytes) -> BootReport:
    """Decode a raw boot report.

    Raises ValueError unless data is exactly SIZE bytes. A shorter report comes
    from firmware older than this layout, and a longer one from firmware newer
    than it; neither is a prefix of fields this layout can name.
    """
    if len(data) != SIZE:
        raise ValueError(f"boot report is {len(data)} bytes, expected {SIZE}")
    return BootReport.from_buffer_copy(data)


def to_dict(report: BootReport) -> dict:
    """Return the report with the keys of the SMP map.

    Versions are [major, minor, patch, tweak] lists, as in the SMP map.
    """
    result = {}
    for key in BOOT_REPORT_KEYS:
        value = getattr(report, key)
        if key in VERSION_KEYS:
            value = [value.major, value.minor, value.patch, value.tweak]
        result[key] = value
    fault = {}
    for name, _ in FaultReport._fields_:
        value = getattr(report.fault, name)
        fault[name] = list(value) if name == "frame" else value
    result["fault"] = fault
    result["fault_image"] = report.fault_image
    result["layout"] = {
        key: {"addr": getattr(report, key).addr, "size": getattr(report, key).size}
        for key in LAYOUT_KEYS
    }
    result["app_boot"] = {key: getattr(report, key) for key in APP_BOOT_KEYS}
    return result


def enum_name(table: dict, value: int) -> str:
    """Return an enum name or unknown(N)."""
    return table.get(value, f"unknown({value})")


def fmt_version(parts: list) -> str:
    if not isinstance(parts, list) or len(parts) != 4:
        return str(parts)
    return f"{parts[0]}.{parts[1]}.{parts[2]}+{parts[3]}"


def format_human(rsp: dict) -> str:
    """Render a boot report dict with named enum values."""
    applied = enum_name(UPDATE_APPLIED, rsp["update_applied"])
    target = rsp["update_target"]
    target_s = "0x0" if target == 0 else f"0x{target:x}"

    lines = [
        f"update_applied={applied} update_target={target_s} "
        f"update_status={enum_name(UPDATE_STATUS, rsp['update_status'])}",
        (
            f"booted_image={enum_name(BOOTED_IMAGE, rsp['booted_image'])} "
            f"alt_reason={enum_name(ALT_REASON, rsp['alt_reason'])} "
            f"lifecycle={enum_name(PSA_LIFECYCLE, rsp['lifecycle'])} "
            f"reset_reason=0x{rsp['reset_reason']:08x}"
        ),
    ]
    lines.extend(f"{key}={fmt_version(rsp[key])}" for key in VERSION_KEYS)
    layout = rsp.get("layout")
    if layout is not None:
        lines.extend(
            f"{key}: 0x{layout[key]['addr']:x} size=0x{layout[key]['size']:x}"
            for key in LAYOUT_KEYS
        )
    app_boot = rsp.get("app_boot")
    if app_boot is not None:
        active = app_boot["active_slot"]
        active_s = "none" if active == APP_SLOT_NONE else str(active)
        lines.append(
            f"active_slot={active_s} app_on_trial={app_boot['app_on_trial']} "
            f"slot_request={enum_name(SLOT_REQUEST, app_boot['slot_request'])}"
        )
    fault = rsp.get("fault")
    if fault is not None and fault["present"]:
        image = enum_name(BOOTED_IMAGE, rsp["fault_image"])
        lines.append(
            f"fault: image={image} source={fault['source']} count={fault['count']} "
            "(--json for fields)"
        )
    return "\n".join(lines)
