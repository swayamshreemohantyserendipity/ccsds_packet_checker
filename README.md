# CCSDS Packet CRC Validator

This is a minimal, lightweight C++ project designed to validate the integrity of **Consultative Committee for Space Data Systems (CCSDS) Telemetry (TM) Transfer Frames**. 

It specifically checks the packet by computing the **CRC-16/CCITT-FALSE** checksum over the header and payload, and comparing it against the 2-byte CRC trailer attached to the end of the packet.

## 🧮 CRC Algorithm Details
This project implements the **CRC-16/CCITT-FALSE** algorithm, which is the exact standard error detection method specified by CCSDS for Space Packets.

* **Polynomial**: `0x1021` (representing mathematical polynomial $x^{16} + x^{12} + x^5 + 1$)
* **Initial Value**: `0xFFFF`
* **Final XOR**: `0x0000`
* **Reflected Input/Output**: False

**References**:
* [CCSDS TM Space Data Link Protocol (Blue Book, 132.0-B-3, Section 4.1.6)](https://public.ccsds.org/Pubs/132x0b3.pdf) - *This defines the exact Frame Error Control Field (FECF) encoding procedure and $G(X) = X^{16} + X^{12} + X^5 + 1$ generating polynomial.*

## 🚀 Features
* **Minimalist Logic**: Focused purely on packet validation (CRC checking) without unnecessary payload extraction overhead.
* **SOLID Principles**: Uses the Dependency Inversion Principle (DIP) via the `IPacketSource` interface, allowing packet data to be loaded from various sources without changing the core validation logic.
* **Pre-built Sources**:
  * `VectorPacketSource`: Pass raw bytes directly via `std::vector<uint8_t>`.
  * `HexPacketSource`: Pass packets as continuous hexadecimal strings (e.g., `"0442A9..."`).

---

## 🛠️ Prerequisites

To build and run this project, you will need:
1. **C++ Compiler**: A compiler supporting C++11 or higher (e.g., GCC/MinGW, MSVC, Clang).
2. **CMake**: Version 3.10 or higher.

### Installing Prerequisites (Windows)
If you don't have a C++ compiler and CMake installed on Windows, follow these steps:

1. **Install CMake**:
   * Download the Windows installer from the [official CMake website](https://cmake.org/download/).
   * During installation, make sure to check the box that says **"Add CMake to the system PATH for all users"**.

2. **Install MinGW (GCC Compiler)**:
   * Download [MSYS2](https://www.msys2.org/) or a standalone MinGW-w64 build.
   * If using MSYS2, open the MSYS2 terminal and run: `pacman -S mingw-w64-x86_64-gcc`
   * Add the MinGW `bin` directory (e.g., `C:\msys64\mingw64\bin` or `C:\MinGW\bin`) to your Windows **Environment Variables -> Path**.

3. **Verify Installation**:
   Open a new terminal (Command Prompt or PowerShell) and run:
   ```powershell
   cmake --version
   g++ --version
   ```
   Both commands should output their respective version numbers without errors.

---

## 🏗️ How to Build

This project uses an "out-of-source" build directory to keep the source tree clean.

1. Open your terminal and navigate to the root of this project.
2. Create a `build` directory and move into it:
   ```powershell
   mkdir build
   cd build
   ```
3. Generate the build files using CMake. *(If you are using MinGW on Windows, specify the generator as shown below)*:
   ```powershell
   cmake -G "MinGW Makefiles" ..
   ```
   *(Note: If you are on Linux, macOS, or using Visual Studio on Windows, you can usually just run `cmake ..`)*
4. Compile the project:
   ```powershell
   cmake --build .
   ```

---

## 🏃‍♂️ How to Run

Once compiled, an executable named `ccsds_packet_checker.exe` (or just `ccsds_packet_checker` on Linux/Mac) will be generated inside the `build` folder.

Run it from the terminal:
```powershell
.\ccsds_packet_checker.exe
```

---

## 📝 Dummy Input and Output Example

The `main.cpp` file contains two examples of how to use the validator:

### 1. Vector Input Example
```cpp
std::vector<uint8_t> sampleData = {
    0x04, 0x42,       // global_vc_id: Version(0) | SCID(0x044 = 68) | VCID(0) | OCF(0)
    0x00,             // master_frame_count
    0x00,             // virtual_frame_count
    0x18, 0x00,       // data_field_status: Header Pointer 0, Seg len 0b11
    0x41, 0x42, 0x43, // Payload ("ABC")
    0xC2, 0x08        // CRC16-CCITT Computed Trailer
};

VectorPacketSource vectorSource(sampleData);
processPacket(vectorSource);
```

### 2. Hex String Input Example
```cpp
std::string hexData = "0442A9A918000001E6EE01F1...<truncated>";
HexPacketSource hexSource(hexData);
processPacket(hexSource);
```

### Expected Output
When you run the executable, the program will validate both inputs against the CRC calculation and output the results:

```text
Testing Sample CCSDS Vector: Packet Valid!

----------------------------

Testing User Hex String: Packet Invalid!
```
*(Note: The hex string provided in the example is intentionally modified/corrupted or lacks a matching CRC, hence it evaluates as Invalid).*