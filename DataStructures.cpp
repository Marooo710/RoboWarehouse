#include "DataStructures.h"
#include <new>

// ============================================================================
// CET211 - Project 05: RoboWarehouse (Team T22)
// File: DataStructures.cpp
// Description: Implementation of manual FIFO queue, 5-record array result log,
//              and bonus array stack of successful task IDs.
// ============================================================================

// ----------------------------------------------------------------------------
// 1. Linked FIFO Task Queue
// ----------------------------------------------------------------------------

void initQueue(TaskQueue& queue) {
    queue.front = nullptr;
    queue.rear = nullptr;
    queue.count = 0;
}

bool isQueueEmpty(const TaskQueue& queue) {
    return queue.front == nullptr;
}

bool isQueueFull(const TaskQueue& queue) {
    return queue.count >= MAX_QUEUE_CAPACITY;
}

bool enqueueTask(TaskQueue& queue, const Task& task) {
    if (isQueueFull(queue)) {
        return false;
    }

    TaskNode* newNode = new (std::nothrow) TaskNode;
    if (newNode == nullptr) {
        return false;
    }

    newNode->data = task;
    newNode->next = nullptr;

    if (isQueueEmpty(queue)) {
        queue.front = newNode;
        queue.rear = newNode;
    } else {
        queue.rear->next = newNode;
        queue.rear = newNode;
    }

    queue.count++;
    return true;
}

bool dequeueTask(TaskQueue& queue, Task& removedTask) {
    if (isQueueEmpty(queue)) {
        return false;
    }

    TaskNode* temp = queue.front;
    removedTask = temp->data;
    queue.front = queue.front->next;

    // Keep rear pointer consistent when the last remaining node is removed
    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }

    delete temp;
    queue.count--;
    return true;
}

// Linear search through the pending queue without altering any nodes or pointers
const TaskNode* findTaskNodeInQueue(const TaskQueue& queue, int taskId, int& outPosition) {
    const TaskNode* current = queue.front;
    int position = 1;

    while (current != nullptr) {
        if (current->data.id == taskId) {
            outPosition = position;
            return current;
        }
        current = current->next;
        position++;
    }

    outPosition = -1;
    return nullptr;
}

// Frees all dynamically allocated queue nodes on program exit
void clearQueue(TaskQueue& queue) {
    while (queue.front != nullptr) {
        TaskNode* temp = queue.front;
        queue.front = queue.front->next;
        delete temp;
    }
    queue.rear = nullptr;
    queue.count = 0;
}

// ----------------------------------------------------------------------------
// 2. Five-Record Array-Based Result Log
// ----------------------------------------------------------------------------

void initResultLog(ResultLog& log) {
    log.count = 0;
}

bool isResultLogEmpty(const ResultLog& log) {
    return log.count == 0;
}

// Appends a result; if all 5 slots are full, shifts left to keep the last 5 results
void recordResult(ResultLog& log, int taskId, const std::string& type,
                  char product, int quantity, const std::string& status) {
    ResultRecord entry;
    entry.taskId = taskId;
    entry.type = type;
    entry.product = product;
    entry.quantity = quantity;
    entry.status = status;

    if (log.count < MAX_RECENT_RESULTS) {
        log.records[log.count] = entry;
        log.count++;
    } else {
        for (int i = 0; i < MAX_RECENT_RESULTS - 1; i++) {
            log.records[i] = log.records[i + 1];
        }
        log.records[MAX_RECENT_RESULTS - 1] = entry;
    }
}

// ----------------------------------------------------------------------------
// 3. Official Bonus: Fixed-Capacity Array Stack of Successful Task IDs
// ----------------------------------------------------------------------------

void initSuccessStack(SuccessStack& stack) {
    stack.top = -1;
}

bool isStackEmpty(const SuccessStack& stack) {
    return stack.top == -1;
}

bool isStackFull(const SuccessStack& stack) {
    return stack.top >= MAX_SUCCESS_STACK - 1;
}

int getStackSize(const SuccessStack& stack) {
    return stack.top + 1;
}

bool pushSuccess(SuccessStack& stack, int taskId) {
    if (isStackFull(stack)) {
        return false;
    }
    stack.top++;
    stack.taskIds[stack.top] = taskId;
    return true;
}

bool popSuccess(SuccessStack& stack, int& poppedTaskId) {
    if (isStackEmpty(stack)) {
        return false;
    }
    poppedTaskId = stack.taskIds[stack.top];
    stack.top--;
    return true;
}

bool peekSuccess(const SuccessStack& stack, int& topTaskId) {
    if (isStackEmpty(stack)) {
        return false;
    }
    topTaskId = stack.taskIds[stack.top];
    return true;
}
