# ⚙️ Vole Machine Simulator

### Building a Computer System, One Instruction at a Time.

<p align="center">
  <a href="https://isocpp.org/">
    <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17"/>
  </a>
  <a href="https://www.qt.io/">
    <img src="https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white" alt="Qt 6"/>
  </a>
  <a href="https://cmake.org/">
    <img src="https://img.shields.io/badge/CMake-Build-064F8C?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake"/>
  </a>
  <img src="https://img.shields.io/badge/Design-OOP-8B5CF6?style=for-the-badge" alt="OOP"/>
  <img src="https://img.shields.io/badge/Interface-GUI-EC4899?style=for-the-badge" alt="GUI"/>
</p>

---

## 📑 Table of Contents

| | | |
|:---:|:---:|:---:|
| [🚀 About the Project](#-about-the-project) | [✨ Key Features](#-key-features) | [🎨 Graphical Interface](#-graphical-interface--inside-the-hardware) |
| [🏗️ Project Architecture](#-project-architecture) | [📚 Supported Instructions](#-supported-instructions) | [🧪 Sample Programs](#-sample-programs) |
| [🛠️ Technologies Used](#-technologies-used) | [🚀 Getting Started](#-getting-started) | [🎯 What We Learned](#-what-we-learned) |
| [👥 Meet the Team](#-meet-the-team) | [💡 Final Thoughts](#-final-thoughts) |

---

## 🚀 About the Project

**Vole Machine Simulator** is a C++ implementation of a simplified computer system designed to demonstrate how a processor executes machine-language instructions.

The project brings computer architecture concepts to life through two complementary interfaces:

- **Console Interface:** Interact with the simulator through a command-line menu, load programs, execute instructions, and inspect the machine's state.
- **Graphical Interface:** Explore the internal components of the simulated computer through an interactive visual dashboard that illustrates how instructions move through the processor.

From memory and registers to the CPU and ALU, the simulator provides a hands-on experience of how a computer processes instructions.

> More than just executing instructions, this project is about understanding what happens inside the machine.

## ✨ Key Features

### 🖥️ Two Interactive Interfaces

- Console-based simulator for command-line interaction.
- Graphical dashboard built with Qt Widgets.
- Program loading from text files.
- Customizable hexadecimal starting address.
- Step-by-step execution and automatic Run All mode.
- Reset functionality to restart program execution.

### ⚙️ CPU & Processing

- Simulated CPU with Program Counter (PC) and Instruction Register (IR).
- Fetch, Decode, and Execute instruction cycle.
- Arithmetic operations, including integer and floating-point addition.
- Logical operations: AND, OR, and XOR.
- Bitwise rotation.
- Conditional jumps and program control.
- HALT instruction to stop execution.

### 🧠 Memory & Registers

- 256 bytes of simulated main memory.
- 16 general-purpose registers.
- Hexadecimal memory and register representation.
- Manual editing of registers and memory cells.
- Visual tracking of memory and register activity.

### 📟 Output & Monitoring

- Screen output for executed programs.
- Live CPU state updates.
- ALU operation visualization.
- Program execution status and progress tracking.

---

## 🎨 Graphical Interface — Inside the Hardware

The GUI transforms the simulator into an interactive computer architecture dashboard.

Instead of simply seeing the final result, users can follow the internal operations that take place during instruction execution.

### Main Dashboard

The dashboard brings together the major components of the simulated machine:

- Main Memory: A 16 × 16 grid representing all 256 memory bytes.
- CPU: Displays the Program Counter and Instruction Register.
- Control Unit: Shows the decoded instruction.
- ALU: Displays arithmetic and logical operations and their results.
- Register File: Displays all 16 registers and highlights register activity.
- Screen Output: Displays the output produced by the running program.
- Program Execution Cards: Shows instructions, their addresses, and their execution states.

### Visual Instruction Cycle

One of the main features of the GUI is its ability to demonstrate the three stages of instruction execution:

| Stage | What Happens |
|---|---|
| **1. Fetch** | The CPU retrieves the next instruction from memory. |
| **2. Decode** | The Control Unit interprets the instruction and identifies the required operation. |
| **3. Execute** | The CPU performs the operation and updates the machine state. |

Each stage is visually highlighted, allowing users to follow the instruction cycle as it happens.

### Interactive GUI Features

- **Step:** Advance through Fetch, Decode, and Execute one phase at a time.
- **Run All:** Automatically execute the program.
- **Pause:** Temporarily stop automatic execution.
- **Reset:** Restore the machine to its initial program state.
- **Open Program:** Load a machine-language program from a text file.
- **Load Address:** Choose the hexadecimal memory address where the program starts.
- **Edit Memory:** Double-click a memory cell to modify its value.
- **Live Register Updates:** Observe register values and identify read/write activity.
- **ALU Monitoring:** Follow operations and observe the zero and carry flags.
- **Execution Tracking:** Identify completed, running, next, and waiting instructions.

The dashboard also uses color-coded highlights to distinguish program instructions, the current instruction, and the next memory location to be fetched.

---

## 🏗️ Project Architecture

The simulator is built using object-oriented programming principles, with separate classes responsible for different parts of the simulated computer.

| Component | Responsibility |
|---|---|
| `CPU` | Controls instruction execution and processor state. |
| `ALU` | Performs arithmetic and logical operations. |
| `Memory` | Manages the 256-byte main memory. |
| `RegisterFile` | Stores and manages the 16 CPU registers. |
| `Instruction` | Represents machine-language instructions. |
| Instruction Classes | Implement individual operations such as addition, loading, storing, and jumping. |
| `Program` | Parses and manages machine-language programs. |
| `Screen` | Handles program output. |
| `Simulator` | Coordinates the console-based simulation. |
| `MainWindow` | Builds and manages the graphical interface. |
| `MemCell` | Represents an individual editable memory cell in the GUI. |

### How the Components Work Together

The CPU fetches instructions from memory, decodes them, and executes the required operations.

The ALU handles calculations and logical operations, while the register file and memory store the data needed during execution.

Both interfaces use the simulator's underlying machine components, providing different ways to interact with the same computer model.

---

## 📚 Supported Instructions

The simulator implements machine-language instructions for data movement, arithmetic, logical operations, and program control.

| Instruction | Description |
|---|---|
| Load Memory | Loads data from memory into a register. |
| Load Immediate | Loads a value directly into a register. |
| Store | Stores register data in memory. |
| Move | Transfers data between registers. |
| Integer Addition | Adds integer values. |
| Floating-Point Addition | Adds floating-point values. |
| AND | Performs a bitwise AND operation. |
| OR | Performs a bitwise OR operation. |
| XOR | Performs a bitwise XOR operation. |
| Rotate | Performs a bitwise rotation. |
| Jump | Performs a conditional jump. |
| Output | Sends data to the output screen. |
| Halt | Stops program execution. |

---

## 🧪 Sample Programs

The project includes sample machine-language programs demonstrating different operations and programming concepts.

| Program | Concept |
|---|---|
| Add 3 Numbers | Arithmetic operations |
| Number Equality | Comparison and conditional execution |
| Bitwise Rotation and AND | Bitwise operations |
| Multiplication via Repeated Addition | Loops and arithmetic |
| Countdown | Conditional jumps and repetition |
| Subtraction | Arithmetic operations |
| Addition and Bitwise OR | Arithmetic and logical operations |
| Bitwise Operations | Logical instructions |
| Even or Odd | Conditional logic |
| Minimum of Two Numbers | Comparison and branching |

---

## 🛠️ Technologies Used

- **C++17** — Core programming language.
- **Object-Oriented Programming** — Classes, encapsulation, inheritance, and polymorphism.
- **Qt Widgets** — Graphical user interface.
- **CMake** — GUI project configuration and build management.
- **Standard Template Library (STL)** — Data structures and utilities.

### Concepts Applied

- Computer Architecture Fundamentals
- CPU Organization and Instruction Execution
- Fetch–Decode–Execute Cycle
- Memory Management and Register Operations
- Machine Language and Hexadecimal Representation
- Arithmetic and Logical Operations
- Object-Oriented Design
- GUI Development and Event Handling

---

## 🚀 Getting Started

### 1. Clone the Repository

```bash
git clone <repository-url>
cd assignment2
```

### 2. Run the Console Version

Compile the source files using a C++17 compiler:

```bash
g++ -std=c++17 *.cpp -o VoleSimulator.exe
```

Run on Windows:

```powershell
.\VoleSimulator.exe
```

### 3. Build the GUI Version

The graphical interface requires **Qt Widgets** and **CMake**.

Make sure Qt and a compatible C++ compiler are installed and configured.

Configure the project:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="YOUR_QT_PATH"
```

Build the GUI:

```bash
cmake --build build --config Release
```

Run the generated executable from the build directory. On Windows, it will typically be:

```powershell
.\build\VoleGui.exe
```

### 4. Load a Program

- Open a machine-language text file.
- Enter an even hexadecimal starting address.
- Choose Step or Run All to begin execution.
- Use Reset to restart the simulation.

---

## 🎯 What We Learned

Building this project gave us practical experience with:

- Understanding how a simplified processor works internally.
- Translating machine-language instructions into executable operations.
- Designing an object-oriented architecture with interconnected components.
- Implementing arithmetic, logical, and control-flow instructions.
- Managing memory and CPU registers.
- Building a graphical interface using Qt Widgets.
- Connecting GUI events to the underlying simulation engine.
- Visualizing complex execution processes through interactive elements.
- Collaborating as a team to develop a complete software project.

---





## 👥 Meet the Team

<div align="center">

A collaborative project built through problem-solving, continuous learning, and teamwork.

| **Joumana Abaza** | **Jana Sherif** | **Nada Adly** | **sh9709035-png** |
|:---:|:---:|:---:|:---:|
| <img src="https://avatars.githubusercontent.com/u/278538071?s=96&v=4" width="90" alt="Joumana Abaza"/> | <img src="https://avatars.githubusercontent.com/u/316737567?s=96&v=4" width="90" alt="sh9709035-png"/> | <img src="https://avatars.githubusercontent.com/u/309929490?s=96&v=4" width="90" alt="Jana Sherif"/> | <img src="https://avatars.githubusercontent.com/u/263402827?s=96&v=4" width="90" alt="Nada Adly"/> |
| [@joumana183](https://github.com/joumana183) | [@janasherif-coder](https://github.com/janasherif-coder) | [@nadaadly32-web](https://github.com/nadaadly32-web) | [@sh9709035-png](https://github.com/sh9709035-png)

</div>

---


---


---

## 💡 Final Thoughts

> "Every project is an opportunity to learn, improve, and create."

Vole Machine Simulator represents more than an implementation of a simplified computer. It is an opportunity to explore the relationship between software and hardware, understand the logic behind instruction execution, and turn theoretical computer architecture concepts into a working interactive system.

**Built with curiosity, teamwork, and a passion for learning.**

---

<p align="center">
  Made with dedication, teamwork, and C++.
</p>
