#include "../Warehouse.h"
#include "../InputUtils.h"
#include <iostream>
#include <cassert>

// ============================================================================
// Automated Functional Verification for Project 05: RoboWarehouse (Team T22)
// Tests all mandatory requirements, edge cases (Section 2.4 & Page 9),
// pointer consistency, memory cleanup, and the official bonus stack.
// ============================================================================

void testEmptyStatesAndSafeOperations() {
    WarehouseSystem sys;
    initWarehouse(sys);

    assert(isQueueEmpty(sys.pendingQueue));
    assert(sys.pendingQueue.front == nullptr);
    assert(sys.pendingQueue.rear == nullptr);
    assert(sys.pendingQueue.count == 0);
    assert(sys.inventory[0] == 0 && sys.inventory[1] == 0 && sys.inventory[2] == 0);
    assert(isResultLogEmpty(sys.recentResults));
    assert(isStackEmpty(sys.successfulTasks));

    // Executing when queue is empty: safe, no crash, no log/stack entries
    assert(!executeNext(sys));
    assert(sys.recentResults.count == 0);
    assert(isStackEmpty(sys.successfulTasks));

    // Searching when queue is empty: not found, data unchanged
    assert(!findTask(sys, 101));
    assert(sys.pendingQueue.count == 0);

    // Popping/peeking empty bonus stack safely
    int dummy = -1;
    assert(!peekSuccess(sys.successfulTasks, dummy));
    assert(!popSuccess(sys.successfulTasks, dummy));

    shutdownWarehouse(sys);
}

void testValidationAndDuplicateRejection() {
    WarehouseSystem sys;
    initWarehouse(sys);

    // Invalid IDs, task types, products, quantities
    assert(!addTask(sys, 0, "RESTOCK", 'A', 10));
    assert(!addTask(sys, -5, "RESTOCK", 'A', 10));
    assert(!addTask(sys, 1, "MOVE", 'A', 10));
    assert(!addTask(sys, 1, "", 'A', 10));
    assert(!addTask(sys, 1, "RESTOCK", 'D', 10));
    assert(!addTask(sys, 1, "RESTOCK", 'A', 0));
    assert(!addTask(sys, 1, "RESTOCK", 'A', -3));
    assert(sys.pendingQueue.count == 0);

    // Valid task insertion (case-insensitive normalization)
    assert(addTask(sys, 101, "restock", 'a', 15));
    assert(sys.pendingQueue.count == 1);

    // Duplicate ID while still pending -> rejected
    assert(!addTask(sys, 101, "PICK", 'B', 5));
    assert(sys.pendingQueue.count == 1);

    // Execute task 101, then attempt to reuse ID 101 -> still rejected
    assert(executeNext(sys));
    assert(sys.pendingQueue.count == 0);
    assert(sys.pendingQueue.front == nullptr && sys.pendingQueue.rear == nullptr);
    assert(!addTask(sys, 101, "RESTOCK", 'B', 5));

    shutdownWarehouse(sys);
}

void testOfficialDemoScenarioAndBonusStack() {
    WarehouseSystem sys;
    initWarehouse(sys);

    // 1. Queue a RESTOCK and a PICK for Product A
    assert(addTask(sys, 10, "RESTOCK", 'A', 20));
    assert(addTask(sys, 20, "PICK", 'A', 7));

    // Linear search for existing and missing IDs without mutating queue
    assert(findTask(sys, 10));
    assert(findTask(sys, 20));
    assert(!findTask(sys, 999));
    assert(sys.pendingQueue.count == 2);

    // 2. Execute valid RESTOCK and PICK in strict FIFO order
    assert(executeNext(sys)); // Executes Task 10: A = 20
    assert(sys.inventory[0] == 20);
    assert(executeNext(sys)); // Executes Task 20: A = 13
    assert(sys.inventory[0] == 13);

    // Verify bonus stack has 10 then 20 (20 on TOP)
    int topId = 0;
    assert(getStackSize(sys.successfulTasks) == 2);
    assert(peekSuccess(sys.successfulTasks, topId) && topId == 20);

    // 3. Queue an oversized PICK, execute it, verify FAILED and unchanged inventory
    assert(addTask(sys, 30, "PICK", 'A', 50));
    assert(executeNext(sys));
    assert(sys.inventory[0] == 13); // Unchanged, never negative!
    assert(sys.recentResults.count == 3);
    assert(sys.recentResults.records[2].taskId == 30);
    assert(sys.recentResults.records[2].status == "FAILED");

    // Failed task 30 must NOT be pushed onto the bonus stack of successful IDs
    assert(getStackSize(sys.successfulTasks) == 2);
    assert(peekSuccess(sys.successfulTasks, topId) && topId == 20);

    shutdownWarehouse(sys);
}

void testFiveRecordRollingLogAndCapacities() {
    WarehouseSystem sys;
    initWarehouse(sys);

    // Execute 7 tasks and verify result log retains the exact last 5 (IDs 3..7)
    for (int id = 1; id <= 7; id++) {
        assert(addTask(sys, id, "RESTOCK", 'B', 2));
        assert(executeNext(sys));
    }
    assert(sys.inventory[1] == 14);
    assert(sys.recentResults.count == 5);
    assert(sys.recentResults.records[0].taskId == 3);
    assert(sys.recentResults.records[4].taskId == 7);
    assert(getStackSize(sys.successfulTasks) == 7);

    // Fill pending queue to MAX_QUEUE_CAPACITY and verify overflow rejection
    for (int i = 0; i < MAX_QUEUE_CAPACITY; i++) {
        assert(addTask(sys, 100 + i, "RESTOCK", 'C', 1));
    }
    assert(isQueueFull(sys.pendingQueue));
    assert(!addTask(sys, 999, "RESTOCK", 'C', 1)); // Full capacity -> no overflow

    // Leave items in queue intentionally to verify shutdownWarehouse frees all nodes cleanly
    shutdownWarehouse(sys);
    assert(isQueueEmpty(sys.pendingQueue));
    assert(sys.pendingQueue.front == nullptr && sys.pendingQueue.rear == nullptr);
}

void testInputParsers() {
    int val = -1;
    assert(parsePositiveInt("  42 ", val) && val == 42);
    assert(!parsePositiveInt("0", val));
    assert(!parsePositiveInt("-10", val));
    assert(!parsePositiveInt("12abc", val));
    assert(!parsePositiveInt("", val));
    assert(!parsePositiveInt("999999999999999", val));

    char prod = '\0';
    assert(parseProductChar(" b ", prod) && prod == 'B');
    assert(!parseProductChar("AB", prod));
    assert(!parseProductChar("D", prod));
    assert(!parseProductChar("", prod));
}

int main() {
    testEmptyStatesAndSafeOperations();
    testValidationAndDuplicateRejection();
    testOfficialDemoScenarioAndBonusStack();
    testFiveRecordRollingLogAndCapacities();
    testInputParsers();

    std::cout << "\n============================================\n";
    std::cout << "ALL AUTOMATED VERIFICATION TESTS PASSED!\n";
    std::cout << "============================================\n";
    return 0;
}
