# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
"""The space a device has for the application keys a bundle provisions.

The URoT storage runs on the RRAM record store. The rollback counters, the
completion record and the App boot state have a store of their own at the
start of the partition, and keys go to a second store in the rest. A record
fits whenever enough 64-byte granules are free, so a key fits exactly when the
key store's free granules cover it and a reserve of one revocation tombstone.
The constants are the device's own space accounting, which IronSide pins at
build time.
"""

from __future__ import annotations

from .python_version import require_python

require_python()

import dataclasses  # noqa: E402

from . import app_key_caps as caps  # noqa: E402
from . import app_keys as ak  # noqa: E402

# The store uses the partition in granules; a record copy is a header, a list
# of its other granules, the data and a CRC, in whole granules.
GRANULE_SIZE = 64
COPY_OVERHEAD = 26

# The granules at the start of the partition that the boot store takes.
BOOT_STORE_GRANULES = 14

# The largest partition the device mounts by default; it refuses a larger one.
MAX_PARTITION_SIZE = 32 * 1024

# A stored key is this header and its key material.
KEY_HEADER_SIZE = 36

# The AEAD transform stores a record's create flags, nonce and tag beside it.
AEAD_OVERHEAD = 1 + 12 + 16

# A key creation leaves room for a revocation tombstone, a 4-byte record as the
# AEAD transform stores it, in one copy.
TOMBSTONE_STORED_SIZE = 4 + AEAD_OVERHEAD
KEY_RESERVE_GRANULES = 1

KEK_COUNT = 3


@dataclasses.dataclass(frozen=True)
class Usage:
    """The space application keys have, in bytes.

    @application_keys maps the key ID of each application key to the space it
    takes, and @capacity is the space all application keys share.
    """

    application_keys: dict
    capacity: int

    @property
    def used(self) -> int:
        return sum(self.application_keys.values())

    @property
    def free(self) -> int:
        return max(self.capacity - self.used, 0)

    @property
    def is_exceeded(self) -> bool:
        return self.used > self.capacity


def record_cost(stored_length: int) -> int:
    """The space a one-copy record of @stored_length stored bytes takes."""
    return -(-(stored_length + COPY_OVERHEAD) // GRANULE_SIZE) * GRANULE_SIZE


def key_record_cost(key_material_length: int) -> int:
    """The space a key with @key_material_length bytes of material takes."""
    return record_cost(KEY_HEADER_SIZE + key_material_length + AEAD_OVERHEAD)


def application_key_space(partition_size: int, app_keys, *, ota_kek: bool) -> Usage:
    """The space the application keys take of a @partition_size-byte partition.

    @app_keys is the inventory a bundle records, one {"id", "type", "bits"}
    entry per key. Raises ValueError for a partition the device does not mount.
    """
    if partition_size > MAX_PARTITION_SIZE:
        raise ValueError(
            f"UROTSTORAGE of {partition_size // 1024} KB is larger than the "
            f"{MAX_PARTITION_SIZE // 1024} KB the RRAM record store mounts"
        )
    data_granules = partition_size // GRANULE_SIZE - BOOT_STORE_GRANULES
    keks = KEK_COUNT * key_record_cost(32) if ota_kek else 0
    capacity = data_granules * GRANULE_SIZE - KEY_RESERVE_GRANULES * GRANULE_SIZE - keks
    return Usage(
        application_keys={
            key["id"]: key_record_cost(key_material_length(key["type"], key["bits"]))
            for key in app_keys
        },
        capacity=max(capacity, 0),
    )


def key_material_length(key_type: int, key_bits: int) -> int:
    """Bytes of key material the device stores for a key of this shape.

    A key type that no SoC provisions is counted at the largest material a
    key can have.
    """
    for name, known in caps.KEY_TYPES.items():
        if known.value == key_type:
            return caps.material_lengths(name, key_bits)[0]
    return ak.MATERIAL_MAX


def _self_check() -> int:
    failures = 0

    def check(name, got, want) -> None:
        nonlocal failures
        if got != want:
            print(f"FAIL {name}: got {got!r}, want {want!r}")
            failures += 1

    check("tombstone", record_cost(TOMBSTONE_STORED_SIZE), GRANULE_SIZE)
    check("AES-256 key", key_record_cost(32), 2 * GRANULE_SIZE)
    check("largest key", key_record_cost(ak.MATERIAL_MAX), 4 * GRANULE_SIZE)

    use = application_key_space(4096, (), ota_kek=True)
    check("4 KB capacity", use.capacity, (64 - 14 - 1 - 6) * GRANULE_SIZE)
    keys = [{"id": i, "type": 0x2400, "bits": 256} for i in range(1, 23)]
    use = application_key_space(4096, keys[:21], ota_kek=True)
    check("4 KB holds 21 AES-256 keys", use.is_exceeded, False)
    use = application_key_space(4096, keys, ota_kek=True)
    check("4 KB refuses a 22nd", use.is_exceeded, True)

    check("P-256 public key", key_material_length(ak.ECC_PUBLIC_KEY_SECP_R1, 256), 65)
    check("unknown key type", key_material_length(0x7001, 2048), ak.MATERIAL_MAX)

    print("ok" if not failures else f"{failures} failure(s)")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(_self_check())
