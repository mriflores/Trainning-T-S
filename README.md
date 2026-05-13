# Training and Introduction to Embedded Systems
# Setup Guide: STM32 Development with VS Code, CMake, and HAL (Manual Approach)

This guide explains how to set up a environment for the **STM32F401RE** (Nucleo). We will use the **HAL (Hardware Abstraction Layer)** libraries for hardware definitions and drivers, but we will configure the peripherals and interrupt handlers manually to maintain full control over the code.

---

## 1. Workflow Philosophy
Instead of using the heavy STM32CubeIDE or letting a code generator create "bloated" files, we will:
* Use **STM32CubeMX** only to download the firmware package and check pinouts.
* Use **VS Code** as our lightweight, high-performance editor.
* Use **CMake** to handle the build process, giving us control over exactly which files get compiled.

---

## 2. Required Software (Installation)

### A. Core Tools
1.  **STM32CubeMX:** [Download here](https://www.st.com/en/development-tools/stm32cubemx.html). Use this to download the F4 firmware package (Drivers/HAL).
2.  **STM32CubeCLT (Command Line Tools):** **Crucial.** This includes:
    * `arm-none-eabi-gcc`: The compiler.
    * `ST-LINK GDB Server`: For debugging.
    * `STM32CubeProgrammer`: To flash the chip.
3.  **CMake:** [Download here](https://cmake.org/download/). Ensure it is added to your system PATH.


### B. VS Code Extensions
Search for and install these in the VS Code Marketplace:
* **STM32 VS Code Extension (Official):** Provides the core integration for ST microcontrollers.
* **CMake Tools (Microsoft):** Enables CMake support in VS Code.
* **C/C++ Extension Pack (Microsoft):** For IntelliSense, code navigation, and debugging.

---
## 3. Project Structure
In this manual approach, we organize our folders to keep the HAL drivers separate from our application logic:

MY_STM32_PROJECT/
├── .vscode/                <-- Configuration for debug and build
├── Drivers/
│   ├── CMSIS/              <-- Core ARM definitions
│   └── STM32F4xx_HAL_Driver/ <-- Official HAL Source/Headers
├── src/
│   ├── main.c              <-- Application logic and manual Handlers
│   ├── stm32f4xx_it.c      <-- Manual Interrupt Service Routines (ISRs)
│   └── system_stm32f4xx.c  <-- System clock initialization
├── include/
│   └── stm32f4xx_hal_conf.h <-- HAL configuration (Enable/Disable modules)
├── CMakeLists.txt          <-- The "Script" that manages your build
├── startup_stm32f401xe.s   <-- This is the code that gets called when the processor first starts execution following a reset event
└── stm32f401xe_flash.ld    <-- Linker Script (Flash/RAM layout)

*if you have any trouble in the set up of STM32CubeIDE for Visual Studio Code follow this video [Click Here](https://www.youtube.com/watch?v=CDqQXCO6F4A). **Even if it is for MAC, just try to use your OS of preference the tutorial will be work**.
