# 🏆 SnapCup- (Win32 / C++ Screen Capture Utility)

**SnapCup-** is a lightweight, high-performance Windows desktop screenshot application written in pure **C++17**, utilizing the **Win32 API** and **GDI+**. It features modular architecture, dynamic double-buffered rendering, real-time zoom functionality, and zero heavy third-party dependencies.

---

## ✨ Core Features

- **Rectangle Selection:** Precision drag-and-drop region capture.
- **Freehand Snipping:** Draw custom free-form paths for irregular screen areas.
- **Real-time Magnifier:** Smooth mouse wheel zooming for pixel-accurate selection.
- **Pure Native Performance:** Built directly on top of Windows core libraries (`gdiplus`, `win32`).
- **Resource Compilation:** Embedded application icons directly into the binary using `windres`.
- **Modular Design:** Strict architectural separation between UI logic and core system callbacks.

---

## 🛠️ Tech Stack & Architecture

- **Language:** C++17
- **Graphics Engine:** GDI+ (Anti-aliasing, Memory DC, Double Buffering)
- **Framework:** Win32 Desktop API / Windows Message Hooks
- **Toolchain:** MinGW-w64 (`g++`, `windres`)

---

## 🚀 Building & Running

### Prerequisites
- GCC / MinGW-w64 toolchain installed on Windows.

### Compilation Steps

1. **Compile Binary Resources:**
   ```powershell
   windres -I resource resource/resource.rc -o resource.o
