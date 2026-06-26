// =============================================
// localStorage Key
// All books are stored under this key as a
// JSON string in the browser's localStorage.
// =============================================
const STORAGE_KEY = "library_books";

// Tracks which book is being edited (null = add mode)
let editingId = null;

// =============================================
// localStorage Helpers
// These replace what a backend API would do.
// =============================================

// Read all books from localStorage and return as an array
function getBooks() {
    // localStorage.getItem() returns null if nothing is stored yet
    const data = localStorage.getItem(STORAGE_KEY);
    // If data exists, parse the JSON string back to an array; otherwise return empty array
    return data ? JSON.parse(data) : [];
}

// Save the full books array back to localStorage
function saveBooks(books) {
    // JSON.stringify() converts the JS array to a string for storage
    localStorage.setItem(STORAGE_KEY, JSON.stringify(books));
}

// =============================================
// $(document).ready()
// jQuery waits for the full page to load before
// running any of our code.
// =============================================
$(document).ready(function () {

    // Render the table as soon as the page opens
    renderTable(getBooks());

    // ---- Form Submit: Add or Update ----
    // jQuery's .on("submit") listens for the form being submitted
    $("#book-form").on("submit", function (e) {
        e.preventDefault(); // Prevent the browser from reloading the page

        // .val().trim() reads the input value and removes extra whitespace
        const bookId   = $("#bookId").val().trim();
        const title    = $("#title").val().trim();
        const author   = $("#author").val().trim();
        const category = $("#category").val().trim();

        // Validation: all fields must be filled
        if (!bookId || !title || !author || !category) {
            showMessage("form-message", "All fields are required.", "error");
            return; // Stop here — don't save anything
        }

        if (editingId) {
            updateBook(editingId, { title, author, category });
        } else {
            addBook({ bookId, title, author, category });
        }
    });

    // ---- Search Button ----
    $("#search-btn").on("click", function () {
        searchBooks();
    });

    // ---- Clear Search ----
    $("#clear-btn").on("click", function () {
        $("#search-input").val(""); // .val("") clears the input
        renderTable(getBooks());   // Show all books again
    });

    // ---- Cancel Edit ----
    $("#cancel-btn").on("click", function () {
        clearForm();
    });

    // ---- Press Enter in search box ----
    $("#search-input").on("keydown", function (e) {
        if (e.key === "Enter") searchBooks();
    });

});

// =============================================
// Add a New Book
// =============================================
function addBook(book) {
    const books = getBooks(); // Load existing books from localStorage

    // Check for duplicate Book ID
    // $.grep() is jQuery's filter function — returns matching items from an array
    const duplicate = $.grep(books, function (b) {
        return b.bookId === book.bookId;
    });

    if (duplicate.length > 0) {
        showMessage("form-message", 'Book ID "' + book.bookId + '" already exists.', "error");
        return;
    }

    // No duplicate — add the new book to the array
    books.push(book);
    saveBooks(books); // Persist to localStorage

    showMessage("form-message", 'Book "' + book.title + '" added successfully!', "success");
    clearForm();
    renderTable(books);
}

// =============================================
// Start Edit — fill the form with a book's data
// =============================================
function startEdit(bookId) {
    const books = getBooks();

    // $.grep() filters the array to find the book with this ID
    const match = $.grep(books, function (b) {
        return b.bookId === bookId;
    });

    if (match.length === 0) return; // Shouldn't happen, but just in case

    const book = match[0]; // $.grep returns an array, so take the first result
    editingId = bookId;

    // Populate the form fields using jQuery's .val(value)
    $("#bookId").val(book.bookId);
    $("#title").val(book.title);
    $("#author").val(book.author);
    $("#category").val(book.category);

    // Disable Book ID — primary key shouldn't change during an edit
    $("#bookId").prop("disabled", true);

    // Switch the form UI into "Edit" mode
    $("#form-title").text("Edit Book");       // .text() updates the visible text
    $("#submit-btn").text("Update Book");
    $("#cancel-btn").show();                  // .show() removes display:none

    // Smoothly scroll up to the form
    $("html, body").animate({ scrollTop: $("#form-section").offset().top }, 300);
}

// =============================================
// Update an Existing Book
// =============================================
function updateBook(id, updatedFields) {
    let books = getBooks();

    // $.map() loops through the array and returns a new modified array
    books = $.map(books, function (b) {
        if (b.bookId === id) {
            // Spread the old book object and overwrite with new values
            return $.extend({}, b, updatedFields);
        }
        return b; // Leave all other books unchanged
    });

    saveBooks(books);

    showMessage("form-message", 'Book updated successfully!', "success");
    clearForm();
    renderTable(books);
}

// =============================================
// Delete a Book
// =============================================
function deleteBook(bookId) {
    if (!confirm('Are you sure you want to delete book "' + bookId + '"?')) return;

    let books = getBooks();

    // $.grep() with the condition inverted — keep everything EXCEPT the deleted book
    books = $.grep(books, function (b) {
        return b.bookId !== bookId;
    });

    saveBooks(books);

    showMessage("table-message", 'Book "' + bookId + '" deleted.', "success");
    renderTable(books);
}

// =============================================
// Search Books by Title
// =============================================
function searchBooks() {
    const keyword = $("#search-input").val().trim().toLowerCase();

    if (!keyword) {
        renderTable(getBooks()); // Empty search = show all
        return;
    }

    const books = getBooks();

    // $.grep() filters books where the title contains the keyword
    const results = $.grep(books, function (b) {
        return b.title.toLowerCase().indexOf(keyword) !== -1;
        // .indexOf() returns -1 if the substring is NOT found
    });

    renderTable(results);
}

// =============================================
// Render Books Array into the HTML Table
// =============================================
function renderTable(books) {
    // .empty() removes all child elements from the table body
    $("#books-tbody").empty();

    if (books.length === 0) {
        $("#no-books-msg").show();
        return;
    }

    $("#no-books-msg").hide();

    // $.each() is jQuery's loop — iterates over the books array
    $.each(books, function (index, book) {

        // $("<tr>") creates a new <tr> DOM element using jQuery
        const row = $("<tr>");

        // .append() adds child elements inside a parent jQuery element
        // .text() safely sets text content (prevents XSS — no HTML injection)
        row.append($("<td>").text(book.bookId));
        row.append($("<td>").text(book.title));
        row.append($("<td>").text(book.author));
        row.append($("<td>").text(book.category));

        // Build the Actions cell
        const actions = $("<td>").addClass("actions-cell");

        // Create Edit button and bind a click handler with .on("click")
        const editBtn = $("<button>")
            .addClass("edit-btn")
            .text("Edit")
            .on("click", function () {
                // We use a closure here — book.bookId is captured from the $.each loop
                startEdit(book.bookId);
            });

        // Create Delete button
        const deleteBtn = $("<button>")
            .addClass("delete-btn")
            .text("Delete")
            .on("click", function () {
                deleteBook(book.bookId);
            });

        actions.append(editBtn).append(deleteBtn);
        row.append(actions);

        // Add the completed row to the table body
        $("#books-tbody").append(row);
    });
}

// =============================================
// Clear Form and Reset to Add Mode
// =============================================
function clearForm() {
    $("#book-form").trigger("reset"); // Clears all input fields
    editingId = null;

    $("#bookId").prop("disabled", false); // Re-enable Book ID field
    $("#form-title").text("Register New Book");
    $("#submit-btn").text("Add Book");
    $("#cancel-btn").hide(); // .hide() sets display:none
    $("#form-message").hide();
}

// =============================================
// Show a Feedback Message (success or error)
// =============================================
function showMessage(elementId, text, type) {
    const el = $("#" + elementId);

    el.text(text);
    el.removeClass("success error"); // Clear any previous type styling
    el.addClass(type);               // Add "success" or "error" class
    el.show();

    // Auto-hide after 4 seconds
    setTimeout(function () {
        el.hide();
    }, 4000);
}
