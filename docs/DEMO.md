# Terminus Demo for iPhone Air — H18 RemoteCall overlay

The Demo app runs the Terminus kernel read/write primitive, acquires
SpringBoard's task and thread, and uses `krw_duo_remote_call` to install the
ForceQuit/Revealer squircle animation overlay in SpringBoard. Once the overlay
is installed, the Demo app suspends itself and exits.

- **Bundle ID:** `com.forcequit.demo`
- **Executable:** `Demo`
- **Minimum iOS:** 27.0
- **Published IPA architecture:** **arm64e**
- **Supported builds:** 27.0 (`24A437`), 27.0.1 (`24A446`), 27.2 (`24B119`),
  27.2.1 (`24B156`)
- **Hardware validation:** **iOS 27.0.1 / 24A446 on an iPhone Air — confirmed
  working on 2026-12-27.**
- **Source patch:** [`patches/Demo-iphone18,4.patch`](../patches/Demo-iphone18,4.patch)
  (apply after `patches/Terminus-iphone18,4.patch`).

See [OFFSETS.md](OFFSETS.md) for the complete iPhone Air profile and RemoteCall
offset tables.

## Flow

1. Run Terminus's `krw_init` (KASLR slide recovery + ANE-based kernel
   read/write).
2. Select the H18 RemoteCall table for the current `iPhone18,4` / build and
   locate SpringBoard's task/thread.
3. Execute the three-phase `krw_duo_remote_call` RemoteCall and load the
   animation overlay (`revealer_squircle.png` is bundled in the app).
4. On success the app suspends itself and exits; the overlay remains on
   SpringBoard.

Phases shown by the single button: `do it`, `defeating kASLR...`, `running
exploit...`, `finding SpringBoard...`, `remotecalling... (1/3)`, `(2/3)`,
`(3/3)`, `done!`, or `failed — reboot and try again`.

## Why the Demo IPA is arm64e

The first Demo IPA built for iPhone Air was arm64. It initialized KRW
successfully, but the RemoteCall aborted at the pointer-authentication self-test:

```
Duo RemoteCall failed: PACIA produced no signature in this process: 0x0000000000000401
```

`PACIA` does not sign pointer values in an arm64 process. RemoteCall requires a
true arm64e process, so the published Demo IPA was rebuilt for **arm64e** with
pointer authentication enabled.

Build details of the published binary:

- Target: `arm64e-apple-ios27.0`, cpusubtype `0x80000002` (userland ptrauth
  ABI version 0), `LC_BUILD_VERSION` minos/sdk 27.0.
- Linked with full pointer-authentication relocations and arm64e chained
  fixups (`LC_DYLD_CHAINED_FIXUPS`, pointer format 12 =
  `DYLD_CHAINED_PTR_ARM64E_USERLAND24`).
- Linker: a locally built `ld64.lld` from LLVM 23.1.8 plus upstream LLVM PR
  [#234002](https://github.com/llvm/llvm-project/pull/234002) (arm64e
  lld-macho pointer-auth support). The stock LLVM 23.1.7 linker available on
  the build machine rejected arm64e authenticated relocations.
- `__objc_imageinfo` flags were corrected from `0x40` to Xcode's `0x50`
  (`SignedClassRO` bit set), because clang 23.1.7 does not emit that bit (see
  LLVM PRs [#238444](https://github.com/llvm/llvm-project/pull/238444) and
  [#238445](https://github.com/llvm/llvm-project/pull/238445)). The class_ro
  pointers in the binary are authenticated fixups.
- No `LC_CODE_SIGNATURE`; self-sign before installing.
- The binary links Foundation, UIKit, IOKit, `libcompression` and `libz`.

The app is **not** built with Swift. The upstream SwiftUI wrapper
(`demo_app.swift`, `content_view.swift`) was replaced by an equivalent
Objective-C/UIKit implementation (`demo/app/demo_ui.m`): the same single button,
phase titles, `--auto-run` behavior, idle-timer handling, and suspend/exit
sequence after success. The RemoteCall engine (`duo_milestone.m`,
`duo_worker_io.m`, etc.) is unchanged apart from the iPhone Air target.

The binary also contains the iPhone Air H18 RemoteCall table:

- 24A437 / 24A446 globals: `allproc=0xfffffe000b7f8840`,
  `pid_hash_descriptor=0xfffffe000b8af618`,
  `platform_task_policy=0xfffffe0007ea5600`,
  `task_shared_region_slide=0x644`.
- 24B119 / 24B156 globals: `allproc=0xfffffe000b854940`,
  `pid_hash_descriptor=0xfffffe000b90b7f8`,
  `platform_task_policy=0xfffffe0007eb9600`,
  `task_shared_region_slide=0x640`.
- H18 thread layout for all four builds: `thread_control_port=0x458`,
  `thread_t_tro=0x420`, `thread_task_threads=0x410`,
  `thread_mutex_lck_mtx_data=0x448`, `thread_ctid=0x4f8`,
  `thread_ipc_active=0x43b`, `thread_ast=0x43c`, `thread_size=0x5e0`,
  `thread_zone_element_size=0x7e0`, `thread_mach_exc_*=0x3c0/0x3c4/0x3c8/0x3d0`.

Refer to [OFFSETS.md](OFFSETS.md#remote-call-offsets) for code-site evidence
and the inherited baseline fields.

## Install and run

1. Verify the iPhone Air is on one of the four supported builds.
2. Re-sign and install the Demo IPA from the
   [latest release](https://github.com/Cheese333334/terminus-iphone-air/releases/latest)
   using your own certificate (Sideloadly, AltStore, i4Tools, etc.).
3. Reboot once before the first attempt.
4. Open **Demo** and tap **do it**. Keep the app in the foreground until it
   suspends and exits. A successful run leaves the animated overlay on
   SpringBoard.
5. The log is stored at `Documents/Demo.log` in the app sandbox and can be
   exported via File Sharing / i4Tools. `--auto-run` is supported for launch
   arguments.
6. **Reboot after the demo.** RemoteCall leaves boot-scoped exception state in
   the kernel. Do not start another RemoteCall attempt in the same boot cycle.

If the button shows `failed — reboot and try again`:

- Reboot, then confirm the device is still an iPhone Air and the build exactly
  matches one of the supported builds.
- Export `Demo.log` and look at the final `Duo RemoteCall failed:` line.
- `PACIA produced no signature in this process` means you are running the old
  arm64 Demo build; use the arm64e IPA from this repository's release.

## Hardware validation

On **2026-12-27** the arm64e Demo IPA in this repository completed
successfully on an **iPhone Air (iPhone18,4) running iOS 27.0.1 (24A446)**.
The run covered KASLR recovery, KRW initialization, H18 RemoteCall selection
and the SpringBoard overlay. The three other builds (24A437, 24B119, 24B156)
remain static-derived and untested on iPhone Air.

## Risks

- RemoteCall manipulates additional kernel state beyond the plain KRW
  read/write test. A bad offset or interrupted run can leave SpringBoard
  unhealthy or panic the kernel. Use only a device you own or are authorized
  to test, and back it up first.
- This is a research demonstration, not a persistent jailbreak, root, or
  AMFI/SPTM bypass.
- The vulnerability is fixed in iOS 27.3 beta 1; do not use this on fixed
  versions.
- Upstream Terminus and Demo are GPL-3.0; the patch and build in this
  repository are distributed under the same license with upstream attribution.
