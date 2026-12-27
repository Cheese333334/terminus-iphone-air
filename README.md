# Terminus for iPhone Air (iPhone18,4 / D23AP)

Unofficial **iPhone Air** target profiles, offsets, and unsigned builds for
[Revealer-team/Terminus](https://github.com/Revealer-team/Terminus) — the Apple
Neural Engine (ANE) kernel read/write exploit for iOS 27.0 through 27.2.1.

This repository contains:

- **Terminus** — the main kernel read/write proof app, rebuilt with iPhone Air
  profiles for four exact builds.
- **Demo** — the SpringBoard `krw_duo_remote_call` overlay demo, rebuilt for
  iPhone Air with the H18 RemoteCall offset table.
- The complete **iPhone Air offset reference** for both apps.

> [!IMPORTANT]
> **Validation status (2026-12-27).** The iPhone Air is **not** in the upstream
> Terminus tested-device table at the time of writing. These profiles are
> derived from the exact iPhone Air kernelcaches.
> **iOS 27.0.1 (24A446) has been validated on an actual iPhone Air**: the arm64e
> Demo (and the KRW/KASLR initialization it performs) completed successfully.
> iOS 27.0 (24A437), 27.2 (24B119) and 27.2.1 (24B156) remain static-derived
> and have **not** been tested on iPhone Air.

## Device and supported builds

- **Device**: iPhone Air (`iPhone18,4`), board `D23AP`, Apple A19 Pro.
- **ANE**: `com.apple.driver.AppleH16ANEInterface`, HWX CPU subtype `10`.
- **iOS range**: Terminus supports iOS 27.0–27.2.1. The vulnerability is fixed
  in **iOS 27.3 beta 1**; iOS 26.x is not affected.

| iOS version | Build | Terminus | Demo | On-device status |
| --- | --- | --- | --- | --- |
| 27.0 | `24A437` | included | included | static-derived only |
| 27.0.1 | `24A446` | included | included | **Demo confirmed working on iPhone Air (2026-12-27)** |
| 27.2 | `24B119` | included | included | static-derived only |
| 27.2.1 | `24B156` | included | included | static-derived only |

The correct profile is selected automatically from `hw.machine` (`iPhone18,4`)
and `kern.osversion`. Other builds are unsupported.

## Downloads

Both IPAs are attached to the [latest GitHub Release](https://github.com/Cheese333334/terminus-iphone-air/releases/latest).
They are **unsigned**; self-sign them with Sideloadly, AltStore, i4Tools,
TrollStore, or your own certificate before installing.

| App | IPA | Architecture | Size | SHA-256 |
| --- | --- | --- | ---: | --- |
| Terminus | [Terminus-iphone18.4-unsigned.ipa](https://github.com/Cheese333334/terminus-iphone-air/releases/latest/download/Terminus-iphone18.4-unsigned.ipa) | arm64 | 95,153,100 bytes | `8c40313dccfb8b9747a260107ebbe396eb72df464ac1ffb2c3e6f51bc16db325` |
| Demo | [Demo-iphone18.4-unsigned.ipa](https://github.com/Cheese333334/terminus-iphone-air/releases/latest/download/Demo-iphone18.4-unsigned.ipa) | arm64e | 95,235,162 bytes | `55e3423079fc521476fbad4e3c1ed9ee7d5f87ce3f1d386b385fea12895f48f6` |

- Bundle IDs: `com.0xjohnny.Terminus` and `com.forcequit.demo` — they can be
  installed side by side.
- Both IPAs bundle all four iPhone Air kernelcaches and all seven HWX templates.
- GitHub's release uploader replaces the comma in `iphone18,4` with a dot, so
  the release assets are named `Terminus-iphone18.4-unsigned.ipa` and
  `Demo-iphone18.4-unsigned.ipa`. The bytes and SHA-256 values are identical to
  the local artifacts named with a comma.
- See [SHA256SUMS.txt](SHA256SUMS.txt) for checksums of every file in this repository.

> [!WARNING]
> **Use an authorized test device and back it up first.** A wrong offset or a
> failed RemoteCall can panic the kernel, reboot the device, or leave SpringBoard
> in an unhealthy state. Do not run these builds on a primary phone.

## Quick start

### Terminus (kernel read/write self-test)

1. Confirm the device is an iPhone Air on one of the four builds above.
2. Re-sign and install [Terminus-iphone18.4-unsigned.ipa](https://github.com/Cheese333334/terminus-iphone-air/releases/latest/download/Terminus-iphone18.4-unsigned.ipa).
3. Open **Terminus** and tap **RUN TESTS** (or launch with `--auto`).
4. A successful run goes through `KASLR RESOLVED`, `KRW PROOF PASS` /
   kernel I/O conformance and ends with `PASS`.
5. If it fails, reboot before trying again, and keep the generated log.

### Demo (SpringBoard RemoteCall overlay)

1. Re-sign and install [Demo-iphone18.4-unsigned.ipa](https://github.com/Cheese333334/terminus-iphone-air/releases/latest/download/Demo-iphone18.4-unsigned.ipa).
2. Open **Demo** and tap **do it**. Keep the app in the foreground until it
   suspends itself and exits.
3. On success a `revealer_squircle.png` overlay is installed in SpringBoard.
4. **Reboot after every RemoteCall attempt.** The RemoteCall leaves boot-scoped
   exception state in the kernel.
5. `Documents/Demo.log` (accessible through File Sharing / i4Tools) contains the
   KASLR, KRW and RemoteCall diagnostic log.

> **Do not use the first arm64 Demo build.** RemoteCall needs pointer
> authentication (`PACIA`), which is inert in an arm64 process. The published
> Demo IPA is built for **arm64e**. An arm64 Demo stops with:
> `Duo RemoteCall failed: PACIA produced no signature in this process: 0x...401`.

## iPhone Air offsets at a glance

All values below are for `iPhone18,4` / `D23AP`. The full four-build tables,
remote-call offsets, hashes, and derivation notes are in
[docs/OFFSETS.md](docs/OFFSETS.md) and the machine-readable
[offsets/iphone18,4-offsets.json](offsets/iphone18,4-offsets.json).

### Main Terminus profile (key fields)

| Field | 24A437 (27.0) | 24A446 (27.0.1) | 24B119 (27.2) | 24B156 (27.2.1) |
| --- | --- | --- | --- | --- |
| `staticKernelBase` | `0xfffffe000700c000` | `0xfffffe000700c000` | `0xfffffe000700c000` | `0xfffffe000700c000` |
| `imageSize` | `0x4a18000` | `0x4a18000` | `0x4a74000` | `0x4a74000` |
| `textExecBase` | `0xfffffe000aba4000` | `0xfffffe000aba4000` | `0xfffffe000abf8000` | `0xfffffe000abf8000` |
| `scratchBase` | `0xfffffe000ba21000` | `0xfffffe000ba21000` | `0xfffffe000ba7d000` | `0xfffffe000ba7d000` |
| `hostVMInfo64` control / data | `0xfffffe000b770128` / `0xfffffe000b871030` | `0xfffffe000b770128` / `0xfffffe000b871030` | `0xfffffe000b7cc128` / `0xfffffe000b8cd030` | `0xfffffe000b7cc128` / `0xfffffe000b8cd030` |
| `bulkRead` control / data | `0xfffffe000b770218` / `0xfffffe000b8712cc` | `0xfffffe000b770218` / `0xfffffe000b8712cc` | `0xfffffe000b7cc218` / `0xfffffe000b8cd2cc` | `0xfffffe000b7cc218` / `0xfffffe000b8cd2cc` |
| read sink planes | `237, 238` | `237, 238` | `235, 236` | `235, 236` |
| write sink planes | `93, 94` | `93, 94` | `91, 92` | `91, 92` |
| `readPostObjectLinkOffset` | `0x2710` | `0x2710` | `0` | `0` |
| templates | `read_template`, `write_max_template`, `write_exact6_template`, `zero_h18_template` | same | `read_template`, `write_max_template`, `write_exact6_template`, `zero_template` | same |
| zero maps | `2` | `2` | `1` | `1` |
| `capabilities` | `0xbff` (`TransientZeroWrite`) | `0xbff` | `0xfef` (`NoTargetZero`) | `0xfef` |
| HWX CPU subtype | `10` | `10` | `10` | `10` |

### Demo RemoteCall offsets

| Field | 24A437 / 24A446 | 24B119 / 24B156 |
| --- | ---: | ---: |
| `allproc` | `0xfffffe000b7f8840` | `0xfffffe000b854940` |
| `pid_hash_descriptor` | `0xfffffe000b8af618` | `0xfffffe000b90b7f8` |
| `platform_task_policy` | `0xfffffe0007ea5600` | `0xfffffe0007eb9600` |
| `task_shared_region_slide` | `0x644` | `0x640` |
| H18 thread layout | same for all four builds | same for all four builds |

The H18 thread overrides (`thread_control_port=0x458`, `thread_t_tro=0x420`,
`thread_task_threads=0x410`, `thread_mutex_lck_mtx_data=0x448`,
`thread_ctid=0x4f8`, `thread_ipc_active=0x43b`, `thread_ast=0x43c`,
`thread_size=0x5e0`, `thread_zone_element_size=0x7e0`,
`thread_mach_exc_* = 0x3c0/0x3c4/0x3c8/0x3d0`) are layered on top of
`kKRWDuoRemoteCallOffsets24A94425`. See [docs/OFFSETS.md](docs/OFFSETS.md#remote-call-offsets).

## Repository layout

| Path | Description |
| --- | --- |
| [docs/OFFSETS.md](docs/OFFSETS.md) | Complete four-build offset reference and derivation/validation notes |
| [docs/DEMO.md](docs/DEMO.md) | Demo architecture, arm64e/PAC requirements, usage and troubleshooting |
| [offsets/iphone18,4-offsets.json](offsets/iphone18,4-offsets.json) | Machine-readable profile, HWX template and RemoteCall offsets, hashes and validation metadata |
| [offsets/iphone18,4-24A437.offsets.h](offsets/iphone18,4-24A437.offsets.h) | `kProfiles[]` row for 27.0 (24A437) |
| [offsets/iphone18,4-24A446.offsets.h](offsets/iphone18,4-24A446.offsets.h) | `kProfiles[]` row for 27.0.1 (24A446) |
| [offsets/iphone18,4-24B119.offsets.h](offsets/iphone18,4-24B119.offsets.h) | `kProfiles[]` row for 27.2 (24B119) |
| [offsets/iphone18,4-24B156.offsets.h](offsets/iphone18,4-24B156.offsets.h) | `kProfiles[]` row for 27.2.1 (24B156) |
| [patches/Terminus-iphone18,4.patch](patches/Terminus-iphone18,4.patch) | Minimal upstream patch: iPhone Air profile rows + H18 template retarget allowance |
| [patches/Demo-iphone18,4.patch](patches/Demo-iphone18,4.patch) | Demo patch: target IDs, H18 RemoteCall table, UIKit UI replacement |
| [LICENSE.txt](LICENSE.txt) | Upstream GPL-3.0 license text |

The IPA files are distributed as GitHub Release assets rather than committed to
Git history.

## How the offsets were derived

1. The exact IPSW kernelcache was extracted for each of the four iPhone Air
   builds (`kernelcache.release.d23`) and its raw SHA-256 recorded.
2. [PR #6 — OffsetFinder2](https://github.com/Revealer-team/Terminus/pull/6) and
   the upstream `tools/target_profile.py` were run independently; all reported
   addresses, image size, ANE HWX geometry and bulk-read fields matched.
3. The ANE carrier plans and capability masks follow the hardware-validated
   iPhone18,2 (A19 Pro, HWX subtype 10) profile of the corresponding or
   address-identical sibling build. Builds 24A437 / 24A446 share an address
   layout; 24B119 / 24B156 share one too.
4. The Demo RemoteCall globals were found by locating the equivalent
   `proc_iterate`, `proc_find`, `convert_port_to_task` and
   `shared_region_update_task` code sites in the iPhone Air kernelcaches and
   reading the ADRP/LDR/STR operands. The H18 thread layout was cross-checked
   against the iPhone Air code itself. Details and code addresses are in
   [docs/OFFSETS.md](docs/OFFSETS.md#remote-call-offsets).

**Hardware validation:** on 2026-12-27 the arm64e Demo completed successfully
on an iPhone Air running iOS 27.0.1 (24A446). KASLR resolution, KRW
initialization and the SpringBoard overlay all worked. 24A437, 24B119 and
24B156 are static-derived and should be treated as experimental.

## Build notes

- **Terminus IPA** is **arm64**, built with LLVM 23.1.7 (`clang` + `ld64.lld`)
  and the iPhoneOS 27.0 SDK. The SDK `.tbd` targets were extended with
  `arm64-ios` following the community
  [sdk27 notes](https://github.com/OpenMinis/MinisSkills/blob/main/ios-dev/references/sdk27.md).
  arm64 code runs on arm64e hardware; the working 24A446 Demo run
  exercises this same kernel profile and KRW path.
- **Demo IPA** is **arm64e**. RemoteCall uses pointer authentication and the
  first arm64 build failed the `PACIA` self-test on hardware. The Demo was
  rebuilt with full arm64e pointer auth and chained fixups, using a locally built
  `ld64.lld` that includes upstream LLVM PR
  [#234002](https://github.com/llvm/llvm-project/pull/234002). Its
  `__objc_imageinfo` `SignedClassRO` flag was set to Xcode's `0x50` value.
  Because the build machine has no Swift toolchain, the SwiftUI wrapper was
  replaced by an equivalent Objective-C/UIKit UI (`demo_ui.m`); the RemoteCall
  engine is unchanged.
- Patches for both apps are included for reproducibility. A macOS + Xcode 27
  build with `ARCHS=arm64e` is the upstream-recommended configuration.

## Risks and limitations

- Kernel read/write exploits can crash or panic the device. Back up your data
  and use only a device you own or are explicitly authorized to test.
- The IPAs are unsigned and require your own signing. No Apple developer
  certificate or provisioning profile is included.
- Only **24A446 (iOS 27.0.1)** has been exercised on an iPhone Air. The other
  three profiles, and the standalone Terminus `RUN TESTS` flow on every build,
  should be verified on the exact device/build before relying on them.
- This is a research proof-of-concept, not a persistent jailbreak, root, or
  AMFI/SPTM bypass.
- Do not use on iOS 27.3 beta 1 or later; the bug is fixed there.
- Upstream Terminus and Demo are GPL-3.0. This repository's profiles, patches
  and builds are distributed under the same license with upstream attribution.

## Credits and references

- [Revealer-team/Terminus](https://github.com/Revealer-team/Terminus) —
  original exploit, Demo and target-profile tooling.
- [PR #6 — OffsetFinder2](https://github.com/Revealer-team/Terminus/pull/6) —
  profile finder used for cross-checking.
- RemoteCall/H18 references: [PR #8](https://github.com/Revealer-team/Terminus/pull/8),
  [PR #19](https://github.com/Revealer-team/Terminus/pull/19),
  [PR #3](https://github.com/Revealer-team/Terminus/pull/3).
- [LLVM PR #234002](https://github.com/llvm/llvm-project/pull/234002) —
  arm64e lld-macho pointer-authentication support.
- [ipsw.me — iPhone Air firmware index](https://ipsw.me/iPhone18,4/).
- [xybp888/iOS-SDKs](https://github.com/xybp888/iOS-SDKs) — iPhoneOS 27.0 SDK.
