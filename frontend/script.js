
const compileBtn = document.getElementById("compileBtn");
const codeEditor = document.getElementById("codeEditor");
const language = document.getElementById("language");
const resultContent = document.getElementById("resultContent");

const tabs = document.querySelectorAll(".tab");
const phases = document.querySelectorAll(".phase");

// File buttons
const saveBtn = document.getElementById("saveBtn");
const openBtn = document.getElementById("openBtn");
const fileInput = document.getElementById("fileInput");
const clearBtn = document.getElementById("clearBtn");

let compilationOutput = "";
let compilationErrors = "";
let compilationSuccess = null;
let executionOutput = "";
let executionErrors = "";
let executionSuccess = false;
let activeTab = "tokens";

// Get the correct file extension
function getFileExtension() {
    const selectedLanguage = language.value.toLowerCase();

    if (selectedLanguage === "cpp" || selectedLanguage === "c++") {
        return "cpp";
    }

    if (selectedLanguage === "java") {
        return "java";
    }

    return "c";
}

// SAVE CODE
if (saveBtn) {
    saveBtn.addEventListener("click", function () {

        const code = codeEditor.value;

        if (!code.trim()) {
            alert("There is no code to save!");
            return;
        }

        const extension = getFileExtension();

        const defaultName = extension === "java"
            ? "Main.java"
            : `program.${extension}`;

        const fileName = prompt("Enter file name:", defaultName);

        if (!fileName || !fileName.trim()) return;

        let finalName = fileName.trim();

        if (!finalName.toLowerCase().endsWith("." + extension)) {
            finalName += "." + extension;
        }

        const blob = new Blob(
            [code],
            { type: "text/plain;charset=utf-8" }
        );

        const url = URL.createObjectURL(blob);

        const downloadLink = document.createElement("a");
        downloadLink.href = url;
        downloadLink.download = finalName;

        document.body.appendChild(downloadLink);
        downloadLink.click();
        document.body.removeChild(downloadLink);

        setTimeout(() => URL.revokeObjectURL(url), 1000);
    });
}

// OPEN CODE FILE
if (openBtn && fileInput) {

    openBtn.addEventListener("click", function () {
        fileInput.click();
    });

    fileInput.addEventListener("change", function () {

        const file = fileInput.files[0];

        if (!file) return;

        const extension = file.name.split(".").pop().toLowerCase();

        const allowedExtensions = ["c", "cpp", "java"];

        if (!allowedExtensions.includes(extension)) {
            alert("Please select a .c, .cpp, or .java file.");
            fileInput.value = "";
            return;
        }

        const reader = new FileReader();

        reader.onload = function (event) {

            codeEditor.value = event.target.result;

            if (extension === "c") {
                language.value = "c";
            } else if (extension === "cpp") {
                language.value = "cpp";
            } else if (extension === "java") {
                language.value = "java";
            }

            compilationOutput = "";
            compilationErrors = "";
            compilationSuccess = null;

            showTab("tokens");

            resultContent.innerHTML =
                "<p>File loaded. Click Compile Code to test it.</p>";

            fileInput.value = "";
        };

        reader.onerror = function () {
            alert("Could not read this file.");
        };

        reader.readAsText(file);
    });
}

// CLEAR CODE
if (clearBtn) {

    clearBtn.addEventListener("click", function () {

        if (
            !codeEditor.value.trim() &&
            !compilationOutput &&
            !compilationErrors
        ) {
            return;
        }

        const confirmClear = confirm(
            "Are you sure you want to clear your code and compilation results?"
        );

        if (!confirmClear) return;

        codeEditor.value = "";

        compilationOutput = "";
        compilationErrors = "";
        compilationSuccess = null;

        showTab("tokens");

        resultContent.innerHTML =
            "<p>Write your code and click Compile Code to see the results.</p>";

        codeEditor.focus();
    });
}

// ESCAPE HTML
function escapeHTML(text) {
    return String(text).replace(/[&<>"']/g, character => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#039;"
    })[character]);
}

// SHOW TAB
function showTab(tabName) {
    activeTab = tabName;

    tabs.forEach(tab => {
        tab.classList.toggle("active", tab.dataset.tab === tabName);
    });

    displayResults();
}

// EXTRACT SECTION
function extractSection(startMarker, endMarker) {
    const start = compilationOutput.indexOf(startMarker);

    if (start === -1) return null;

    const contentStart = start + startMarker.length;

    const end = endMarker
        ? compilationOutput.indexOf(endMarker, contentStart)
        : -1;

    return compilationOutput.substring(
        contentStart,
        end === -1 ? compilationOutput.length : end
    ).trim();
}

// EXTRACT PHASE
function extractPhase(phaseNumber, nextPhaseNumber) {
    const startMarker = `[PHASE ${phaseNumber}]`;

    const endMarker = nextPhaseNumber
        ? `[PHASE ${nextPhaseNumber}]`
        : "COMPILATION SUCCESSFUL!";

    return extractSection(startMarker, endMarker);
}

// DISPLAY RESULTS
function displayResults() {

    if (!compilationOutput && !compilationErrors) {
        resultContent.innerHTML =
            "<p>Compile your code to see the results here.</p>";
        return;
    }

    let displayedText = "";

    switch (activeTab) {

        case "tokens":
            displayedText = compilationOutput
                .split("\n")
                .filter(line => line.includes("[TOKEN]"))
                .join("\n") || "No tokens found.";
            break;

        case "syntax": {
            const syntaxSuccess = compilationOutput.includes(
                "Syntax analysis successful!"
            );

            const syntaxErrors = (
                compilationOutput + "\n" + compilationErrors
            )
                .split("\n")
                .filter(line => /Syntax Error|syntax error/i.test(line))
                .join("\n");

            if (syntaxSuccess) {
                displayedText = "Syntax analysis successful!";
            } else if (syntaxErrors) {
                displayedText =
                    "Syntax analysis failed.\n\n" + syntaxErrors;
            } else {
                displayedText =
                    "Syntax analysis output is not available.";
            }

            break;
        }

        case "ast":
            displayedText = extractPhase(3, 4) ||
                "AST output is not available.";
            break;

        case "symbol": {
            displayedText = extractPhase(4, 5) ||
                "Symbol table output is not available.";

            // Remove the extra heading from the browser display.
            // Keep the actual table heading printed by symbol_table.c.
            displayedText = displayedText.replace(
                /^\s*SYMBOL TABLE\s*(?:\r?\n)+/i,
                ""
            );

            break;
        }

        case "semantic":
            displayedText = extractPhase(5, 6) ||
                "Semantic analysis output is not available.";
            break;

        case "tac":
            displayedText = extractPhase(6, null) ||
                "TAC output is not available.";

            if (displayedText.includes("===== THREE ADDRESS CODE =====")) {
                displayedText = displayedText.substring(
                    displayedText.indexOf("===== THREE ADDRESS CODE =====")
                );
            }

            break;

        case "output":
            if (compilationSuccess === true) {
                displayedText = "Compilation successful! All six compiler phases passed.\n\n";
                if (executionSuccess) {
                    displayedText += "Program Output:\n" + executionOutput;
                } else {
                    displayedText += "Program execution could not complete.\n" + (executionErrors || "No execution details were returned.");
                }
            } else {

                displayedText = "Compilation failed.\n\n";

                if (compilationErrors.trim()) {
                    displayedText +=
                        compilationErrors.trim() + "\n\n";
                }

                const errorLines = compilationOutput
                    .split("\n")
                    .filter(line =>
                        /error|stopped|failed|Total Semantic Errors/i.test(line)
                    )
                    .join("\n");

                if (errorLines) {
                    displayedText += errorLines;
                }

                if (!compilationErrors.trim() && !errorLines) {
                    displayedText +=
                        "No additional error details were returned.";
                }
            }

            break;

        default:
            displayedText = "Select a result tab.";
    }

    resultContent.innerHTML = `
        <pre class="compiler-output">${escapeHTML(displayedText)}</pre>
    `;
}

// RESULT TABS
tabs.forEach(tab => {
    tab.addEventListener("click", function () {
        showTab(this.dataset.tab);
    });
});

// COMPILER PHASE CARDS
phases.forEach(phase => {

    phase.addEventListener("click", function () {

        const phaseName = phase.querySelector("h3")?.textContent.trim();

        const matchingTab = {
            "Lexical Analysis": "tokens",
            "Syntax Analysis": "syntax",
            "AST Generation": "ast",
            "Symbol Table": "symbol",
            "Semantic Analysis": "semantic",
            "TAC Generation": "tac"
        };

        showTab(matchingTab[phaseName] || "output");
    });
});

// COMPILE BUTTON
compileBtn.addEventListener("click", async function () {

    const code = codeEditor.value;
    const selectedLanguage = language.value;

    if (!code.trim()) {
        resultContent.innerHTML =
            "<p>Please write some code first.</p>";
        return;
    }

    compileBtn.disabled = true;
    compileBtn.textContent = "Compiling...";

    compilationOutput = "";
    compilationErrors = "";
    compilationSuccess = null;
    executionOutput = "";
    executionErrors = "";
    executionSuccess = false;

    resultContent.innerHTML =
        "<p>Compiling your code...</p>";

    try {

        const response = await fetch("/compile", {
            method: "POST",

            headers: {
                "Content-Type": "application/json"
            },

            body: JSON.stringify({
                code: code,
                language: selectedLanguage
            })
        });

        const data = await response.json();

        compilationOutput = data.output || "";
        compilationErrors = data.errors || "";
        compilationSuccess = data.success;
        executionOutput = data.run_output || "";
        executionErrors = data.run_errors || "";
        executionSuccess = data.executed === true;

        if (data.message) {
            compilationErrors = data.message;
        }

        if (!response.ok && !compilationErrors) {
            compilationErrors = "The compiler request failed.";
        }

        showTab(compilationOutput ? "tokens" : "output");

    } catch (error) {

        compilationErrors =
            "Could not connect to the backend.\n" + error.message;

        compilationSuccess = false;

        showTab("output");

    } finally {

        compileBtn.disabled = false;
        compileBtn.textContent = "Compile Code";
    }
});
