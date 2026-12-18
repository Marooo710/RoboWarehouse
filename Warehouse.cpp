#include "Warehouse.h"
#include "InputUtils.h"
#include <iostream>
#include <climits>
#include <cctype>

// ============================================================================
// CET211 - Project 05: RoboWarehouse (Team T22)
// File: Warehouse.cpp
// Description: Implementation of RoboWarehouse operations, validation rules,
//              stock protection, result logging, linear search, and bonus stack.
// ============================================================================

void initWarehouse(WarehouseSystem& sys) {
    initQueue(sys.pendingQueue);
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        sys.inventory[i] = 0;
    }
    initResultLog(sys.recentResults);
    initSuccessStack(sys.successfulTasks);
    sys.executedIdCount = 0;
}

void shutdownWarehouse(WarehouseSystem& sys) {
    clearQueue(sys.pendingQueue);
}

int productToIndex(char product) {
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(product)));
    if (upper == 'A') {
        return 0;
    }
    if (upper == 'B') {
        return 1;
    }
    if (upper == 'C') {
        return 2;
    }
    return -1;
}

char indexToProduct(int index) {
    if (index == 0) {
        return 'A';
    }
    if (index == 1) {
        return 'B';
    }
    if (index == 2) {
        return 'C';
    }
    return '?';
}

bool isValidTaskType(const std::string& type) {
    std::string normalized = toUpperString(trimString(type));
    return (normalized == "PICK" || normalized == "RESTOCK");
}

bool isIdInPendingQueue(const WarehouseSystem& sys, int taskId) {
    int dummyPos = -1;
    return findTaskNodeInQueue(sys.pendingQueue, taskId, dummyPos) != nullptr;
}

bool isIdAlreadyExecuted(const WarehouseSystem& sys, int taskId) {
    for (int i = 0; i < sys.executedIdCount; i++) {
        if (sys.executedIds[i] == taskId) {
            return true;
        }
    }
    return false;
}

bool isDuplicateTaskId(const WarehouseSystem& sys, int taskId) {
    return isIdInPendingQueue(sys, taskId) || isIdAlreadyExecuted(sys, taskId);
}

// 1. Add a PICK or RESTOCK task to the FIFO queue
bool addTask(WarehouseSystem& sys, int id, const std::string& rawType, char rawProduct, int quantity) {
    if (id <= 0) {
        std::cout << "[Error] Task ID must be a positive integer greater than 0.\n";
        return false;
    }

    if (isIdInPendingQueue(sys, id)) {
        std::cout << "[Error] Duplicate Task ID: Task #" << id
                  << " is already waiting in the pending queue.\n";
        return false;
    }

    if (isIdAlreadyExecuted(sys, id)) {
        std::cout << "[Error] Duplicate Task ID: Task #" << id
                  << " has already been executed.\n";
        return false;
    }

    std::string normalizedType = toUpperString(trimString(rawType));
    if (normalizedType != "PICK" && normalizedType != "RESTOCK") {
        std::cout << "[Error] Invalid task type '" << rawType
                  << "'. Task type must be PICK or RESTOCK.\n";
        return false;
    }

    int prodIndex = productToIndex(rawProduct);
    if (prodIndex == -1) {
        std::cout << "[Error] Invalid product '" << rawProduct
                  << "'. Product must be A, B, or C.\n";
        return false;
    }
    char normalizedProduct = indexToProduct(prodIndex);

    if (quantity <= 0) {
        std::cout << "[Error] Invalid quantity (" << quantity
                  << "). Quantity must be a positive integer greater than 0.\n";
        return false;
    }

    if (quantity > MAX_TASK_QUANTITY) {
        std::cout << "[Error] Quantity (" << quantity
                  << ") exceeds maximum allowed task quantity (" << MAX_TASK_QUANTITY << ").\n";
        return false;
    }

    if (isQueueFull(sys.pendingQueue)) {
        std::cout << "[Error] Pending task queue is at full capacity ("
                  << MAX_QUEUE_CAPACITY << " tasks). Execute tasks before adding more.\n";
        return false;
    }

    Task newTask;
    newTask.id = id;
    newTask.type = normalizedType;
    newTask.product = normalizedProduct;
    newTask.quantity = quantity;

    if (!enqueueTask(sys.pendingQueue, newTask)) {
        std::cout << "[Error] Could not enqueue task (memory or capacity limit reached).\n";
        return false;
    }

    std::cout << "[OK] Added Task #" << newTask.id << " [" << newTask.type
              << " | Product " << newTask.product
              << " | Qty: " << newTask.quantity << "] to pending queue.\n";
    return true;
}

// 2. Display pending tasks in FIFO order
void showPending(const WarehouseSystem& sys) {
    std::cout << "\n--- Pending Tasks in Queue (" << sys.pendingQueue.count
              << " / " << MAX_QUEUE_CAPACITY << ") ---\n";

    if (isQueueEmpty(sys.pendingQueue)) {
        std::cout << "The pending task queue is currently empty.\n";
        return;
    }

    const TaskNode* current = sys.pendingQueue.front;
    int position = 1;
    while (current != nullptr) {
        std::cout << "  " << position << ". Task ID: " << current->data.id
                  << " | Type: " << current->data.type
                  << " | Product: " << current->data.product
                  << " | Quantity: " << current->data.quantity;
        if (position == 1) {
            std::cout << "  <-- [NEXT TO EXECUTE]";
        }
        std::cout << "\n";

        current = current->next;
        position++;
    }
}

// 3. Execute the next task in FIFO order, updating stock and logs safely
bool executeNext(WarehouseSystem& sys) {
    if (isQueueEmpty(sys.pendingQueue)) {
        std::cout << "[Info] No pending tasks to execute. The task queue is empty.\n";
        return false;
    }

    Task task;
    if (!dequeueTask(sys.pendingQueue, task)) {
        std::cout << "[Info] No pending tasks to execute.\n";
        return false;
    }

    // Record ID as used so it cannot be duplicated after leaving the pending queue
    if (sys.executedIdCount < MAX_TRACKED_IDS) {
        sys.executedIds[sys.executedIdCount] = task.id;
        sys.executedIdCount++;
    }

    int prodIndex = productToIndex(task.product);
    if (prodIndex == -1) {
        recordResult(sys.recentResults, task.id, task.type, task.product, task.quantity, "FAILED");
        std::cout << "[Executed] Task #" << task.id << " -> FAILED (Invalid product).\n";
        return true;
    }

    if (task.type == "RESTOCK") {
        if (sys.inventory[prodIndex] > INT_MAX - task.quantity) {
            recordResult(sys.recentResults, task.id, task.type, task.product, task.quantity, "FAILED");
            std::cout << "[Executed] Task #" << task.id
                      << " (RESTOCK " << task.quantity << " of Product " << task.product
                      << ") -> FAILED (Stock overflow prevented; inventory unchanged at "
                      << sys.inventory[prodIndex] << ").\n";
        } else {
            sys.inventory[prodIndex] += task.quantity;
            recordResult(sys.recentResults, task.id, task.type, task.product, task.quantity, "SUCCESS");

            if (!pushSuccess(sys.successfulTasks, task.id)) {
                std::cout << "[Notice] Successful-task stack reached full capacity ("
                          << MAX_SUCCESS_STACK << "); new ID not pushed to stack.\n";
            }

            std::cout << "[Executed] Task #" << task.id
                      << " (RESTOCK " << task.quantity << " of Product " << task.product
                      << ") -> SUCCESS. Updated Product " << task.product
                      << " stock: " << sys.inventory[prodIndex] << "\n";
        }
    } else if (task.type == "PICK") {
        // Check stock at execution time; never allow negative inventory
        if (sys.inventory[prodIndex] >= task.quantity) {
            sys.inventory[prodIndex] -= task.quantity;
            recordResult(sys.recentResults, task.id, task.type, task.product, task.quantity, "SUCCESS");

            if (!pushSuccess(sys.successfulTasks, task.id)) {
                std::cout << "[Notice] Successful-task stack reached full capacity ("
                          << MAX_SUCCESS_STACK << "); new ID not pushed to stack.\n";
            }

            std::cout << "[Executed] Task #" << task.id
                      << " (PICK " << task.quantity << " of Product " << task.product
                      << ") -> SUCCESS. Updated Product " << task.product
                      << " stock: " << sys.inventory[prodIndex] << "\n";
        } else {
            // Insufficient stock: task is already dequeued, record FAILED, keep inventory unchanged
            recordResult(sys.recentResults, task.id, task.type, task.product, task.quantity, "FAILED");
            std::cout << "[Executed] Task #" << task.id
                      << " (PICK " << task.quantity << " of Product " << task.product
                      << ") -> FAILED (Insufficient stock: available "
                      << sys.inventory[prodIndex] << ", requested " << task.quantity
                      << "). Inventory unchanged.\n";
        }
    }

    return true;
}

// 4. Display inventory counts for A, B, and C
void showStock(const WarehouseSystem& sys) {
    std::cout << "\n--- Warehouse Inventory Stock ---\n";
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        std::cout << "  Product " << indexToProduct(i) << ": "
                  << sys.inventory[i] << " unit(s)\n";
    }
}

// 5. Show the last five executed task IDs and their SUCCESS/FAILED status
void showRecent(const WarehouseSystem& sys) {
    std::cout << "\n--- Last Five Executed Task Results ("
              << sys.recentResults.count << " / " << MAX_RECENT_RESULTS << ") ---\n";

    if (isResultLogEmpty(sys.recentResults)) {
        std::cout << "No tasks have been executed yet.\n";
        return;
    }

    for (int i = 0; i < sys.recentResults.count; i++) {
        const ResultRecord& rec = sys.recentResults.records[i];
        std::cout << "  " << (i + 1) << ". Task ID: " << rec.taskId
                  << " | Status: " << rec.status
                  << " | (" << rec.type << " " << rec.quantity
                  << " of Product " << rec.product << ")\n";
    }
}

// 6. Search the pending queue for a task ID (linear search)
bool findTask(const WarehouseSystem& sys, int taskId) {
    if (taskId <= 0) {
        std::cout << "[Error] Task ID must be a positive integer greater than 0.\n";
        return false;
    }

    int position = -1;
    const TaskNode* foundNode = findTaskNodeInQueue(sys.pendingQueue, taskId, position);

    if (foundNode == nullptr) {
        std::cout << "[Not Found] Task ID #" << taskId
                  << " was not found in the pending task queue.\n";
        return false;
    }

    std::cout << "[Found] Task ID: " << foundNode->data.id
              << " | Type: " << foundNode->data.type
              << " | Product: " << foundNode->data.product
              << " | Quantity: " << foundNode->data.quantity
              << " | Queue Position: " << position
              << " of " << sys.pendingQueue.count << "\n";
    return true;
}

// 7. Official Bonus: Display the stack of successful task IDs in LIFO order
void showSuccessStack(const WarehouseSystem& sys) {
    int size = getStackSize(sys.successfulTasks);
    std::cout << "\n--- Successful Task IDs Stack [Bonus - LIFO] ("
              << size << " / " << MAX_SUCCESS_STACK << ") ---\n";

    if (isStackEmpty(sys.successfulTasks)) {
        std::cout << "The successful task stack is currently empty.\n";
        return;
    }

    int mostRecentId = -1;
    if (peekSuccess(sys.successfulTasks, mostRecentId)) {
        std::cout << "Most recent successful Task ID (Top): #" << mostRecentId << "\n";
    }

    for (int i = sys.successfulTasks.top; i >= 0; i--) {
        std::cout << "  [" << i << "] Task ID: " << sys.successfulTasks.taskIds[i];
        if (i == sys.successfulTasks.top) {
            std::cout << "  <-- [TOP]";
        }
        if (i == 0) {
            std::cout << "  (Bottom)";
        }
        std::cout << "\n";
    }
}

// 8. Unified Console Dashboard displaying all four data structures at a glance
void showDashboard(const WarehouseSystem& sys) {
    std::cout << "\n+==============================================================+\n";
    std::cout << "|         ROBOWAREHOUSE LIVE SYSTEM DASHBOARD (TEAM T22)       |\n";
    std::cout << "+==============================================================+\n";

    std::cout << "| [INVENTORY ARRAY]  A: " << sys.inventory[0]
              << " unit(s)  |  B: " << sys.inventory[1]
              << " unit(s)  |  C: " << sys.inventory[2] << " unit(s)\n";

    std::cout << "| [PENDING QUEUE]    " << sys.pendingQueue.count
              << " / " << MAX_QUEUE_CAPACITY << " task(s)";
    if (!isQueueEmpty(sys.pendingQueue)) {
        const Task& frontTask = sys.pendingQueue.front->data;
        std::cout << "  |  Next (Front): #" << frontTask.id
                  << " (" << frontTask.type << " " << frontTask.quantity
                  << " of " << frontTask.product << ")";
    } else {
        std::cout << "  |  Next (Front): none (empty)";
    }
    std::cout << "\n";

    int topSuccessId = -1;
    std::cout << "| [SUCCESS STACK]    " << getStackSize(sys.successfulTasks)
              << " / " << MAX_SUCCESS_STACK << " ID(s)    |  Top (LIFO): ";
    if (peekSuccess(sys.successfulTasks, topSuccessId)) {
        std::cout << "#" << topSuccessId;
    } else {
        std::cout << "none (top = -1)";
    }
    std::cout << "\n";
    std::cout << "+--------------------------------------------------------------+\n";

    showStock(sys);
    showPending(sys);
    showRecent(sys);
    showSuccessStack(sys);
    std::cout << "+==============================================================+\n";
}

