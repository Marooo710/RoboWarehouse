#include "Warehouse.h"
#include "InputUtils.h"
#include <iostream>
#include <string>

// ============================================================================
// CET211 - Data Structures and Algorithms (Fall 2026)
// Project 05: RoboWarehouse - Robot Task Manager (Team T22)
// File: main.cpp
// Description: Repeating numbered console menu driving RoboWarehouse.
// ============================================================================

void printMenu(const WarehouseSystem& sys) {
    std::cout << "\n============================================================\n";
    std::cout << "      ROBOWAREHOUSE - ROBOT TASK MANAGER (TEAM T22)\n";
    std::cout << "  Stock [A: " << sys.inventory[0]
              << " | B: " << sys.inventory[1]
              << " | C: " << sys.inventory[2]
              << "]   |   Waiting Tasks: " << sys.pendingQueue.count << "\n";
    std::cout << "============================================================\n";
    std::cout << "  1. Add a PICK or RESTOCK task to the queue\n";
    std::cout << "  2. Display pending tasks\n";
    std::cout << "  3. Execute the next task in FIFO order\n";
    std::cout << "  4. Display inventory counts for A, B, and C\n";
    std::cout << "  5. Show the last five executed task results\n";
    std::cout << "  6. Search the pending queue for a task ID\n";
    std::cout << "  7. Show successful task IDs stack (Bonus)\n";
    std::cout << "  8. Show full warehouse dashboard overview\n";
    std::cout << "  0. Exit\n";
    std::cout << "------------------------------------------------------------\n";
    std::cout << "Enter your choice (0-8): ";
}

// Returns false only if standard input reaches EOF so main can exit cleanly.
bool handleAddTaskMenu(WarehouseSystem& sys) {
    if (isQueueFull(sys.pendingQueue)) {
        std::cout << "[Error] Pending task queue is at full capacity ("
                  << MAX_QUEUE_CAPACITY << " tasks). Execute tasks before adding more.\n";
        return true;
    }

    std::string line;
    int taskId = 0;
    char product = '\0';
    int quantity = 0;

    std::cout << "Enter Task ID (positive integer): ";
    if (!readLineSafe(line)) {
        return false;
    }
    if (!parsePositiveInt(line, taskId)) {
        std::cout << "[Error] Invalid Task ID '" << trimString(line)
                  << "'. Task ID must be a positive integer greater than 0.\n";
        return true;
    }
    if (isIdInPendingQueue(sys, taskId)) {
        std::cout << "[Error] Duplicate Task ID: Task #" << taskId
                  << " is already waiting in the pending queue.\n";
        return true;
    }
    if (isIdAlreadyExecuted(sys, taskId)) {
        std::cout << "[Error] Duplicate Task ID: Task #" << taskId
                  << " has already been executed.\n";
        return true;
    }

    std::cout << "Enter Task Type (PICK or RESTOCK): ";
    if (!readLineSafe(line)) {
        return false;
    }
    std::string taskType = toUpperString(trimString(line));
    if (!isValidTaskType(taskType)) {
        std::cout << "[Error] Invalid task type '" << trimString(line)
                  << "'. Task type must be PICK or RESTOCK.\n";
        return true;
    }

    std::cout << "Enter Product (A, B, or C): ";
    if (!readLineSafe(line)) {
        return false;
    }
    if (!parseProductChar(line, product)) {
        std::cout << "[Error] Invalid product '" << trimString(line)
                  << "'. Product must be A, B, or C.\n";
        return true;
    }

    std::cout << "Enter Quantity (positive integer): ";
    if (!readLineSafe(line)) {
        return false;
    }
    if (!parsePositiveInt(line, quantity)) {
        std::cout << "[Error] Invalid quantity '" << trimString(line)
                  << "'. Quantity must be a positive integer greater than 0.\n";
        return true;
    }

    addTask(sys, taskId, taskType, product, quantity);
    return true;
}

// Returns false only if standard input reaches EOF.
bool handleSearchTaskMenu(const WarehouseSystem& sys) {
    std::string line;
    int taskId = 0;

    std::cout << "Enter Task ID to search (positive integer): ";
    if (!readLineSafe(line)) {
        return false;
    }
    if (!parsePositiveInt(line, taskId)) {
        std::cout << "[Error] Invalid Task ID '" << trimString(line)
                  << "'. Task ID must be a positive integer greater than 0.\n";
        return true;
    }

    findTask(sys, taskId);
    return true;
}

int main() {
    WarehouseSystem warehouse;
    initWarehouse(warehouse);

    std::cout << "Welcome to RoboWarehouse - Robot Task Manager (CET211 | Team T22)\n";
    std::cout << "Initial stock for Products A, B, and C is set to 0.\n";

    bool running = true;
    while (running) {
        printMenu(warehouse);

        std::string choiceLine;
        if (!readLineSafe(choiceLine)) {
            std::cout << "\n[Info] End of input detected.\n";
            break;
        }

        int choice = -1;
        if (!parseNonNegativeInt(choiceLine, choice)) {
            std::cout << "[Error] Unsupported command '" << trimString(choiceLine)
                      << "'. Please enter a valid option from 0 to 8.\n";
            continue;
        }

        switch (choice) {
            case 1:
                if (!handleAddTaskMenu(warehouse)) {
                    std::cout << "\n[Info] End of input detected.\n";
                    running = false;
                }
                break;

            case 2:
                showPending(warehouse);
                break;

            case 3:
                executeNext(warehouse);
                break;

            case 4:
                showStock(warehouse);
                break;

            case 5:
                showRecent(warehouse);
                break;

            case 6:
                if (!handleSearchTaskMenu(warehouse)) {
                    std::cout << "\n[Info] End of input detected.\n";
                    running = false;
                }
                break;

            case 7:
                showSuccessStack(warehouse);
                break;

            case 8:
                showDashboard(warehouse);
                break;

            case 0:
                running = false;
                break;

            default:
                std::cout << "[Error] Unsupported command '" << choice
                          << "'. Please enter a valid option from 0 to 8.\n";
                break;
        }
    }

    shutdownWarehouse(warehouse);
    std::cout << "Pending queue memory freed. Exiting RoboWarehouse. Goodbye!\n";
    return 0;
}
