# IVRecomp

A static recompilation of the Xbox 360 version of **Grand Theft Auto IV** (2008) to native PC (Windows x64), developed from scratch in C++20 as a **SACE Stage 2 Digital Technologies** major project.
>[!IMPORTANT]
> **Legal Notice:** This repository contains **zero** copyrighted Rockstar Games assets, executables, scripts, or audio files. Users must provide their own legally obtained copy of *Grand Theft Auto IV* (Xbox 360) to extract and recompile the game binaries locally.

>[!NOTE]
>This project uses the Australian copy of *Grand Theft Auto IV*, PE Module name: default_aus.exe

---

## Project Goal
Boot *Grand Theft Auto IV* cleanly from cold startup past the Rockstar logos, main menu, loading screens, and *"The Cousins Bellic"* opening cutscene into **live, interactive 3D gameplay in Broker** with working Xenos-translated graphics, audio, and controller/keyboard input.

---

## Development Status & Roadmap


### Phase 1: Summer Holidays - Build Pipeline & Lifter Core (Dec 2026 - Jan 2027)
*Focus: Establish a reproducible CMake build system, binary loader, and working PowerPC-to-C++ static lifter.*
- &#9745; **Milestone 1.1 - Clean Build Pipeline & Repo Setup:** C++20 + CMake architecture, Precompiled Headers (PCH), automated `FetchContent` deps (`fmt`, `spdlog`, `SDL`, `Catch2`), and Catch2 sanity tests.
- &#9706; **Milestone 1.2 - Endianness & XEX2 Binary Loader:** Big-endian to little-endian memory bus primitives, XEX2 header parsing, decryption/decompression, and Catch2 verification tests.
- &#9744; **Milestone 1.3 - Static PowerPC-to-C++ Lifter Core:** Lifting core Xenon integer, FPU, and VMX128 vector instructions into batched C++ translation units.
- &#9744; **Milestone 1.4 - Jump-Table Recovery & Verification:** IDA script-assisted switch/jump-table extraction.

### Phase 2: Term 1 - HLE Kernel & RAGE Engine Bring-Up (Feb - Apr 2027)
*Focus: Emulate core Xbox 360 OS/kernel services so the recompiled executable initialises the RAGE engine.*
- &#9744; **Milestone 2.1 - Xbox 360 HLE Kernel & Threading:** Implement `xboxkrnl.exe` virtual memory management (`NtAllocateVirtualMemory`), file I/O, critical sections, semaphores, and host thread scheduling.
- &#9744; **Milestone 2.2 - Memory-Mapped I/O & Sync Stability:** Resolve multi-core synchronisation edge cases and big-endian memory bus hooks.
- &#9744; **Milestone 2.3 - MVP Target (RAGE Engine Initialisation):** Boot past C-runtime startup, mount user-supplied `.rpf` archives, and reach the main RAGE engine loop without fatal kernel exceptions.

### Phase 3: Term 2 - Graphics, Audio & Playable Gameplay (May - Jul 2027)
*Focus: Translate Xenos GPU commands and shaders to PC graphics APIs and reach interactive gameplay.*
- &#9744; **Milestone 3.1 - Xenos GPU & D3D9 Command Translation:** Translate Xbox 360 D3D9 ring-buffer commands, vertex/index buffers, and Xenos shader microcode to modern PC graphics APIs.
- &#9744; **Milestone 3.2 - Title Screen & Loading Pipeline:** Render intro logos, UI menus, and loading artwork cleanly.
- &#9744; **Milestone 3.3 - Audio & Input Integration:** Hook XAudio2/XMA audio decoding and map controller/keyboard input polling.
- &#9744; **Milestone 3.4 - Core Target (Playable Opening Gameplay):** Boot past *"The Cousins Bellic"* intro cutscene into live 3D control of Niko in Broker at stable frame times.

### Phase 4: Term 3 - Optimisation & SACE Folio Evaluation (Jul - Sep 2027)
*Focus: Performance profiling, frame-pacing improvements, and quantitative evaluation.*
- &#9744; **Milestone 4.1 - Frame-Pacing & Shader Caching (Stretch Goal):** Async pipeline caching to eliminate shader stutter and decouple RAGE physics/script timing above 30 FPS.
- &#9744; **Milestone 4.2 - Automated Benchmarking:** Repeatable 60-second telemetry runs in Broker logging average FPS, 1% lows, CPU thread utilisation, and memory footprint.
- &#9744; **Milestone 4.3 - Final SACE AT3 Submission:** Complete architecture documentation, AI-assisted reverse engineering verification logs, and quantitative evaluation report.

---

## Repository Architecture

```text
IVRecomp/
├── common/           # Big-endian wrappers, memory bus abstractions, logging, shared types
├── lifter/           # XEX2 loader, PowerPC/VMX128 instruction decoder, C++ code generator
├── runtime/
│   ├── kernel/       # High-Level Emulation (HLE) of xboxkrnl.exe threading, memory, and file I/O
│   ├── gpu/          # Xenos GPU command buffer translation and PC shader pipeline
│   └── audio/        # XMA decoding and host audio output abstraction
├── tests/            # Catch2 automated unit tests for endianness, XEX2 parsing, and CPU lifting
└── docs/             # Architecture specs, devlogs, and SACE Stage 2 documentation
```
<!-- The roadmap's outline was designed using Gemini Hydrogen and was detailed by myself -->