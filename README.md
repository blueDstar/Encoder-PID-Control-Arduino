# Encoder PID Control System (Arduino + Proteus)

This project implements an encoder-based measurement system and PID control for motor speed using Arduino. It includes pulse reading, speed calculation, and closed-loop PID control with simulation support in Proteus.

---

## 🔹 Features

- Encoder pulse reading
- Speed calculation (RPM / RPS)
- Serial data plotting support
- PID control with adjustable setpoint
- Closed-loop control using encoder feedback
- Proteus simulation files included

---

## 🔹 Project Structure

### 📁 Proteus Simulation

- `encoder_pid_simulation.pdsprj`  
  Main Proteus simulation project for encoder and PID system.

- `encoder_pid_simulation.workspace`  
  Workspace configuration (layout settings).

- `encoder_pid_simulation_backup.pdsprj`  
  Backup version of the simulation project.

- `encoder_pid_simulation_autosaved.pdsprj`  
  Autosaved simulation file.

---

### 📁 Encoder

- `encoder_pulse_read.ino`  
  Reads pulses from encoder.

- `encoder_pulse_plot_serial.ino`  
  Sends encoder data via Serial for plotting.

- `encoder_rps_calculation.ino`  
  Calculates rotation per second (RPS).

- `encoder_speed_calculation.ino`  
  Calculates rotational speed based on encoder pulses.

---

### 📁 PID Control

- `pid_setpoint_control.ino`  
  Basic PID control using a setpoint.

- `pid_with_encoder_feedback.ino`  
  PID control with real encoder feedback.

- `pid_test.ino`  
  Test file for tuning and experimenting PID behavior.

---

## 🔹 Technologies Used

- Arduino (C/C++)
- Serial Communication
- Encoder (feedback sensor)
- PID Control Algorithm
- Proteus Simulation

---

## 🔹 Notes

- Proteus workspace and autosave files are optional and can be ignored.
- Encoder and PID files are designed to work together in a closed-loop control system.

---

## 🔹 Author

- GitHub: blueDstar