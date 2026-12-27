# iPhone Air (iPhone18,4 / D23AP) offset reference

This document describes the exact-build profiles added for the iPhone Air in
this repository. The machine-readable source of truth is
[`offsets/iphone18,4-offsets.json`](../offsets/iphone18,4-offsets.json); the
corresponding C initializers are the four
`offsets/iphone18,4-*.offsets.h` files.

> **Validation status (2026-12-27):**
> - **iOS 27.0.1 / 24A446 — validated on an iPhone Air.** The arm64e Demo IPA
>   ran successfully end-to-end on hardware (KASLR resolution, KRW
>   initialization, H18 RemoteCall table selection and SpringBoard overlay).
> - **iOS 27.0 / 24A437, 27.2 / 24B119, 27.2.1 / 24B156 — static-derived only.**
>   They have not been tested on an iPhone Air.
>
> All offsets are exact-build values. Do not transfer them between builds or
> devices.

## Device identity

| Property | Value |
| --- | --- |
| marketing name | iPhone Air |
| `hw.machine` | `iPhone18,4` |
| board | `D23AP` |
| SoC | Apple A19 Pro |
| ANE interface | `com.apple.driver.AppleH16ANEInterface` |
| HWX CPU subtype | `10` |
| kernelcache entry | `kernelcache.release.d23` |

The exploit supports iOS 27.0–27.2.1 only. The vulnerability is fixed in iOS
27.3 beta 1 (24C5037i); iOS 26.x is not affected.

## Target profile constants

All addresses are unslid kernel virtual addresses. The KASLR slide is resolved
at runtime and added to the statically derived addresses.

### Core layout

| Field | 24A437 (27.0) | 24A446 (27.0.1) | 24B119 (27.2) | 24B156 (27.2.1) |
| --- | --- | --- | --- | --- |
| identifier | `iphone18,4-24A437` | `iphone18,4-24A446` | `iphone18,4-24B119` | `iphone18,4-24B156` |
| `staticKernelBase` | `0xfffffe000700c000` | `0xfffffe000700c000` | `0xfffffe000700c000` | `0xfffffe000700c000` |
| `imageSize` | `0x4a18000` | `0x4a18000` | `0x4a74000` | `0x4a74000` |
| `textExecBase` | `0xfffffe000aba4000` | `0xfffffe000aba4000` | `0xfffffe000abf8000` | `0xfffffe000abf8000` |
| `textExecProbeSize` | `0x100000` | `0x100000` | `0x100000` | `0x100000` |
| `traceRingBase` | `0xfffffe000b9dd6f0` | `0xfffffe000b9dd6f0` | `0xfffffe000ba3a300` | `0xfffffe000ba3a300` |
| `traceRingCounter` | `0xfffffe000b9f56f0` | `0xfffffe000b9f56f0` | `0xfffffe000ba52300` | `0xfffffe000ba52300` |
| `scratchBase` | `0xfffffe000ba21000` | `0xfffffe000ba21000` | `0xfffffe000ba7d000` | `0xfffffe000ba7d000` |
| `scratchSize` | `0x3000` | `0x3000` | `0x3000` | `0x3000` |
| `hostVMInfo64ControlBase` | `0xfffffe000b770128` | `0xfffffe000b770128` | `0xfffffe000b7cc128` | `0xfffffe000b7cc128` |
| `hostVMInfo64DataBase` | `0xfffffe000b871030` | `0xfffffe000b871030` | `0xfffffe000b8cd030` | `0xfffffe000b8cd030` |
| `hostVMInfo64Size` | `0x1a0` | `0x1a0` | `0x1a0` | `0x1a0` |
| `bulkReadControlBase` | `0xfffffe000b770218` | `0xfffffe000b770218` | `0xfffffe000b7cc218` | `0xfffffe000b7cc218` |
| `bulkReadDataBase` | `0xfffffe000b8712cc` | `0xfffffe000b8712cc` | `0xfffffe000b8cd2cc` | `0xfffffe000b8cd2cc` |
| `bulkReadFlavor` / `bulkReadCount` | `3` / `4` | `3` / `4` | `3` / `4` | `3` / `4` |
| `bulkReadAckControlBase` | `0xfffffe000b770150` | `0xfffffe000b770150` | `0xfffffe000b7cc150` | `0xfffffe000b7cc150` |
| `bulkReadAckDataBase` | `0xfffffe000b8711d0` | `0xfffffe000b8711d0` | `0xfffffe000b8cd1d0` | `0xfffffe000b8cd1d0` |
| `bulkReadAckFlavor` / `bulkReadAckCount` | `5` / `12` | `5` / `12` | `5` / `12` | `5` / `12` |
| `readPostObjectLinkOffset` | `0x2710` | `0x2710` | `0` | `0` |
| `readSinkLowPlane` / `readSinkHighPlane` | `237` / `238` | `237` / `238` | `235` / `236` | `235` / `236` |
| `writeLowPlane` / `writeHighPlane` | `93` / `94` | `93` / `94` | `91` / `92` | `91` / `92` |
| `exactBindVectorOffset` | `0x160` | `0x160` | `0x160` | `0x160` |
| `graphicsDataBase` | `0xfffffe000b9d8cc8` | `0xfffffe000b9d8cc8` | `0xfffffe000ba358d8` | `0xfffffe000ba358d8` |
| `graphicsDataSize` | `117320` | `117320` | `117320` | `117320` |
| `hostStatsSignature` | `0xfffffe000ac21ef4` | `0xfffffe000ac21ef4` | `0xfffffe000ac77308` | `0xfffffe000ac77308` |
| `hostStatsVariant` | `umull` | `umull` | `umull` | `umull` |
| `aneInterface` | `com.apple.driver.AppleH16ANEInterface` | same | same | same |

### HWX templates and capabilities

| Field | 24A437 (27.0) | 24A446 (27.0.1) | 24B119 (27.2) | 24B156 (27.2.1) |
| --- | --- | --- | --- | --- |
| `hwxCPUSubtype` | `10` | `10` | `10` | `10` |
| `readTemplate` | `read_template` | `read_template` | `read_template` | `read_template` |
| `writeTemplate` | `write_max_template` | `write_max_template` | `write_max_template` | `write_max_template` |
| `exactWriteTemplate` | `write_exact6_template` | `write_exact6_template` | `write_exact6_template` | `write_exact6_template` |
| `zeroTemplate` | `zero_h18_template` | `zero_h18_template` | `zero_template` | `zero_template` |
| `zeroMapCount` | `2` | `2` | `1` | `1` |
| `readTemplateSize` | `65536` | `65536` | `65536` | `65536` |
| `writeTemplateSize` | `81920` | `81920` | `81920` | `81920` |
| `exactWriteTemplateSize` | `81920` | `81920` | `81920` | `81920` |
| `zeroTemplateSize` | `81920` | `81920` | `65536` | `65536` |
| `capabilities` | `0xbff` | `0xbff` | `0xfef` | `0xfef` |

Capability names:

- `0xbff` (24A437 / 24A446): `BootKCRead`, `BootKCWrite`, `UnalignedBufferIO`,
  `ExactRelayRestore`, `TransientZeroWrite`, `ArbitraryMappedRead`,
  `ArbitraryMappedWrite`, `CrossQwordIO`, `CrossPageIO`, `NeighborPreserving`,
  `PersistentLifecycle`.
- `0xfef` (24B119 / 24B156): `BootKCRead`, `BootKCWrite`, `UnalignedBufferIO`,
  `ExactRelayRestore`, `ArbitraryMappedRead`, `ArbitraryMappedWrite`,
  `CrossQwordIO`, `CrossPageIO`, `NeighborPreserving`, `NoTargetZero`,
  `PersistentLifecycle`.

Template SHA-256 values (largest supported template per kind):

| Template | Size | SHA-256 |
| --- | ---: | --- |
| `read_template` | 65536 | `40105d616b233d7cc629b5ab58f213d419ae00c2840d3d5771ce337b08cb1e24` |
| `write_max_template` | 81920 | `e42142a4703dc6f575eda8ce3b3044a77a4b35b51b22a731455c3585d188e280` |
| `write_exact6_template` | 81920 | `8c176a4379c7c7ad30558ba5452c3f1f573f7b3bb430ddff48ae14a08cc8b636` |
| `zero_h18_template` | 81920 | `c12e9328a4a7a0c16a402ad9a9706ba77c3a480853ebaab8f4db116c8747b83d` |
| `zero_template` | 65536 | `2b75edc7f48c90260ede274c2934d835d4e3f9b918fd11e82a9aca9c5af44d63` |

### Firmware, kernelcache and IPSW hashes

| Field | 24A437 (27.0) | 24A446 (27.0.1) | 24B119 (27.2) | 24B156 (27.2.1) |
| --- | --- | --- | --- | --- |
| `kernelcacheResource` | `kernelcache.iphone18,4-24A437` | `kernelcache.iphone18,4-24A446` | `kernelcache.iphone18,4-24B119` | `kernelcache.iphone18,4-24B156` |
| `kernelcacheRawSHA256` | `55e83b2d63dacd10536c62f5d45e9c53489eaf003b7f6df7477b2eb3e9a62037` | `45a04444d76557d9c6ec7beb862d16d3cc72b98ddf48f856d58eaca05715232f` | `39d98a73c7de3559ca74a824624848f7408beffaccab12662b661dd890468250` | `d284712467acb0d3f1b1235121078fc523eddda8db8a508d6622f1a93c359270` |
| `kernelcacheIM4PSHA256` | `d774fbdb7ab7822f6e36297d0058e0051e6061538d7577f2fc6267c782932cd9` | `f5a29260089fe8aea697cdbc6ad58d82a10a22552d7100f18d3aef81b8093240` | `db4a10c256a3290d542920cbbb936cc1d896ee2681a958ebe547e94da9d16a75` | `8bb3939152b4a758e02d1f4d8c7f2b3988897a8d95a25b4bfc3bb36ab549f71c` |
| `ipswSHA256` | `c68d66dc9fafef659c6954e260fa61a46f4b77d0f86f46e6c5bd00d0fbe2ce41` | `31bb0febff538c8f5c7695216bc2e4f3f55c66c489b8835d035428000fe55693` | `f555b60e67bcf216c8b05ae366a6fc3d34a1024860257ffa93dde9226e83100f` | `2b7a00c95d50b33ed096e7b53d8044be7c77470cef2601f27b834689963e8e53` |

IPSW download URLs:

- 27.0 (24A437): `https://updates.cdn-apple.com/2026FallFCS/fdb27442-4a14-48d1-bf30-574a47241a3f/iPhone18,4_27.0_24A437_Restore.ipsw`
- 27.0.1 (24A446): `https://updates.cdn-apple.com/2026FallFCS/91255a6b-fab1-4e33-a38a-6de41a2bb61c/iPhone18,4_27.0.1_24A446_Restore.ipsw`
- 27.2 (24B119): `https://updates.cdn-apple.com/2026FallFCS/9d7e9bfa-4de2-4654-8f87-c63c26c7cf03/iPhone18,4_27.2_24B119_Restore.ipsw`
- 27.2.1 (24B156): `https://updates.cdn-apple.com/2026FallFCS/63c5826a-4cda-45d6-8e80-cd6035a3d6d2/iPhone18,4_27.2.1_24B156_Restore.ipsw`

### Layout families and carrier plans

- **24A437 and 24A446** have identical kernel address layouts (checked field by
  field; raw kernelcache byte content differs by about 0.011%). Both use
  `read_template` + `zero_h18_template` and capability mask `0xbff`.
- **24B119 and 24B156** have identical kernel address layouts (raw content
  differs by about 0.0025%). Both use `read_template` + `zero_template` and
  capability mask `0xfef`.
- The ANE carrier plans and capability masks were inherited from the
  hardware-validated **iPhone18,2** profile for the corresponding build (or the
  address-identical sibling):
  - 24A446 → iPhone18,2 / 24A446 (A19 Pro, HWX subtype 10);
  - 24A437 → same plan as 24A446 (identical address layout);
  - 24B156 → iPhone18,2 / 24B156 (A19 Pro, HWX subtype 10);
  - 24B119 → same plan as 24B156 (identical address layout).
- The 24A446 plan is now hardware-validated on iPhone Air via the successful
  Demo run. The other three are static-only.

## RemoteCall offsets

The Demo app uses the H18 RemoteCall path. These values are compiled into the
iPhone Air branches of `KRWDuoRemoteCallOffsetsForCurrentTarget()` in
`demo/app/remotecall/offsets_24a94425.h` by `patches/Demo-iphone18,4.patch`.

### Build-dependent globals

| Field | 24A437 / 24A446 (27.0 / 27.0.1) | 24B119 / 24B156 (27.2 / 27.2.1) |
| --- | ---: | ---: |
| `allproc` | `0xfffffe000b7f8840` | `0xfffffe000b854940` |
| `pid_hash_descriptor` | `0xfffffe000b8af618` | `0xfffffe000b90b7f8` |
| `platform_task_policy` | `0xfffffe0007ea5600` | `0xfffffe0007eb9600` |
| `task_shared_region_slide` | `0x644` | `0x640` |

### H18 thread layout (identical for all four builds)

| Field | Offset |
| --- | ---: |
| `thread_control_port` | `0x458` |
| `thread_t_tro` | `0x420` |
| `thread_task_threads` | `0x410` |
| `thread_mutex_lck_mtx_data` | `0x448` |
| `thread_ctid` | `0x4f8` |
| `thread_ipc_active` | `0x43b` |
| `thread_ast` | `0x43c` |
| `thread_size` | `0x5e0` |
| `thread_zone_element_size` | `0x7e0` |
| `thread_mach_exc_os_reason` | `0x3c0` |
| `thread_mach_exc_type` | `0x3c4` |
| `thread_mach_exc_code` | `0x3c8` |
| `thread_mach_exc_subcode` | `0x3d0` |

Every other field (`proc_*`, `task_*`, `pmap_*`, `ipc_*`, `thread_ro_*`,
`vm_map_pmap`, etc.) is inherited unchanged from the validated
`kKRWDuoRemoteCallOffsets24A94425` table in upstream Terminus. The complete
effective table is recorded under `profiles.*.remote_call` in
[`offsets/iphone18,4-offsets.json`](../offsets/iphone18,4-offsets.json).

### Code-site evidence

The equivalent iPhone18,2 RemoteCall functions from upstream PRs
[#8](https://github.com/Revealer-team/Terminus/pull/8),
[#19](https://github.com/Revealer-team/Terminus/pull/19) and
[#3](https://github.com/Revealer-team/Terminus/pull/3) were located in the
iPhone Air kernelcaches; the ADRP/LDR/STR operands at the matching sites gave
the globals above.

| Field | 24A437 / 24A446 code site | 24B119 / 24B156 code site |
| --- | ---: | ---: |
| `proc_iterate` (loads `allproc`) | `0xfffffe000b159554` | `0xfffffe000b1b3838` |
| `proc_find` (loads PID descriptor) | `0xfffffe000b151bf8` | `0xfffffe000b1ac248` |
| `convert_port_to_task` (loads policy) | `0xfffffe000ac29328` | `0xfffffe000ac7e6e0` |
| `shared_region_update_task` (stores slide) | `0xfffffe000ad53948` | `0xfffffe000ada96a0` |

- The four globals were read at the same code addresses in both builds of each
  family (24A437 matches 24A446; 24B119 matches 24B156).
- The H18 thread layout was checked in the iPhone Air 24B156 kernelcache at
  `get_thread_ro`, the create-port path, exception-guard delivery,
  `machine_switch_context` and shared-region code. The create-port and
  guard-delivery instruction sequences in the iPhone Air 24A446 kernelcache are
  identical.
- All RemoteCall values were static-derived before hardware testing. The
  successful 24A446 Demo run on iPhone Air validates that target on hardware.

## Applying the profiles

1. Apply [`patches/Terminus-iphone18,4.patch`](../patches/Terminus-iphone18,4.patch)
   to the [upstream Terminus source](https://github.com/Revealer-team/Terminus).
   This adds four `iphone18,4-*` rows to `sources/krw/target_profile.m` and
   permits the already-present `zero_h18_template` subtype-11 → subtype-10
   retarget for the iPhone Air builds in `sources/krw/krw.m`.
2. Apply [`patches/Demo-iphone18,4.patch`](../patches/Demo-iphone18,4.patch) on
   top for the Demo app. It adds:
   - the H18 RemoteCall overrides above and target detection for `iPhone18,4`;
   - `RCDemoTargetX1PhoneAir` and the `demo_run.m` x1 RemoteCall routing;
   - an Objective-C/UIKit replacement for the upstream SwiftUI wrapper
     (`demo/app/demo_ui.m`). The RemoteCall engine is unchanged.
3. Rebuild. Upstream recommends `ARCHS=arm64e` on macOS + Xcode 27. The
   published Demo IPA is arm64e. The published Terminus IPA is arm64 due to the
   Windows linking setup; see [README.md](../README.md#build-notes).

The `.offsets.h` files are the exact `kProfiles[]` initializer rows and can be
pasted directly into `sources/krw/target_profile.m` if applying the full patch
is not convenient.

## Methodology and caveats

- Kernelcaches were extracted from Apple's exact-build IPSW files and verified
  by raw SHA-256. OffsetFinder2 and upstream `tools/target_profile.py` were
  cross-checked and matched.
- H18 RemoteCall globals and thread layout were obtained by matching verified
  code signatures from the sibling iPhone18,2 H18 builds. No runtime probing was
  used to discover these offsets.
- The iPhone Air is a different device from the iPhone18,2 (A19 Pro) reference
  used by upstream. Address-family equivalence between 24A437/24A446 and
  24B119/24B156 does not prove that untested builds behave identically at
  runtime.
- **Use only on an authorized device, after a backup.** A bad value can panic
  the kernel or leave SpringBoard/protected state unhealthy. Reboot after any
  failed RemoteCall attempt.
