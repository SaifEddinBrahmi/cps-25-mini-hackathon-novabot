# Pico-Pololu Starter

This folder provides a minimal and well-structured starting point for developing applications for the Pololu 3pi+ 2040 Robot using the Raspberry Pi Pico SDK and the Pololu 3pi+ library.

---

## Assumptions

Before building, ensure that an environment variable named `POLOLU_LIB_PATH` is defined and points to the root directory of the C Pololu 3pi+ 2040 Robot library.

Expected file organization under `${POLOLU_LIB_PATH}`:

- `imu.c` and `imu.h` are present at the top level.  
- The `CMakeLists.txt` inside the library:
  * Generates the PIO header files for both the QTR sensors and the quadrature encoder.
  * Includes `imu.c` in the build process.
  * Links against the `hardware_i2c` library.
- `include/pololu_3pi_2040_robot.h` includes all required header files for the Pololu robot API.

---

## Files Organization

Within this folder, you will find:

- **`main.c`** – Contains the `main()` function and defines the robot’s overall behavior.  
- **`CMakeLists.txt`** – Configures the project build. It is adapted from the solutions developed in the Labs of Part I and is ready to use.  
- **`Makefile`** – Provides convenient commands for building, cleaning, and flashing the project.


## Makefile Commands

| Command | Description |
|----------|--------------|
| `make build` | Cleans and then rebuilds the entire project from scratch. |
| `make clean` | Removes the `build/` directory and all generated files. |
| `make remake` | Runs `make` inside the existing `build/` directory (useful when only `.c` files are modified). |
| `make flash` | Uses `picotool` to flash the compiled program to the **RP2040** on the **Pololu 3pi+ 2040 Robot**. |


## Notes

- Ensure that the `POLOLU_LIB_PATH` environment variable is **exported** in your terminal before running any build command:
  ```bash
  export POLOLU_LIB_PATH=/path/to/pololu-3pi-2040-robot
  ```
- This starter project serves as the foundation for the upcoming lab and hackathon exercises, where you will progressively extend the functionality (sensors, motor control, dead reckoning, and autonomous navigation).