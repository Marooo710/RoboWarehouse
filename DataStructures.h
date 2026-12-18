#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <string>

// ============================================================================
// CET211 - Data Structures and Algorithms (Fall 2026)
// Project 05: RoboWarehouse - Robot Task Manager (Team T22)
// File: DataStructures.h
// Description: Manual definitions of Task, Linked FIFO Queue, Fixed 5-Record
//              Array Result Log, and Bonus Fixed-Array Stack (no STL containers).
// ============================================================================

const int NUM_PRODUCTS = 3;          // Products A, B, and C
const int MAX_QUEUE_CAPACITY = 25;   // Maximum pending tasks allowed in queue
const int MAX_RECENT_RESULTS = 5;    // Fixed 5-record result log per specification
const int MAX_SUCCESS_STACK = 50;    // Fixed-capacity bonus stack of successful IDs
const int MAX_TRACKED_IDS = 500;     // Tracks executed IDs to prevent ID reuse
const int MAX_TASK_QUANTITY = 1000000;

// Represents one warehouse robot task (PICK or RESTOCK)
struct Task {
    int id;
    std::string type; // "PICK" or "RESTOCK"
    char product;     // 'A', 'B', or 'C'
    int quantity;     // Positive integer (> 0)
};

// Singly linked node used inside the FIFO TaskQueue
struct TaskNode {
    Task data;
    TaskNode* next;
};

// Manually implemented linked FIFO queue for pending tasks
struct TaskQueue {
    TaskNode* front;
    TaskNode* rear;
    int count;
};

// Represents one execution outcome in the 5-record result log
struct ResultRecord {
    int taskId;
    std::string type;
    char product;
    int quantity;
    std::string status; // "SUCCESS" or "FAILED"
};

// Fixed five-record array-based result log
struct ResultLog {
    ResultRecord records[MAX_RECENT_RESULTS];
    int count;
};

// Official bonus: fixed-capacity array-based LIFO stack of successful task IDs
struct SuccessStack {
    int taskIds[MAX_SUCCESS_STACK];
    int top; // -1 when empty
};

// --- FIFO Task Queue Operations ---
void initQueue(TaskQueue& queue);
bool isQueueEmpty(const TaskQueue& queue);
bool isQueueFull(const TaskQueue& queue);
bool enqueueTask(TaskQueue& queue, const Task& task);
bool dequeueTask(TaskQueue& queue, Task& removedTask);
const TaskNode* findTaskNodeInQueue(const TaskQueue& queue, int taskId, int& outPosition);
void clearQueue(TaskQueue& queue);

// --- Five-Record Result Log Operations ---
void initResultLog(ResultLog& log);
bool isResultLogEmpty(const ResultLog& log);
void recordResult(ResultLog& log, int taskId, const std::string& type,
                  char product, int quantity, const std::string& status);

// --- Bonus Successful Task IDs Stack Operations ---
void initSuccessStack(SuccessStack& stack);
bool isStackEmpty(const SuccessStack& stack);
bool isStackFull(const SuccessStack& stack);
int getStackSize(const SuccessStack& stack);
bool pushSuccess(SuccessStack& stack, int taskId);
bool popSuccess(SuccessStack& stack, int& poppedTaskId);
bool peekSuccess(const SuccessStack& stack, int& topTaskId);

#endif // DATA_STRUCTURES_H
