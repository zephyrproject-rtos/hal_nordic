/*
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef IRONSIDE_CLIENT_SERVICES_BOOT_REPORT_H
#define IRONSIDE_CLIENT_SERVICES_BOOT_REPORT_H

#include <stddef.h>
#include <stdint.h>

/**
 * @defgroup ironside_client_boot_report Boot report
 *
 * ironside_boot_report_get() reads the IronSide TE boot report. The boot report gives the
 * non-secure image that IronSide TE booted and why, the lifecycle state of the device, and the
 * outcome of the update check of this boot. It also gives the version of each image in the boot
 * chain (IROT, UROT, the main image and the alternative image), the fault record of the fault that caused the previous reset,
 * the reset reason, and the non-secure partition layout.
 *
 * The fault record is the only way for a non-secure image to learn why it restarted after a fault.
 * BusFault, HardFault and SecureFault are always taken to the secure side. MemManage and
 * UsageFault reach a non-secure handler if the non-secure image enables it. Otherwise they escalate
 * to HardFault.
 * @{
 */

/** Version of an image, one byte per field, as the release packages spell a version. A field too
 *  large for its byte is clamped to 255, not truncated. An all-zero version means none was
 *  reported.
 */
struct ironside_image_version {
	/** Major version. */
	uint8_t major;
	/** Minor version. */
	uint8_t minor;
	/** Patch version. */
	uint8_t patch;
	/** Tweak version. */
	uint8_t tweak;
};

/* Values of @ref ironside_boot_report::booted_image, the non-secure image that IronSide TE
 * booted.
 */
/** Nothing was bootable. A reader never sees the value. */
#define IRONSIDE_BOOTED_NONE      0U
/** The App booted. */
#define IRONSIDE_BOOTED_MAINIMAGE 1U
/** The alternative image booted. */
#define IRONSIDE_BOOTED_ALTIMAGE  2U

/* Values of @ref ironside_boot_report::alt_reason, why the alternative image booted. The field holds one
 * of the values, never a mask. The boot decision stops at the first condition that selects the
 * alternative image, so the value is the condition that decided the boot and not a list of every
 * condition that was true. Do not test it with &.
 */
/** The App booted. */
#define IRONSIDE_ALT_REASON_NONE              0U
/** A debugger requested it with ADAC BOOTMODE_SET. */
#define IRONSIDE_ALT_REASON_ADAC_BOOT_MODE    1U
/** A non-secure image requested it with ironside_alt_request_set(). */
#define IRONSIDE_ALT_REASON_REQUEST_SERVICE   2U
/** IronSide TE rejected the signature or the header of the App. */
#define IRONSIDE_ALT_REASON_MAIN_SIGNATURE    3U
/** The App is below its rollback counter. */
#define IRONSIDE_ALT_REASON_MAIN_ROLLBACK     4U
/** No App image is present, or its counter is unusable. */
#define IRONSIDE_ALT_REASON_MAIN_UNAVAILABLE  5U
/** The configured reset reason trigger fired. */
#define IRONSIDE_ALT_REASON_TRIGGER_RESETREAS 6U
/** The configured GPIO was sampled active. */
#define IRONSIDE_ALT_REASON_TRIGGER_GPIO      7U
/** The fault trigger fired, and a fault record is latched. */
#define IRONSIDE_ALT_REASON_TRIGGER_FAULT     8U
/** A trial of the App ended without a confirmation. */
#define IRONSIDE_ALT_REASON_TRIAL_FAILED      9U

/* Values of @ref ironside_boot_report::update_status, the outcome of the update check of this
 * boot. At most one secure image finds a candidate that it owns in a boot, so the value is the
 * result of that check. @ref ironside_boot_report::update_applied is 1 exactly when the value is
 * IRONSIDE_UPDATE_STATUS_APPLIED.
 */
/** No update candidate. */
#define IRONSIDE_UPDATE_STATUS_NONE               0U
/** The candidate was copied into its slot. */
#define IRONSIDE_UPDATE_STATUS_APPLIED            1U
/** The signature was rejected. The candidate is kept. */
#define IRONSIDE_UPDATE_STATUS_REJECTED_SIGNATURE 2U
/** The counter is too low. The candidate is discarded. */
#define IRONSIDE_UPDATE_STATUS_REJECTED_ROLLBACK  3U
/** The candidate is larger than a slot. It is discarded. */
#define IRONSIDE_UPDATE_STATUS_REJECTED_SIZE      4U
/** The candidate has no valid counter. It is discarded. */
#define IRONSIDE_UPDATE_STATUS_REJECTED_SEC_CNT   5U
/** The counter store is unreadable. The candidate is kept. */
#define IRONSIDE_UPDATE_STATUS_COUNTER_STORE      6U
/** The copy failed. The candidate is kept. */
#define IRONSIDE_UPDATE_STATUS_WRITE_FAILED       7U

/* Values of @ref ironside_boot_report::slot_request, what the boot did with the stored App slot
 * request. The App boot service makes the request.
 */
/** No request is stored. */
#define IRONSIDE_SLOT_REQUEST_NONE             0U
/** The boot switched the slot, or started the trial. */
#define IRONSIDE_SLOT_REQUEST_APPLIED          1U
/** IronSide TE rejected the header or the signature of the image. */
#define IRONSIDE_SLOT_REQUEST_REFUSED_IMAGE    2U
/** The counter of the image is below the stored one. */
#define IRONSIDE_SLOT_REQUEST_REFUSED_ROLLBACK 3U
/** The boot state or the counter store failed. */
#define IRONSIDE_SLOT_REQUEST_REFUSED_STORAGE  4U
/** A trial ended without a confirmation. */
#define IRONSIDE_SLOT_REQUEST_REVERTED         5U

/** Value of @ref ironside_boot_report::active_slot when the device holds no valid boot state. */
#define IRONSIDE_APP_SLOT_NONE 0xFFFFFFFFU

/** Stacking failed, so `frame` and `frame_sp` were never captured. */
#define IRONSIDE_FAULT_FLAG_FRAME_UNAVAILABLE (1UL << 0)
/** Exception-return unstacking failed, so any frame is not the expected one. */
#define IRONSIDE_FAULT_FLAG_UNSTACK_ERROR     (1UL << 1)
/**
 * @brief Flag of a fault that escalated to HardFault.
 *
 * The underlying fault was disabled or blocked by priority. It is one event, not two. The
 * original cause is still in `cfsr` (or `sfsr`), and `exception` reads HardFault.
 */
#define IRONSIDE_FAULT_FLAG_ESCALATED         (1UL << 2)

/* Values of @ref ironside_fault_report::exception, the architectural exception number of the
 * vector that fired. Only these five values and IRONSIDE_FAULT_EXC_NONE can appear. Neither an NMI
 * nor a spurious system exception is a fault that the non-secure image caused, so either one resets
 * the device without a fault record.
 */
/** No vector fired. The fault record came from the Memory Privilege Controller (MPC). */
#define IRONSIDE_FAULT_EXC_NONE         0U
/** HardFault. */
#define IRONSIDE_FAULT_EXC_HARD_FAULT   3U
/** MemManage. */
#define IRONSIDE_FAULT_EXC_MEM_MANAGE   4U
/** BusFault. */
#define IRONSIDE_FAULT_EXC_BUS_FAULT    5U
/** UsageFault. */
#define IRONSIDE_FAULT_EXC_USAGE_FAULT  6U
/** SecureFault. */
#define IRONSIDE_FAULT_EXC_SECURE_FAULT 7U

/* Bits of @ref ironside_fault_report::sfsr that can appear. The other bits describe a failure of
 * the secure stack or of a secure branch, which is a bug in IronSide TE. A fault that carries one
 * of them is not reported. @ref ironside_fault_report::cfsr follows the CFSR layout of the
 * architecture. Use the CMSIS SCB_CFSR_* names for it.
 */
/** A call to a secure address that does not hold an SG instruction. */
#define IRONSIDE_FAULT_SFSR_INVEP     (1UL << 0)
/** An access to a secure address. */
#define IRONSIDE_FAULT_SFSR_AUVIOL    (1UL << 3)
/** `sfar` holds the faulting address. */
#define IRONSIDE_FAULT_SFSR_SFARVALID (1UL << 6)

/* Values of @ref ironside_fault_report::source, the source that produced the fault record. Every
 * field of an absent fault record is 0, so its `source` reads as
 * IRONSIDE_FAULT_SOURCE_CPU_EXCEPTION.
 */
/** A CPU exception. */
#define IRONSIDE_FAULT_SOURCE_CPU_EXCEPTION 0U
/** An MPC memory access error. */
#define IRONSIDE_FAULT_SOURCE_MPC_MEMACCERR 1U

/* Bits of @ref ironside_fault_report::mpc_access, the kind of access that the refused bus
 * transaction attempted. At least one bit is set in an MPC fault record. The values are those of
 * IronSide TE, not the hardware status word, which also carries fields that are not published.
 */
/** Read access. */
#define IRONSIDE_FAULT_MPC_ACCESS_READ    (1UL << 0)
/** Write access. */
#define IRONSIDE_FAULT_MPC_ACCESS_WRITE   (1UL << 1)
/** Instruction fetch. */
#define IRONSIDE_FAULT_MPC_ACCESS_EXECUTE (1UL << 2)

/**
 * @brief Fault record of the fault that caused the previous reset.
 *
 * IronSide TE fills the fault record when there was a fault that it describes.
 *
 * The fault record has two sources, and `source` says which. A CPU exception (BusFault,
 * MemManage, UsageFault, SecureFault or HardFault) carries the architectural fault status and the
 * non-secure exception frame. An MPC memory access error carries the address that a bus master
 * was refused and the kind of access it attempted. It is an interrupt and not an exception, so
 * `exception` reads NONE and every CPU exception field reads 0. The MPC source is the only way
 * that a refused DMA transfer is visible at all. The bus error of a DMA engine goes back to the
 * engine and not to the processor, and several engines of the chip have no error reporting of
 * their own.
 *
 * When `present` is 0, the fault record deliberately does not say why. This boot may not follow a
 * fault, or the fault may have been inside IronSide TE, which reports nothing about itself. The
 * reset that ended the faulting boot can also be one that does not retain RAM, such as a pin reset,
 * a watchdog reset or a power cycle. The fault can also be one that IronSide TE cannot attribute
 * honestly. Every field is then 0.
 *
 * The fault record never holds the program counter, the link register, the stack pointer or the
 * registers of IronSide TE, anything about its memory map, security attribution or MPU
 * configuration, the floating-point registers, or the bus master port or owner ID of a refused
 * transaction.
 *
 * The accuracy is best-effort by design. Producing the fault record cannot compromise IronSide TE.
 *
 * @note Read `flags` before `frame`. IRONSIDE_FAULT_FLAG_FRAME_UNAVAILABLE means that `frame` and
 *       `frame_sp` were never captured, so a reader that ignores it reads zeros as a program
 *       counter.
 */
struct ironside_fault_report {
	/** 1 when the fault record describes a fault, 0 for no fault that IronSide TE describes. */
	uint32_t present;
	/** IRONSIDE_FAULT_SOURCE_*. Read this field first. */
	uint32_t source;
	/** IRONSIDE_FAULT_FLAG_* bits. */
	uint32_t flags;
	/** Faults recorded since the last power cycle, saturating. */
	uint32_t count;

	/*
	 * The fields from `exception` to `frame_sp` describe an
	 * IRONSIDE_FAULT_SOURCE_CPU_EXCEPTION fault and are all 0 otherwise. They hold the
	 * architectural fault status, captured before anything decoded it.
	 *
	 * `cfsr`, `bfar`, `mmfar`, `sfsr` and `sfar` are the secure copies. They are publishable
	 * because the fault came from non-secure state. IronSide TE clears them at boot, and
	 * every fault resets the device. Every bit in them was therefore set by an access or an
	 * instruction that the non-secure image executed. The secure MPU is not consulted for a
	 * non-secure access, so no secure configuration can appear in them. The addresses are
	 * ones that the instruction of the non-secure image formed.
	 *
	 * An address register reads 0 unless its own valid bit was set, so there is no stale
	 * value to mistake for a live one.
	 */
	/** IRONSIDE_FAULT_EXC_*. */
	uint32_t exception;
	/** Secure CFSR. */
	uint32_t cfsr;
	/** Secure BFAR, 0 unless CFSR.BFARVALID is set. */
	uint32_t bfar;
	/** Secure MMFAR, 0 unless CFSR.MMARVALID is set. */
	uint32_t mmfar;
	/** SecureFault status. Only IRONSIDE_FAULT_SFSR_* bits can appear. */
	uint32_t sfsr;
	/** SecureFault address, 0 unless SFSR.SFARVALID is set. */
	uint32_t sfar;
	/** Non-secure banked CFSR, verbatim. An escalated MemManage or UsageFault stays
	 *  diagnosable through it. The fault is banked, so without a handler of the non-secure
	 *  image it escalates to the secure side and its cause is recorded here and not in `cfsr`.
	 */
	uint32_t cfsr_ns;
	/** Non-secure banked MMFAR, verbatim, 0 unless CFSR_NS.MMARVALID is set. */
	uint32_t mmfar_ns;

	/** Non-secure exception frame that the hardware pushed: R0 to R3, R12, LR, PC and xPSR.
	 *  It is copied at fault time, so it is the frame of the faulting instruction. It is 0,
	 *  and not to be read, if IRONSIDE_FAULT_FLAG_FRAME_UNAVAILABLE is set. The low bits of
	 *  the stacked xPSR in `frame[7]` hold the exception number of the interrupted context,
	 *  so they tell whether the fault came from thread mode or handler mode.
	 */
	uint32_t frame[8];
	/** Stack pointer that `frame` was read from. */
	uint32_t frame_sp;

	/*
	 * The fields from `mpc_address` on describe an IRONSIDE_FAULT_SOURCE_MPC_MEMACCERR fault
	 * and are all 0 otherwise. Gate on `source`, not on these being non-zero. A refused
	 * transaction to address 0 is an ordinary way for an unarmed DMA pointer to fail.
	 */
	/** Address that the refused transaction named. It is the DMA pointer of the non-secure
	 *  image, so it discloses nothing that the non-secure image did not choose, as for `sfar`
	 *  and `bfar`.
	 */
	uint32_t mpc_address;
	/** IRONSIDE_FAULT_MPC_ACCESS_* bits. */
	uint32_t mpc_access;
};

/** One non-secure memory region as IronSide TE placed it at boot. */
struct ironside_boot_region {
	/** Base address. */
	uint32_t addr;
	/** Size in bytes, 0 when the region is absent. */
	uint32_t size;
};

/**
 * @brief IronSide TE boot report.
 *
 * The boot report carries no layout version and needs none. IronSide TE promises that it only
 * grows, by appending. A field never moves, never changes meaning and is never removed, and the
 * boot report is never served shorter than a build served it before. IronSide TE also clamps its
 * write to the buffer that it is given, and does not reject a buffer too small for the boot
 * report.
 *
 * That leaves a caller one compatibility check, the reported length against the capacity it
 * offered:
 *
 * - `report_length == report_size` means that every field of this struct is from IronSide TE.
 * - `report_length < report_size` means that this header is newer than the IronSide TE on the
 *   device. Nothing past `report_length` was written. Treat it as an error, not as a partial boot
 *   report to read fields out of.
 *
 * The write is clamped, so a longer length cannot happen.
 */
struct ironside_boot_report {
	/** 1 when an update candidate was applied this boot. A slot request is not a candidate and
	 *  leaves the field 0. See `slot_request`.
	 */
	uint32_t update_applied;
	/** Partition base address of the applied update, or 0 when `update_applied` is 0. */
	uint32_t update_target;
	/** IRONSIDE_UPDATE_STATUS_*. */
	uint32_t update_status;
	/** IRONSIDE_BOOTED_*. */
	uint32_t booted_image;
	/** IRONSIDE_ALT_REASON_*, IRONSIDE_ALT_REASON_NONE when the App booted. */
	uint32_t alt_reason;
	/** PSA lifecycle value, zero-extended: 0x1000 Assembly and Test, 0x2000 PSA RoT
	 *  Provisioning, 0x3000 Secured, 0x4000 Non-PSA RoT Debug.
	 */
	uint32_t lifecycle;
	/** Version of IROT. */
	struct ironside_image_version irot_version;
	/** Version of UROT. */
	struct ironside_image_version urot_version;
	/** Version of the App. */
	struct ironside_image_version app_version;
	/** Version of the alternative image. */
	struct ironside_image_version altimage_version;
	/** Fault record of the fault that caused the previous reset, if there was one that
	 *  IronSide TE describes. It is all 0 on an ordinary boot.
	 */
	struct ironside_fault_report fault;
	/** Copy of RESET.RESETREAS taken at the start of this boot. The bits follow the product
	 *  specification of the SoC (MDK RESET_RESETREAS_*_Msk). IronSide TE clears the register on
	 *  every boot, so read the reset reason here, not from the register.
	 */
	uint32_t reset_reason;
	/** SLOT0 in effect this boot, as provisioned. Use the partitions of the boot report, not
	 *  build-time addresses, when writing to a partition.
	 */
	struct ironside_boot_region slot0;
	/** SLOT1 in effect this boot, as provisioned. */
	struct ironside_boot_region slot1;
	/** APPSTORAGE in effect this boot, as provisioned. */
	struct ironside_boot_region appstorage;
	/** ALTIMAGE in effect this boot, as provisioned. */
	struct ironside_boot_region altimage;
	/** Non-secure RAM in effect this boot, APP-RAM and APP-XRAM together. Its base follows the
	 *  PSA key slot reservation in the IronSide TE base configuration, which the App must be
	 *  linked for. IRONSIDE_PSA_KEY_SLOTS gives the slot count that the reservation holds.
	 */
	struct ironside_boot_region ram_ns;
	/** IRONSIDE_BOOTED_* of the boot that left `fault`, IRONSIDE_BOOTED_NONE when
	 *  `fault` is absent. On the boot after a fault it can differ from `booted_image`.
	 */
	uint32_t fault_image;
	/** The active App slot after the decision of this boot, 0 or 1, or IRONSIDE_APP_SLOT_NONE
	 *  when the device holds no valid boot state.
	 */
	uint32_t active_slot;
	/** 1 when the App booted on trial. IronSide TE does not boot it again unless it confirms
	 *  first. The value describes the boot and stays 1 after the App confirms.
	 */
	uint32_t app_on_trial;
	/** IRONSIDE_SLOT_REQUEST_*, what this boot did with the stored slot request. A slot switch
	 *  that the boot applies is reported here only, not in `update_applied`.
	 */
	uint32_t slot_request;
};

/**
 * @brief Read the IronSide TE boot report.
 *
 * The caller states the capacity, and IronSide TE reports the number of bytes that it wrote. The
 * struct carries no version, so that length is the only compatibility check of the boot report.
 *
 * @param report        Receives the boot report. IronSide TE writes exactly the
 *                      @p report_length bytes that it reports and touches nothing else in the
 *                      buffer. The buffer is unchanged on failure.
 * @param report_size   Capacity of @p report in bytes, normally sizeof(*report). A smaller
 *                      capacity is legal, and IronSide TE then writes that many leading bytes.
 * @param report_length Receives the number of bytes that IronSide TE wrote, never more than
 *                      @p report_size, and 0 on failure. Required. A length less than
 *                      @p report_size means an IronSide TE older than this header.
 *
 * @retval 0                             on success. The leading @p report_length bytes of
 *                                       @p report are the boot report.
 * @retval PSA_ERROR_INVALID_ARGUMENT    if @p report or @p report_length is NULL, or
 *                                       @p report_size is 0.
 * @retval PSA_ERROR_BAD_STATE           if IronSide TE has no valid boot report for this boot.
 * @retval IRONSIDE_ERROR_CALL_IN_FLIGHT if another call is in flight. See
 *                                       @ref ironside_client_calling_contract.
 */
int32_t ironside_boot_report_get(struct ironside_boot_report *report, size_t report_size,
				 size_t *report_length);

/** @} */

#endif /* IRONSIDE_CLIENT_SERVICES_BOOT_REPORT_H */
