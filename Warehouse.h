#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include "DataStructures.h"
#include <string>

// ============================================================================
// CET211 - Project 05: RoboWarehouse (Team T22)
// File: Warehouse.h
// Description: Warehouse state struct and required robot task management
//              operations (PICK/RESTOCK queueing, execution, inventory,
//              5-record result log, linear search, and bonus stack display).
// ============================================================================

struct WarehouseSystem {
    TaskQueue pendingQueue;               // FIFO queue of waiting tasks
    int inventory[NUM_PRODUCTS];          // Fixed 3-element array: [0]=A, [1]=B, [2]=C
    ResultLog recentResults;              // Fixed 5-record array result log
    SuccessStack successfulTasks;         // Bonus stack of successful task IDs
    int executedIds[MAX_TRACKED_IDS];     // Previously executed IDs to reject duplicates
    int executedIdCount;
};

// Lifecycle management
void initWarehouse(WarehouseSystem& sys);
void shutdownWarehouse(WarehouseSystem& sys);

// Validation helpers
int productToIndex(char product);
char indexToProduct(int index);
bool isValidTaskType(const std::string& type);
bool isIdInPendingQueue(const WarehouseSystem& sys, int taskId);
bool isIdAlreadyExecuted(const WarehouseSystem& sys, int taskId);
bool isDuplicateTaskId(const WarehouseSystem& sys, int taskId);

// Core required operations (matching official project guide suggestions)
bool addTask(WarehouseSystem& sys, int id, const std::string& type, char product, int quantity);
bool executeNext(WarehouseSystem& sys);
void showPending(const WarehouseSystem& sys);
void showStock(const WarehouseSystem& sys);
void showRecent(const WarehouseSystem& sys);
bool findTask(const WarehouseSystem& sys, int taskId);

// Official bonus operation
void showSuccessStack(const WarehouseSystem& sys);

// Full console dashboard overview of all four data structures
void showDashboard(const WarehouseSystem& sys);

#endif // WAREHOUSE_H

