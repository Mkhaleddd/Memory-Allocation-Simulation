# Memory Management Simulation (First-Fit)

A GUI-based simulation tool developed in **C++** using the **Qt Framework** to visualize memory allocation and deallocation. This project simulates how an Operating System manages memory segments using the **First-Fit** strategy while navigating challenges like external fragmentation.

## 🚀 Key Features

*   **First-Fit Allocation Strategy**: Scans memory from the lowest address and allocates segments into the first available hole that fits.
*   **Atomic Process Allocation**: Implements a strict "All-or-Nothing" rule. If any individual segment of a process (Code, Data, or Stack) fails to find a hole, the entire process is rejected and not added to memory.
*   **Dynamic Deallocation**: Users can remove processes by name, which instantly merges freed space back into the available memory pool.
*   **Real-Time Visualization**: A custom-drawn memory bar shows the exact placement of:
    *   **Allocated Segments** (e.g., P2 Code, P4 Data).
    *   **Free Holes** (Available space).
    *   **Old Processes** (Pre-existing occupied memory blocks).
*   **Segment Tracking**: A detailed table providing the **Base Address**, **Size**, and **Status** for every segment in the simulation.

## 🛠 Technical Specifications

*   **Language**: C++17
*   **Framework**: Qt 6.x / Qt Creator

## 📂 Project Structure

*   `MainWindow.cpp/h`: Manages the GUI, button click events (`onAllocateClicked`, `onDeallocateClicked`), and coordinates memory map updates.
*   `MemoryManager.cpp`: Contains the core logic for finding holes and validating process placement based on First-Fit.
*   `SegmentTable`: Data structure storing process metadata and memory addresses.

## 📝 Simulation Scenario

1.  **Initialization**: Set up memory holes at various addresses.
2.  **Allocation**: Attempt to add processes P1, P2, and P3. If a process like P3 fails a segment check, it is entirely skipped.
3.  **Deallocation**: Remove P1 to create new available gaps at its previous addresses.
4.  **Re-Allocation**: Add P4. The system checks the first available hole for each segment sequentially.

---

**Developed by:** Mariam Khaled  
**Faculty of Engineering, Ain Shams University**
