
const TOTAL_MEMORY = 1024;

let blocks = [
    {
        offset: 0,
        size: TOTAL_MEMORY,
        isFree: true,
        id: null
    }
];

let nextId = 1;
let history = [];

// ----------------------------------
// Allocation strategy
// ----------------------------------

function findBlock(size, strategy) {

    let selectedIndex = -1;

    for (let i = 0; i < blocks.length; i++) {

        const block = blocks[i];

        if (!block.isFree || block.size < size) {
            continue;
        }

        if (strategy === "first") {
            return i;
        }

        if (selectedIndex === -1) {
            selectedIndex = i;
            continue;
        }

        if (
            strategy === "best" &&
            block.size < blocks[selectedIndex].size
        ) {
            selectedIndex = i;
        }

        if (
            strategy === "worst" &&
            block.size > blocks[selectedIndex].size
        ) {
            selectedIndex = i;
        }
    }

    return selectedIndex;
}


// ----------------------------------
// Allocate memory
// ----------------------------------

function allocateMemory(size) {

    const strategy =
        document.getElementById("strategy").value;

    if (!Number.isInteger(size) || size <= 0) {
        showMessage("Enter a valid positive memory size.", true);
        return;
    }

    const index = findBlock(size, strategy);

    if (index === -1) {
        showMessage("Allocation failed: no suitable block.", true);
        addHistory("Allocation failed", `${size} bytes`);
        return;
    }

    const block = blocks[index];

    const allocatedBlock = {
        offset: block.offset,
        size: size,
        isFree: false,
        id: nextId++
    };

    const remainingSize = block.size - size;

    if (remainingSize > 0) {

        const freeBlock = {
            offset: block.offset + size,
            size: remainingSize,
            isFree: true,
            id: null
        };

        blocks.splice(index, 1, allocatedBlock, freeBlock);

    } else {

        blocks[index] = allocatedBlock;
    }

    showMessage(
        `Allocation #${allocatedBlock.id} successful: ${size} bytes.`
    );

    addHistory(
        `Allocated block #${allocatedBlock.id}`,
        `${size} bytes · ${strategy.toUpperCase()}`
    );

    updateUI();
}


// ----------------------------------
// Deallocate memory
// ----------------------------------

function deallocateMemory(id) {

    const index = blocks.findIndex(
        block => !block.isFree && block.id === id
    );

    if (index === -1) {
        showMessage("Allocation ID not found.", true);
        return;
    }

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

    addHistory(`Deallocated block #${id}`, "Memory released");

    updateUI();
}


// ----------------------------------
// Update memory visualization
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

        element.innerHTML = `
            <strong>${title}</strong>
            <span>${block.size} B</span>
        `;

        container.appendChild(element);
    });
}


// ----------------------------------
// History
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
// Reset
// ----------------------------------

function resetMemory() {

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


// Initial render
updateUI();
