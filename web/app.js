
const TOTAL_MEMORY = 1024;

let wasmModule = null;

let blocks = [];
let nextId = 1;
let history = [];

// ----------------------------------
// Initialize WebAssembly allocator
// ----------------------------------

async function initializeMemoryLab() {
    const status = document.getElementById("allocatorStatus");

    try {
        status.textContent = "Initializing allocator...";

        wasmModule = await createMemoryLabModule();

        wasmModule.initializeArena(TOTAL_MEMORY);

        resetDisplayState();

        showMessage("C++ WebAssembly allocator is ready.");

        updateUI();

        // Enable controls after successful initialization.
        document.getElementById("allocateButton").disabled = false;
        document.getElementById("deallocateButton").disabled = false;
        document.getElementById("resetButton").disabled = false;
        document.getElementById("strategy").disabled = false;

        status.textContent = "C++ Allocator Ready";

    } catch (error) {
        console.error("WebAssembly initialization failed:", error);

        status.textContent = "Initialization Failed";

        showMessage(
            "Could not initialize the C++ allocator. Check the console.",
            true
        );
    }
}


// ----------------------------------
// Reset frontend display state
// ----------------------------------

function resetDisplayState() {
    blocks = [
        {
            offset: 0,
            size: TOTAL_MEMORY,
            isFree: true,
            id: null
        }
    ];

    nextId = 1;
    history = [];

    const historyContainer = document.getElementById("history");

    historyContainer.innerHTML =
        '<p class="empty-state">No operations yet.</p>';
}


// ----------------------------------
// Allocate memory using C++
// ----------------------------------

function allocateMemory(size) {
    if (!wasmModule) {
        showMessage("Allocator is not ready yet.", true);
        return;
    }

    if (!Number.isSafeInteger(size) || size <= 0) {
        showMessage("Enter a valid positive memory size.", true);
        return;
    }

    const strategy = document.getElementById("strategy").value;

    let offset = -1;

    try {
        if (strategy === "first") {
            offset = wasmModule.allocateFirstFit(size);
        }
        else if (strategy === "best") {
            offset = wasmModule.allocateBestFit(size);
        }
        else if (strategy === "worst") {
            offset = wasmModule.allocateWorstFit(size);
        }
        else {
            showMessage("Invalid allocation strategy.", true);
            return;
        }

    } catch (error) {
        console.error("Allocation error:", error);
        showMessage("C++ allocation operation failed.", true);
        return;
    }

    if (offset === -1) {
        showMessage("Allocation failed: no suitable free block.", true);

        addHistory("Allocation failed", `${size} bytes`);

        return;
    }

    // Find the corresponding free block in the display state.
    const index = blocks.findIndex(block =>
        block.isFree &&
        block.offset === offset &&
        block.size >= size
    );

    if (index === -1) {
        console.error("Unexpected C++ allocation offset:", offset);

        showMessage(
            "Frontend and C++ allocator states are inconsistent.",
            true
        );

        return;
    }

    const block = blocks[index];

    const allocatedBlock = {
        offset: offset,
        size: size,
        isFree: false,
        id: nextId++
    };

    const remainingSize = block.size - size;

    if (remainingSize > 0) {
        const freeBlock = {
            offset: offset + size,
            size: remainingSize,
            isFree: true,
            id: null
        };

        blocks.splice(index, 1, allocatedBlock, freeBlock);
    }
    else {
        blocks[index] = allocatedBlock;
    }

    showMessage(
        `Allocation #${allocatedBlock.id} successful at offset ${offset}.`
    );

    addHistory(
        `Allocated block #${allocatedBlock.id}`,
        `${size} bytes | ${strategy.toUpperCase()}`
    );

    updateUI();
}


// ----------------------------------
// Deallocate memory using C++
// ----------------------------------

function deallocateMemory(id) {
    if (!wasmModule) {
        showMessage("Allocator is not ready yet.", true);
        return;
    }

    if (!Number.isSafeInteger(id) || id <= 0) {
        showMessage("Enter a valid allocation ID.", true);
        return;
    }

    const index = blocks.findIndex(
        block => !block.isFree && block.id === id
    );

    if (index === -1) {
        showMessage("Allocation ID not found.", true);
        return;
    }

    const offset = blocks[index].offset;

    let released = false;

    try {
        released = wasmModule.deallocateMemory(offset);

    } catch (error) {
        console.error("Deallocation error:", error);
        showMessage("C++ deallocation operation failed.", true);
        return;
    }

    if (!released) {
        showMessage("C++ allocator rejected the deallocation.", true);
        return;
    }

    // Update frontend state only after C++ confirms success.
    blocks[index].isFree = true;
    blocks[index].id = null;

    // Merge with next free block.
    if (
        index + 1 < blocks.length &&
        blocks[index + 1].isFree
    ) {
        blocks[index].size += blocks[index + 1].size;

        blocks.splice(index + 1, 1);
    }

    // Merge with previous free block.
    if (index > 0 && blocks[index - 1].isFree) {
        blocks[index - 1].size += blocks[index].size;

        blocks.splice(index, 1);
    }

    showMessage(`Allocation #${id} released successfully.`);

    addHistory(
        `Deallocated block #${id}`,
        "Memory released and coalesced"
    );

    updateUI();
}


// ----------------------------------
// Update dashboard and analytics
// ----------------------------------

function updateUI() {
    const allocatedBlocks = blocks.filter(
        block => !block.isFree
    );

    const freeBlocks = blocks.filter(
        block => block.isFree
    );

    const allocated = allocatedBlocks.reduce(
        (sum, block) => sum + block.size,
        0
    );

    const free = freeBlocks.reduce(
        (sum, block) => sum + block.size,
        0
    );

    const largestFree = freeBlocks.length > 0
        ? Math.max(...freeBlocks.map(block => block.size))
        : 0;

    // External fragmentation percentage.
    const fragmentation = free > 0
        ? (1 - largestFree / free) * 100
        : 0;

    const utilization = (allocated / TOTAL_MEMORY) * 100;

    // Statistics.
    document.getElementById("totalMemory").textContent =
        `${TOTAL_MEMORY} B`;

    document.getElementById("allocatedMemory").textContent =
        `${allocated} B`;

    document.getElementById("freeMemory").textContent =
        `${free} B`;

    document.getElementById("allocationCount").textContent =
        allocatedBlocks.length;

    document.getElementById("largestFreeBlock").textContent =
        `${largestFree} B`;

    document.getElementById("fragmentation").textContent =
        `${fragmentation.toFixed(2)}%`;

    // Utilization indicator.
    document.getElementById("utilizationValue").textContent =
        `${utilization.toFixed(2)}%`;

    document.getElementById("utilizationBar").style.width =
        `${utilization}%`;

    // Render memory layout.
    const container = document.getElementById("memoryBlocks");

    container.innerHTML = "";

    blocks.forEach(block => {
        const element = document.createElement("div");

        element.className = block.isFree
            ? "memory-block free"
            : "memory-block allocated";

        element.style.flex = `${block.size} 1 0`;

        const titleElement = document.createElement("strong");

        titleElement.textContent = block.isFree
            ? "FREE"
            : `#${block.id}`;

        const sizeElement = document.createElement("span");

        sizeElement.textContent = `${block.size} B`;

        element.append(titleElement, sizeElement);

        container.appendChild(element);
    });
}


// ----------------------------------
// Allocation history
// ----------------------------------

function addHistory(action, details) {
    history.unshift({
        action,
        details
    });

    const container = document.getElementById("history");

    container.innerHTML = "";

    history.forEach(item => {
        const element = document.createElement("div");

        element.className = "history-item";

        const actionText = document.createElement("span");
        actionText.textContent = item.action;

        const detailsText = document.createElement("span");
        detailsText.textContent = item.details;

        element.append(actionText, detailsText);

        container.appendChild(element);
    });
}


// ----------------------------------
// Display status messages
// ----------------------------------

function showMessage(message, isError = false) {
    const element = document.getElementById("message");

    element.textContent = message;

    element.className = isError
        ? "message error"
        : "message";
}


// ----------------------------------
// Reset C++ allocator and dashboard
// ----------------------------------

function resetMemory() {
    if (!wasmModule) {
        showMessage("Allocator is not ready yet.", true);
        return;
    }

    try {
        // Reset the actual C++ allocator.
        wasmModule.initializeArena(TOTAL_MEMORY);

        // Reset frontend representation.
        resetDisplayState();

        showMessage("Memory arena reset successfully.");

        updateUI();

    } catch (error) {
        console.error("Reset failed:", error);
        showMessage("Could not reset the memory arena.", true);
    }
}


// ----------------------------------
// Event listeners
// ----------------------------------

document.getElementById("allocateButton")
    .addEventListener("click", () => {
        const size = Number(
            document.getElementById("allocationSize").value
        );

        allocateMemory(size);
    });


document.getElementById("deallocateButton")
    .addEventListener("click", () => {
        const id = Number(
            document.getElementById("allocationId").value
        );

        deallocateMemory(id);
    });


document.getElementById("resetButton")
    .addEventListener("click", resetMemory);


// ----------------------------------
// Initial application state
// ----------------------------------

document.getElementById("allocateButton").disabled = true;
document.getElementById("deallocateButton").disabled = true;
document.getElementById("resetButton").disabled = true;
document.getElementById("strategy").disabled = true;

initializeMemoryLab();
