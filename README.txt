===============================================================================
Elsewedy University of Technology (SUTech) - Polytechnic of Egypt
Computer Science Technology Department
CET211 - Data Structures and Algorithms (Fall 2026)
Project 05: RoboWarehouse - Robot Task Manager
Team ID: T22
===============================================================================

1. TEAM MEMBERS (TEAM T22)
-------------------------------------------------------------------------------
  1. Marwan Mohamed Ibrahim        | Student ID: [Enter ID 1]
  2. [Team Member 2 Full Name]     | Student ID: [Enter ID 2]
  3. [Team Member 3 Full Name]     | Student ID: [Enter ID 3]
  4. [Team Member 4 Full Name]     | Student ID: [Enter ID 4]
  5. [Team Member 5 Full Name]     | Student ID: [Enter ID 5]

  (Note: Update bracketed names/IDs above before uploading to the course LMS.)


2. SOURCE FILES OVERVIEW
-------------------------------------------------------------------------------
  - DataStructures.h / DataStructures.cpp
      Manually implemented structs and operations (no STL containers):
        * Task, TaskNode, and TaskQueue (Singly Linked FIFO Queue)
        * ResultRecord and ResultLog (Fixed 5-element array result log)
        * SuccessStack (Official Bonus: Fixed-capacity LIFO array stack)
  - Warehouse.h / Warehouse.cpp
      WarehouseSystem state (including fixed 3-element int inventory[3] for
      Products A, B, and C) and required operations: addTask, showPending,
      executeNext, showStock, showRecent, findTask, showSuccessStack, and
      showDashboard.
  - InputUtils.h / InputUtils.cpp
      Line-based console input validation (std::getline) preventing stream
      crashes, partial reads, non-numeric crashes, and integer overflow.
  - main.cpp
      Interactive repeating numbered console menu and clean memory shutdown.


3. HOW TO COMPILE AND RUN
-------------------------------------------------------------------------------
  Option A - Standard g++ Compiler (Linux / macOS / Windows MinGW):
    Compile:
      g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp DataStructures.cpp Warehouse.cpp InputUtils.cpp -o robowarehouse

    Run (Linux / macOS):
      ./robowarehouse

    Run (Windows Command Prompt / PowerShell):
      robowarehouse.exe

  Option B - Using Makefile (Linux / macOS):
      make
      ./robowarehouse

  Option C - Code::Blocks / Visual Studio / CLion:
      Create a C++17 Console Application project, add main.cpp,
      DataStructures.cpp, Warehouse.cpp, InputUtils.cpp (and the three .h
      header files), then click Build and Run.


4. MENU COMMANDS
-------------------------------------------------------------------------------
  1. Add a PICK or RESTOCK task to the queue
       Prompts for unique positive Task ID, Task Type (PICK or RESTOCK),
       Product (A, B, or C), and positive Quantity (> 0), then enqueues at
       the rear of the FIFO queue.
  2. Display pending tasks
       Prints all waiting tasks in strict FIFO order from front to rear.
  3. Execute the next task in FIFO order
       Dequeues the front task. RESTOCK adds to product stock. PICK checks
       stock at execution time: if sufficient, subtracts quantity and records
       SUCCESS; if insufficient, leaves stock unchanged (never negative) and
       records FAILED. Successful task IDs are also pushed to the Bonus Stack.
  4. Display inventory counts for A, B, and C
       Displays current stock levels stored in int inventory[3].
  5. Show the last five executed task results
       Displays up to the 5 most recent executed task IDs and SUCCESS/FAILED.
  6. Search the pending queue for a task ID
       Performs a non-destructive linear search on the pending FIFO queue.
  7. Show successful task IDs stack (Bonus)
       Displays successful task IDs in LIFO order from TOP to Bottom.
  8. Show full warehouse dashboard overview
       Displays a combined summary of inventory, queue, results, and stack.
  0. Exit
       Frees all remaining dynamically allocated queue nodes and exits cleanly.


5. SAMPLE RUN
-------------------------------------------------------------------------------
Welcome to RoboWarehouse - Robot Task Manager (CET211 | Team T22)
Initial stock for Products A, B, and C is set to 0.

============================================================
      ROBOWAREHOUSE - ROBOT TASK MANAGER (TEAM T22)
  Stock [A: 0 | B: 0 | C: 0]   |   Waiting Tasks: 0
============================================================
  1. Add a PICK or RESTOCK task to the queue
  2. Display pending tasks
  3. Execute the next task in FIFO order
  4. Display inventory counts for A, B, and C
  5. Show the last five executed task results
  6. Search the pending queue for a task ID
  7. Show successful task IDs stack (Bonus)
  8. Show full warehouse dashboard overview
  0. Exit
------------------------------------------------------------
Enter your choice (0-8): 1
Enter Task ID (positive integer): 101
Enter Task Type (PICK or RESTOCK): RESTOCK
Enter Product (A, B, or C): A
Enter Quantity (positive integer): 25
[OK] Added Task #101 [RESTOCK | Product A | Qty: 25] to pending queue.

Enter your choice (0-8): 1
Enter Task ID (positive integer): 102
Enter Task Type (PICK or RESTOCK): PICK
Enter Product (A, B, or C): A
Enter Quantity (positive integer): 10
[OK] Added Task #102 [PICK | Product A | Qty: 10] to pending queue.

Enter your choice (0-8): 1
Enter Task ID (positive integer): 101
[Error] Duplicate Task ID: Task #101 is already waiting in the pending queue.

Enter your choice (0-8): 2

--- Pending Tasks in Queue (2 / 25) ---
  1. Task ID: 101 | Type: RESTOCK | Product: A | Quantity: 25  <-- [NEXT TO EXECUTE]
  2. Task ID: 102 | Type: PICK | Product: A | Quantity: 10

Enter your choice (0-8): 6
Enter Task ID to search (positive integer): 102
[Found] Task ID: 102 | Type: PICK | Product: A | Quantity: 10 | Queue Position: 2 of 2

Enter your choice (0-8): 3
[Executed] Task #101 (RESTOCK 25 of Product A) -> SUCCESS. Updated Product A stock: 25

Enter your choice (0-8): 3
[Executed] Task #102 (PICK 10 of Product A) -> SUCCESS. Updated Product A stock: 15

Enter your choice (0-8): 1
Enter Task ID (positive integer): 103
Enter Task Type (PICK or RESTOCK): PICK
Enter Product (A, B, or C): A
Enter Quantity (positive integer): 40
[OK] Added Task #103 [PICK | Product A | Qty: 40] to pending queue.

Enter your choice (0-8): 3
[Executed] Task #103 (PICK 40 of Product A) -> FAILED (Insufficient stock: available 15, requested 40). Inventory unchanged.

Enter your choice (0-8): 4

--- Warehouse Inventory Stock ---
  Product A: 15 unit(s)
  Product B: 0 unit(s)
  Product C: 0 unit(s)

Enter your choice (0-8): 5

--- Last Five Executed Task Results (3 / 5) ---
  1. Task ID: 101 | Status: SUCCESS | (RESTOCK 25 of Product A)
  2. Task ID: 102 | Status: SUCCESS | (PICK 10 of Product A)
  3. Task ID: 103 | Status: FAILED | (PICK 40 of Product A)

Enter your choice (0-8): 7

--- Successful Task IDs Stack [Bonus - LIFO] (2 / 50) ---
Most recent successful Task ID (Top): #102
  [1] Task ID: 102  <-- [TOP]
  [0] Task ID: 101  (Bottom)

Enter your choice (0-8): 3
[Info] No pending tasks to execute. The task queue is empty.

Enter your choice (0-8): 0
Pending queue memory freed. Exiting RoboWarehouse. Goodbye!
===============================================================================
