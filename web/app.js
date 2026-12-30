
const TOTAL_MEMORY = 1024;

let wasmModule = null;

let blocks = [];
let nextId = 1;
let history = [];

// ----------------------------------
// Initialize the real C++ allocator
// ----------------------------------

async function initializeMemoryLab() {

    try {

        wasmModule = await createMemoryLabModule();

        wasmModule.initializeArena(TOTAL_MEMORY);

        resetDisplayState();

        showMessage("C++ WebAssembly allocator is ready.");

        updateUI();

    } catch (error) {

        console.error("WebAssembly initialization failed:", error);

        showMessage("Could not initialize the C++ allocator.", true);
    }
}


// ----------------------------------
// Frontend display state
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

    document.getElementById("history").innerHTML =
        '<p class="empty-state">No operations yet.</p>';
}


// ----------------------------------
// Allocate using actual C++ code
// ----------------------------------

function allocateMemory(size) {

    if (!wasmModule) {
        showMessage("Allocator is not ready yet.", true);
        return;
    }

    if (!Number.isInteger(size) || size <= 0) {
        showMessage("Enter a valid positive memory size.", true);
        return;
    }

    const strategy =
        document.getElementById("strategy").value;

    let offset = -1;

    if (strategy === "first") {
        offset = wasmModule.allocateFirstFit(size);
    }
    else if (strategy === "best") {
        offset = wasmModule.allocateBestFit(size);
    }
    else if (strategy === "worst") {
        offset = wasmModule.allocateWorstFit(size);
    }

    if (offset === -1) {

        showMessage("Allocation failed: no suitable block.", true);

        addHistory("Allocation failed", `${size} bytes`);

        return;
    }

    // C++ selected the actual offset.
    // JavaScript only records it for visualization.

    const index = blocks.findIndex(block =>
        block.isFree &&
        block.offset === offset &&
        block.size >= size
    );

    if (index === -1) {

        showMessage(
            "Display state does not match the C++ allocator.",
            true
        );

        console.error("Unexpected allocation offset:", offset);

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

    } else {

        blocks[index] = allocatedBlock;
    }

    showMessage(
        `C++ allocation #${allocatedBlock.id} successful at offset ${offset}.`
    );

    addHistory(
        `Allocated block #${allocatedBlock.id}`,
        `${size} bytes · ${strategy.toUpperCase()}`
    );

    updateUI();
}


// ----------------------------------
// Deallocate using actual C++ code
// ----------------------------------

function deallocateMemory(id) {

    if (!wasmModule) {
        showMessage("Allocator is not ready yet.", true);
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

    // Ask C++ to release the memory.
    const released = wasmModule.deallocateMemory(offset);

    if (!released) {
        showMessage("C++ allocator rejected the deallocation.", true);
        return;
    }

    // Update the visualization after C++ confirms success.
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

    showMessage(`C++ released allocation #${id}.`);

    addHistory(`Deallocated block #${id}`, "Memory released");

    updateUI();
}


// ----------------------------------
// Update dashboard
// ----------------------------------

function updateUI() {

    const allocated = blocks
        .filter(block => !block.isFree)
        .reduce((sum, block) => sum + block.size, 0);

    const free = TOTAL_MEMORY - allocated;

    document.getElementById("totalMemory").textContent =
        `${TOTAL_MEMORY} B`;

    document.getElementById("allocatedMemory").textContent =
        `${allocated} B`;

    document.getElementById("freeMemory").textContent =
        `${free} B`;

    document.getElementById("allocationCount").textContent =
        blocks.filter(block => !block.isFree).length;

    const container =
        document.getElementById("memoryBlocks");

    container.innerHTML = "";

    blocks.forEach(block => {

        const element = document.createElement("div");

        element.className = block.isFree
            ? "memory-block free"
            : "memory-block allocated";

        element.style.flex = block.size;

        const title = block.isFree
            ? "FREE"
            : `#${block.id}`;

        const titleElement = document.createElement("strong");
        titleElement.textContent = title;

        const sizeElement = document.createElement("span");
        sizeElement.textContent = `${block.size} B`;

        element.append(titleElement, sizeElement);

        container.appendChild(element);
    });
}


// ----------------------------------
// History
// ----------------------------------

function addHistory(action, details) {

    history.unshift({ action, details });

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
// Messages
// ----------------------------------

function showMessage(message, isError = false) {

    const element = document.getElementById("message");

    element.textContent = message;

    element.className = isError
        ? "message error"
        : "message";
}


// ----------------------------------
// Reset C++ and frontend state
// ----------------------------------

function resetMemory() {

    if (!wasmModule) {
        showMessage("Allocator is not ready yet.", true);
        return;
    }

    // Reinitialize the actual C++ allocator.
    wasmModule.initializeArena(TOTAL_MEMORY);

    resetDisplayState();

    showMessage("Memory arena has been reset.");

    updateUI();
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


// Start the application.
initializeMemoryLab();
