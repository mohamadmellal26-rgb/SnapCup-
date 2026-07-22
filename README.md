![C++](https://img.shields.io/badge/Language-C%2B%2B17-4A4A4A?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20x64-333333?style=flat-square)
![API](https://img.shields.io/badge/API-Win32%20%2F%20GDI%2B-2B2B2B?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-222222?style=flat-square)

# SnapCup

**SnapCup** is a zero-dependency, high-performance Windows desktop capture utility engineered in pure **C++17**. Built directly on top of the **Win32 API** and **GDI+**, it eliminates runtime abstraction overheads, delivering raw system responsiveness and pixel-accurate screen manipulation.

---

## Technical Specifications

* **Custom Region Selection:** Precision coordinate tracking for bounding-box capture.
* **Freehand Vector Pathing:** Dynamic arbitrary polygon clipping for complex selection boundaries.
* **Real-time Pixel Magnifier:** Double-buffered viewport zooming via high-frequency mouse wheel input.
* **Native OS Integration:** Directly accesses Windows Subsystem display buffers without third-party frameworks.
* **Embedded Resource Compilation:** Binary assets natively linked using the `windres` toolchain.
* **Modular Software Architecture:** Explicit architectural decoupling between OS event loops and UI rendering layers.

---

## System Architecture & Stack

* **Core Language:** C++17 (ISO/IEC 14882:2017 standard)
* **Graphics Engine:** GDI+ Subsystem (Memory Device Contexts, Anti-aliasing, Double Buffering)
* **Operating System Interfaces:** Win32 API / Windows Event Hooks
* **Build Toolchain:** MinGW-w64 (`g++`, `windres`)

---

## Build Configuration & Execution

### Prerequisites
* GCC / MinGW-w64 Toolchain configured in environment PATH.

### Build Sequence

1. **Compile Native Resource Objects:**
   ```powershell
   windres -I resource resource/resource.rc -o resource.o
