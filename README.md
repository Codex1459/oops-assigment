# 🗳️ Secure Online Voting System v1.0

A high-performance, GUI-based voting management system built with C++ and the Win32 API. This application features a modern "Deep Oceanic" dark theme and robust voting logic designed for academic and small-scale election management.

## ✨ Features

- **Voter Registration**: Securely register voters with unique IDs.
- **Candidate Management**: Add candidates and view them in real-time.
- **Secure Voting**: Built-in logic to prevent double-voting and ensure data integrity.
- **Live Results**: Real-time sorted leaderboard with winner detection (including tie-handling).
- **Premium UI**: Modern dark mode interface built with color theory principles and Segoe UI typography.

## 🛠️ Technology Stack

- **Language**: C++11 or higher
- **Framework**: Win32 API (Native Windows)
- **Compiler**: MinGW / g++
- **Libraries**: `comctl32`, `gdi32`, `user32`

## 🚀 Getting Started

### Prerequisites

Ensure you have MinGW installed and added to your system PATH. You can verify this by running:
```bash
g++ --version
```

### Compilation

To compile the application with all required system libraries and the GUI subsystem, run the following command in your terminal:

```bash
g++ main.cpp -o main.exe -lcomctl32 -lgdi32 -luser32 -mwindows
```

### Running the Application

After successful compilation, execute the generated file:

```bash
./main.exe
```

> [!TIP]
> If you encounter a "Permission Denied" error during compilation, it means the application is likely still running in the background. Close it or run `taskkill /F /IM main.exe` to terminate it.

## 🎨 UI Design

The interface is designed with **Color Theory** in mind:
- **Background**: `#0F172A` (Deep Navy) for reduced eye strain and a premium feel.
- **Accents**: `#38BDF8` (Sky Blue) for interactive elements and list highlights.
- **Typography**: Optimized using **Segoe UI** for maximum clarity and professional appearance.

## 📜 License

This project is developed for educational purposes (OOP Assignment). Feel free to modify and adapt it for your own needs.
