(function () {
  "use strict";

  const MAX_QUEUE = 25;
  const MAX_RESULTS = 5;
  const MAX_STACK = 50;

  const state = {
    queue: [],
    stock: { A: 0, B: 0, C: 0 },
    results: [],
    successStack: [],
    usedIds: [],
    selectedType: "RESTOCK",
    selectedProd: "A",
    foundId: null
  };

  function nextFreeId() {
    let id = 101;
    const used = new Set([...state.queue.map((t) => t.id), ...state.usedIds]);
    while (used.has(id)) id++;
    return id;
  }

  function notify(msg, kind) {
    const el = document.getElementById("alert-box");
    el.textContent = msg;
    el.className = "alert " + (kind === "err" ? "err" : kind === "ok" ? "ok" : "");
  }

  function addTask(id, type, product, quantity) {
    state.foundId = null;

    if (!Number.isInteger(id) || id <= 0) {
      notify("Please enter a positive Task ID (for example: 101).", "err");
      return false;
    }
    if (state.queue.some((t) => t.id === id)) {
      notify(`Task #${id} is already waiting in the queue.`, "err");
      return false;
    }
    if (state.usedIds.includes(id)) {
      notify(`Task #${id} was already executed earlier. Use a new Task ID.`, "err");
      return false;
    }
    if (!Number.isInteger(quantity) || quantity <= 0 || quantity > 1000000) {
      notify("Quantity must be a positive number greater than 0.", "err");
      return false;
    }
    if (state.queue.length >= MAX_QUEUE) {
      notify(`Queue is full (${MAX_QUEUE} tasks). Run some tasks first.`, "err");
      return false;
    }

    state.queue.push({ id, type, product, quantity });
    document.getElementById("task-id").value = nextFreeId();
    notify(
      `Added Task #${id}: ${type === "RESTOCK" ? "Restock" : "Pick"} ${quantity} units of Product ${product}.`,
      "ok"
    );
    render();
    return true;
  }

  function runNext() {
    state.foundId = null;

    if (state.queue.length === 0) {
      notify("No waiting tasks to run. Add a task first!", "err");
      return;
    }

    const task = state.queue.shift();
    state.usedIds.push(task.id);

    let status = "SUCCESS";
    if (task.type === "RESTOCK") {
      state.stock[task.product] += task.quantity;
      notify(
        `Task #${task.id} Succeeded: Added ${task.quantity} units to Product ${task.product} (Stock: ${state.stock[task.product]}).`,
        "ok"
      );
    } else if (state.stock[task.product] >= task.quantity) {
      state.stock[task.product] -= task.quantity;
      notify(
        `Task #${task.id} Succeeded: Picked ${task.quantity} units of Product ${task.product} (Remaining: ${state.stock[task.product]}).`,
        "ok"
      );
    } else {
      status = "FAILED";
      notify(
        `Task #${task.id} Failed: Needed ${task.quantity} of Product ${task.product}, only ${state.stock[task.product]} available. Stock unchanged.`,
        "err"
      );
    }

    const rec = { ...task, status };
    if (state.results.length < MAX_RESULTS) {
      state.results.push(rec);
    } else {
      state.results.shift();
      state.results.push(rec);
    }

    if (status === "SUCCESS" && state.successStack.length < MAX_STACK) {
      state.successStack.push(task.id);
    }

    render();
  }

  function searchQueue() {
    const id = Number(document.getElementById("search-id").value);
    if (!Number.isInteger(id) || id <= 0) {
      notify("Enter a positive Task ID to search.", "err");
      return;
    }
    document.getElementById("btn-clear-search").classList.remove("hidden");
    const pos = state.queue.findIndex((t) => t.id === id);
    if (pos === -1) {
      state.foundId = null;
      notify(`Task #${id} was not found in the waiting queue.`, "err");
    } else {
      state.foundId = id;
      notify(`Found Task #${id} at position ${pos + 1} in the waiting queue.`, "ok");
    }
    render();
  }

  function render() {
    document.getElementById("stock-A").textContent = state.stock.A;
    document.getElementById("stock-B").textContent = state.stock.B;
    document.getElementById("stock-C").textContent = state.stock.C;

    document.querySelectorAll("[data-type]").forEach((b) => {
      b.classList.toggle("active", b.dataset.type === state.selectedType);
    });
    document.querySelectorAll("[data-prod]").forEach((b) => {
      b.classList.toggle("active", b.dataset.prod === state.selectedProd);
    });

    document.getElementById("queue-count").textContent = `${state.queue.length} waiting`;
    const qEl = document.getElementById("queue-list");
    if (state.queue.length === 0) {
      qEl.innerHTML = `<div class="empty">No waiting tasks. Add a task on the left!</div>`;
    } else {
      qEl.innerHTML = state.queue
        .map(
          (t, i) => `
          <div class="item ${state.foundId === t.id ? "highlight" : ""}">
            <span><strong>${i + 1}. Task #${t.id}</strong> · ${t.type === "RESTOCK" ? "Restock (+)" : "Pick (−)"} ${t.quantity} of Product ${t.product}</span>
            ${i === 0 ? '<span class="pill">Next</span>' : ""}
          </div>`
        )
        .join("");
    }

    document.getElementById("results-count").textContent = `${state.results.length} / 5`;
    const rEl = document.getElementById("results-list");
    if (state.results.length === 0) {
      rEl.innerHTML = `<div class="empty">No tasks executed yet.</div>`;
    } else {
      rEl.innerHTML = [...state.results]
        .reverse()
        .map(
          (r) => `
          <div class="item">
            <span><strong>Task #${r.id}</strong> · ${r.type === "RESTOCK" ? "Restock (+)" : "Pick (−)"} ${r.quantity} of Product ${r.product}</span>
            <span class="${r.status === "SUCCESS" ? "status-ok" : "status-err"}">${r.status}</span>
          </div>`
        )
        .join("");
    }

    document.getElementById("stack-count").textContent = `${state.successStack.length} task(s)`;
    const sEl = document.getElementById("stack-list");
    if (state.successStack.length === 0) {
      sEl.innerHTML = `<div class="empty">Empty — successful Task IDs appear here.</div>`;
    } else {
      const rows = [];
      for (let i = state.successStack.length - 1; i >= 0; i--) {
        rows.push(`
          <div class="item ${i === state.successStack.length - 1 ? "highlight" : ""}">
            <strong>Task #${state.successStack[i]}</strong>
            <span>${i === state.successStack.length - 1 ? "Newest (Top)" : ""}</span>
          </div>`);
      }
      sEl.innerHTML = rows.join("");
    }
  }

  document.addEventListener("DOMContentLoaded", () => {
    document.querySelectorAll("[data-type]").forEach((b) =>
      b.addEventListener("click", () => {
        state.selectedType = b.dataset.type;
        render();
      })
    );
    document.querySelectorAll("[data-prod]").forEach((b) =>
      b.addEventListener("click", () => {
        state.selectedProd = b.dataset.prod;
        render();
      })
    );

    document.getElementById("task-form").addEventListener("submit", (e) => {
      e.preventDefault();
      addTask(
        Number(document.getElementById("task-id").value),
        state.selectedType,
        state.selectedProd,
        Number(document.getElementById("task-qty").value)
      );
    });

    document.getElementById("btn-execute").addEventListener("click", runNext);
    document.getElementById("btn-search").addEventListener("click", searchQueue);
    document.getElementById("btn-clear-search").addEventListener("click", () => {
      state.foundId = null;
      document.getElementById("search-id").value = "";
      document.getElementById("btn-clear-search").classList.add("hidden");
      render();
    });

    document.getElementById("btn-demo").addEventListener("click", () => {
      state.queue = [];
      state.stock = { A: 0, B: 0, C: 0 };
      state.results = [];
      state.successStack = [];
      state.usedIds = [];
      addTask(101, "RESTOCK", "A", 25);
      addTask(102, "PICK", "A", 10);
      addTask(103, "PICK", "A", 50);
      addTask(104, "RESTOCK", "B", 15);
      notify('Loaded 4 demo tasks! Click "▶ Run Next Task in Queue" to execute them one by one.', "ok");
    });

    document.getElementById("btn-reset").addEventListener("click", () => {
      state.queue = [];
      state.stock = { A: 0, B: 0, C: 0 };
      state.results = [];
      state.successStack = [];
      state.usedIds = [];
      state.foundId = null;
      document.getElementById("task-id").value = 101;
      notify("Reset complete.", "");
      render();
    });

    document.getElementById("btn-theme").addEventListener("click", () => {
      const root = document.documentElement;
      root.setAttribute("data-theme", root.getAttribute("data-theme") === "dark" ? "light" : "dark");
    });

    render();
  });
})();
