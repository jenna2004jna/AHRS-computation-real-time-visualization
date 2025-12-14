# 🛰️ Level-2 AHRS Telemetry System (Madgwick + 3D Visualization)

This project implements a Level-2 AHRS telemetry pipeline using the Madgwick filter.  
Simulated IMU data is fused to compute roll, pitch, and heading, transmitted using binary telemetry with CRC-16, and visualized in real time as a 3D rotating cube using Python.

---

## 📌 Features

- **Madgwick AHRS algorithm (C)**
- **Simulated accelerometer, gyroscope, magnetometer data**
- **Binary telemetry frame**
- **CRC-16 error detection**
- **UART communication using virtual serial ports**
- **Real-time 3D cube visualization (matplotlib)**
- **Update rate:** 10 Hz

---

## 🧰 Requirements

### Operating System
- Ubuntu / Ubuntu WSL (Windows Subsystem for Linux)

### Software
- GCC
- Python 3.8+
- VS Code

### 🧩 VS Code Extensions to Install

Open VS Code → Extensions (`Ctrl+Shift+X`) and install:

- **C/C++ – Microsoft**  
  For compiling and editing C files
- **Python – Microsoft**  
  For running Python scripts
- (Optional) **WSL – Microsoft**  
  Recommended if using Windows + WSL

### 📦 Python Libraries (Install Once)

Open VS Code Terminal and run:
```sh
sudo apt update
sudo apt install -y gcc socat python3 python3-pip python3-tk
pip3 install pyserial matplotlib
```

---

## 📁 Project Structure

```
level2_ahrs_binary/
├── ahrs_madgwick.c     # AHRS algorithm
├── crc16.c             # CRC-16 calculation
├── transmitter.c       # Binary telemetry transmitter
├── receiver_3d.py      # Python receiver + 3D cube
└── README.md
```

---

## 🧪 How the System Works (Overview)

```
Simulated IMU → Madgwick AHRS → Binary Frame + CRC16
            → UART (Virtual Serial Port)
            → Python Receiver → 3D Cube Visualization
```

---

## ▶️ How to Run the Project (IMPORTANT)

You will use **3 terminals** in VS Code.

---

### 🔹 Terminal 1 — Compile the C Code

```sh
gcc transmitter.c ahrs_madgwick.c crc16.c -lm -o transmitter
```

- ✔ Creates the `transmitter` executable
- ✔ Run once unless code changes

---

### 🔹 Terminal 2 — Create Virtual UART (DO NOT CLOSE)

```sh
socat -d -d pty,raw,echo=0 pty,raw,echo=0
```

**Example output:**
```
PTY is /dev/pts/6
PTY is /dev/pts/7
```

- `/dev/pts/6` → C transmitter
- `/dev/pts/7` → Python receiver

⚠️ Keep this terminal open.

---

### 🔹 Terminal 3 — Run the C Transmitter

```sh
./transmitter > /dev/pts/6
```

- ✔ Sends binary AHRS data at 10 Hz
- ✔ Leave running

---

### 🔹 Terminal 4 — Run the Python Receiver

**Before running, edit `receiver_3d.py`:**

```python
PORT = "/dev/pts/7"
```
_(Set this to your actual Python receiver port from above)_

Then run:
```sh
export DISPLAY=:0
python3 receiver_3d.py
```

---

## ✅ Expected Output

- A matplotlib window opens
- A 3D wireframe cube is visible
- The cube rotates smoothly
- Rotation follows roll, pitch, and heading
- Update rate ≈ 10 Hz

---

## ⚠️ Common Notes

- `QStandardPaths` warning → **safe to ignore**
- PTY numbers change every time socat runs → **update Python port accordingly**
- Use `Ctrl+C` to stop programs (not `Ctrl+Z`)

---

## 🧠 How AI Was Used

AI assistance was used to:
- Understand AHRS algorithms
- Validate telemetry protocol
- Debug serial communication
- Design visualization and documentation

---

## 📈 Performance

| Parameter              | Value        |
|------------------------|-------------|
| Update Rate            | 10 Hz       |
| Latency                | < 100 ms    |
| CRC Errors             | None        |
| Visualization Stability| High        |

---
