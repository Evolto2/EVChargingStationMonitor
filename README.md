# EVChargingStationMonitor

A C++17 and CMake project for monitoring electric vehicle charging stations and analyzing faults.

## Current milestone

The first milestone defines a small charger domain model and prints a station summary from in-memory demonstration records. The records in `app/main.cpp` are illustrative only; they are not real station data. Later milestones can add validated CSV ingestion, fault rules, persistence, and reporting as separate components.

## Architecture

- `include/evcs/domain/`: public domain types used across the application.
- `src/domain/`: implementations of domain behavior.
- `app/`: executable entry point and the current demonstration workflow.
- `CMakeLists.txt`: declares the domain library, executable, C++ standard, and compiler warnings.

The domain library does not depend on the command-line application. The executable depends on the domain library, which keeps the first piece of business logic independently reusable.

## Build with Visual Studio 2022 Build Tools

Run these commands from the project directory in a Developer PowerShell or a terminal where the Visual Studio C++ environment is initialized:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
./build/Debug/evcs_monitor.exe
```

The project requires CMake 3.20 or newer and a C++17-capable compiler.
