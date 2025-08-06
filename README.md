# CPU-Star - CPU Visualization and Task Pinning Tool

A C++ application that provides real-time visualization of CPU core utilization and allows pinning tasks to specific CPU cores.

## Features

- **Real-time CPU Monitoring**: Displays utilization for each CPU core/vCPU
- **Color-coded Visualization**: 
  - 🔴 Red: High utilization (>90%)
  - 🟠 Orange: Medium utilization (70-90%)
  - 🟢 Green: Low utilization (<70%)
- **Task Pinning**: Pin processes to specific CPU cores to control utilization
- **Interactive GUI**: Built with GTK4 for modern Linux desktop integration

## Prerequisites

- Linux operating system
- GCC/Clang compiler with C++17 support
- CMake (version 3.16 or higher)
- GTK4 development libraries
- pkg-config

### Installing Dependencies (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libgtk-4-dev
```

### Installing Dependencies (Fedora/RHEL)

```bash
sudo dnf install gcc-c++ cmake pkg-config gtk4-devel
```

### Installing Dependencies (Arch Linux)

```bash
sudo pacman -S base-devel cmake pkg-config gtk4
```

## Building

1. Clone or navigate to the project directory:
   ```bash
   cd cpu-star
   ```

2. Create a build directory:
   ```bash
   mkdir build && cd build
   ```

3. Configure with CMake:
   ```bash
   cmake ..
   ```

4. Build the project:
   ```bash
   make -j$(nproc)
   ```

## Running

After building, run the application:

```bash
./cpu-star
```

## Usage

1. **View CPU Utilization**: The main window displays a grid of boxes, each representing a CPU core
2. **Monitor in Real-time**: Colors update every second to reflect current utilization
3. **Pin Tasks**: Right-click on a CPU core to see options for pinning processes
4. **Increase Utilization**: Use the built-in stress test feature to artificially increase CPU load

## Architecture

- `src/main.cpp`: Application entry point and GTK4 initialization
- `src/cpu_monitor.cpp`: CPU utilization monitoring using /proc/stat
- `src/cpu_visualizer.cpp`: GTK4 GUI components and rendering
- `src/task_manager.cpp`: Process management and CPU affinity control

## License

MIT License - see LICENSE file for details.

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request
