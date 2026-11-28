# EVChargingStationMonitor

A C++17 and CMake project for monitoring electric vehicle charging stations and analyzing faults.

## Current milestone

The current milestone defines a small charger domain model, reads demonstration records from CSV, validates each row, and prints a station summary. The records in `data/chargers.csv` are illustrative only; they are not real station data.

## Architecture

- `include/evcs/domain/`: charger and state types used across the application.
- `src/domain/`: domain behavior, including conversion between state values and text.
- `include/evcs/io/` and `src/io/`: CSV input and validation.
- `app/`: executable entry point and the monitoring workflow.
- `data/chargers.csv`: demonstration input data.
- `CMakeLists.txt`: declares the domain library, executable, C++ standard, and compiler warnings.

The CSV reader depends on the domain library, and the executable depends on the CSV reader. This keeps file-format handling separate from charger-state rules and console presentation.

## Build with Visual Studio 2022 Build Tools

Run these commands from the project directory in a Developer PowerShell or a terminal where the Visual Studio C++ environment is initialized:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
./build/Debug/evcs_monitor.exe
```

The project requires CMake 3.20 or newer and a C++17-capable compiler.

To load a different CSV file, pass its path as the first argument. The CSV header must be `id,connector_type,rated_power_kw,state`; supported states are `Available`, `Charging`, and `Fault`. This first reader supports simple comma-separated fields without quoted commas.
