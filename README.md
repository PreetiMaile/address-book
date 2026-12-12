# Address Book (C CLI)

A lightweight, menu-driven command-line Address Book application written in C11 for creating, searching, editing, deleting, listing, and persisting contacts in a local text file.

---

## Table of Contents

- [1. Project Title](#1-project-title)
- [2. Project Overview](#2-project-overview)
- [3. Key Features](#3-key-features)
- [4. Screenshots and Demonstrations](#4-screenshots-and-demonstrations)
- [5. Technology Stack](#5-technology-stack)
- [6. Project Architecture](#6-project-architecture)
- [7. Project Folder Structure](#7-project-folder-structure)
- [8. Installation and Setup](#8-installation-and-setup)
- [9. How to Run](#9-how-to-run)
- [10. Usage Guide](#10-usage-guide)
- [11. Working Methodology](#11-working-methodology)
- [12. Testing](#12-testing)
- [13. Future Improvements](#13-future-improvements)
- [14. Author](#14-author)
- [15. License](#15-license)

---

## 1. Project Title

**Address Book (C CLI)** — Terminal-Based Contact Management System (`address-book-c`)

---

## 2. Project Overview

**Address Book** is a modular C command-line application that replicates essential desktop/mobile contact manager functionality in the terminal. It solves the problem of storing, validating, querying, and updating structured contact records (`name`, `phone`, and `email`) without requiring an external database server or heavy runtime dependencies. Contacts are held in memory in an `AddressBook` structure (up to `MAX_CONTACTS = 100`) during a session and persisted to a plain-text `contacts.txt` file on demand.

---

## 3. Key Features

- **Create Contacts (`createContact`)**: Prompts for contact name, mobile number, and email ID, enforcing uniqueness and format rules before storing in memory.
- **Input Validation (`valid_phone`, `valid_email`)**:
  - Ensures mobile numbers contain digits only, are exactly 10 digits long, and do not duplicate an existing contact's number.
  - Ensures email addresses contain a single `@` with a lowercase alphabetical username before `@`, a domain name, a `.com` suffix, and no duplicate email in the address book.
- **Case-Insensitive Search (`searchContact`)**: Supports substring search across Name, Mobile Number, or Mail ID using a portable `case_insensitive_strstr` implementation.
- **Edit Contacts (`editContact`)**: Searches for matching contacts, accepts a 1-based contact index (validated against current bounds), and updates the chosen field (Name, Mobile Number, or Email) with full re-validation.
- **Delete Contacts (`deleteContact`)**: Searches for matching contacts, accepts a validated 1-based index, and compacts the contact array while decrementing `contactCount`.
- **Tabular Contact Listing (`listContacts`)**: Displays all stored contacts in formatted columns (`Sr.No`, `Name`, `Mobile No.`, `Mail_ID`).
- **Plain-Text File Persistence (`loadContactsFromFile`, `saveContactsToFile`)**: Automatically loads contacts from `contacts.txt` on startup and writes updated records back when the user selects **Save Contact**.
- **Terminal Progress Feedback**: Animated startup, saving, editing, deleting, and exit indicators (`starting`, `saving`, `editing`, `deleting`, `exiting`).
- **Sample Data Module (`populateAddressBook`)**: Includes a standalone `populate.c` helper with 10 dummy `Contact` entries for testing or pre-seeding an `AddressBook`.

---

## 4. Screenshots and Demonstrations

No image or video recordings are bundled in the repository. Below is an actual terminal output snippet captured from running the compiled binary:

```text
Application started!!
Addressbook Menu:
1.Create Contact
2.Search Contact
3.Edit Contact
4.Delete Contact
5.List all Contact
6.Save Contact
7.Exit
Enter your choice:
5
Contact List...
--------------------------------------------------------------------------------
Sr.No	Name                	Mobile No.     	Mail_ID                       
--------------------------------------------------------------------------------
1    	Preeti              	1234567890     	preeti@gmail.com              
2    	Mahesh              	8901234567     	mahesh@gmail.com              
3    	Aranav              	4567890123     	aranav@gmail.com              
4    	Priya               	3214567890     	priya@gmail.com               
5    	Meghana             	4567890321     	meghana@gmail.com             
6    	abc                 	7666515303     	abc@gmail.com                 
```

---

## 5. Technology Stack

| Category | Technology | Purpose |
| :--- | :--- | :--- |
| **Language** | C (`-std=c11`) | Core application logic, structs, and CLI |
| **Compiler** | GCC (`gcc`, verified with MinGW GCC 6.3.0) | Compilation and linking |
| **Build Automation** | GNU Make (`mingw32-make` / `make`) | Incremental object compilation and cleanup via `makefile` |
| **Standard & OS Headers** | `stdio.h`, `stdlib.h`, `ctype.h`, `string.h`, `windows.h` / `unistd.h` | Console I/O, string/character checks, and cross-platform sleep delays |
| **Persistence** | Plain-text file (`contacts.txt`) | Human-readable contact storage |

---

## 6. Project Architecture

The codebase is organized into focused C modules with clear header interfaces:

- **`main.c`**: Application entry point (`main`), initializes `AddressBook`, invokes `initialize` and `starting`, and runs the interactive menu dispatch loop (`switch(choice)`).
- **`contact.h` / `contact.c`**: Defines the `Contact` and `AddressBook` data structures (`MAX_CONTACTS = 100`) and implements CRUD operations, input validation, case-insensitive matching, and terminal progress indicators.
- **`file.h` / `file.c`**: Handles file I/O (`loadContactsFromFile`, `saveContactsToFile`) between the in-memory `AddressBook` array and `contacts.txt`.
- **`populate.h` / `populate.c`**: Provides `populateAddressBook` with 10 pre-defined sample `Contact` records.

```mermaid
flowchart TD
    User["Terminal User"] --> Main["main.c (Menu Loop)"]
    Main --> Contact["contact.c / contact.h (CRUD & Validation)"]
    Contact --> File["file.c / file.h (File Persistence)"]
    File <--> Storage["contacts.txt (Plain-Text Storage)"]
    Populate["populate.c / populate.h (Dummy Data Helper)"] -.-> Contact
```

---

## 7. Project Folder Structure

```text
address-book-c/
├── .gitignore          # Excludes compiled binaries, object files, IDE/OS metadata
├── CHANGELOG.md        # Version history and notable fixes
├── CONTRIBUTING.md     # Contribution and build guidelines
├── LICENSE             # MIT License
├── README.md           # Project documentation
├── SECURITY.md         # Security scope and reporting policy
├── contact.c           # CRUD operations, validation, and console feedback
├── contact.h           # Contact & AddressBook structs and function prototypes
├── contacts.txt        # Persisted sample contact records
├── file.c              # File read/write implementation
├── file.h              # File persistence function prototypes
├── main.c              # Entry point and interactive menu loop
├── makefile            # Cross-platform GCC build and clean rules
├── populate.c          # Sample contact dataset helper
└── populate.h          # Sample populator prototype
```

---

## 8. Installation and Setup

### Prerequisites

- **C Compiler**: GCC (`gcc`) supporting C11
- **Build Tool**:
  - **Windows**: MinGW with `mingw32-make` (tested on MinGW GCC 6.3.0)
  - **Linux / macOS**: `make` and `gcc`

### Build Instructions

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd address-book-c
   ```

2. **Compile the executable**:
   - **Windows (PowerShell / CMD with MinGW)**:
     ```powershell
     mingw32-make
     ```
     This builds `addressbook.exe`.
   - **Linux / macOS**:
     ```bash
     make
     ```
     This builds `addressbook`.

3. **Environment Variables & Database Setup**:
   - No `.env` file, API keys, or external database setup is required.
   - Ensure `contacts.txt` is in the working directory when running the program (a sample `contacts.txt` with 6 entries is included).

---

## 9. How to Run

Execute the compiled binary from the project root directory (where `contacts.txt` resides):

- **Windows**:
  ```powershell
  .\addressbook.exe
  ```
- **Linux / macOS**:
  ```bash
  ./addressbook
  ```

To remove compiled object files and executables:

- **Windows**: `mingw32-make clean`
- **Linux / macOS**: `make clean`

---

## 10. Usage Guide

After the startup animation completes, choose an operation from the main menu:

| Option | Action | Behavior |
| :---: | :--- | :--- |
| `1` | **Create Contact** | Enter Name, 10-digit unique Mobile No., and unique lowercase `@*.com` Email ID |
| `2` | **Search Contact** | Search by Name (`1`), Mobile No. (`2`), or Mail ID (`3`) using case-insensitive substring matching |
| `3` | **Edit Contact** | Search for contacts, enter the displayed 1-based index, then update Name (`1`), Mobile No. (`2`), or Email (`3`) |
| `4` | **Delete Contact** | Search for contacts and enter the displayed 1-based index to remove the record |
| `5` | **List all Contact** | Print a formatted table of all contacts currently in memory |
| `6` | **Save Contact** | Write all contacts in memory to `contacts.txt` |
| `7` | **Exit** | Run exit animation and terminate the application |

> [!NOTE]
> Edits, additions, and deletions remain in memory until you choose option `6` (**Save Contact**) to persist them to `contacts.txt`.

### Example: Creating a Contact

```text
Enter your choice:
1
Enter name: Jane Doe
Enter Mobile No.: 9876543210
Enter Email_ID: janedoe@example.com
Contact Saved Successfully!!
```

---

## 11. Working Methodology

1. **Initialization**: `main()` allocates an `AddressBook` struct (`A1`), sets `contactCount = 0`, and calls `initialize(&A1)` -> `loadContactsFromFile(&A1)`, which parses `Contact count = N` and up to `MAX_CONTACTS` tab/comma-delimited lines from `contacts.txt`.
2. **Startup**: `starting()` prints a 0%–100% progress line before showing the menu.
3. **Command Loop**: A `do { ... } while (flag)` loop reads the user's integer choice (clearing invalid non-numeric input) and routes to the corresponding handler in `contact.c`.
4. **Validation & Mutation**:
   - `valid_phone()` checks digits-only, exact length of 10, and uniqueness across `contacts[0..contactCount-1]`.
   - `valid_email()` verifies a single `@` with non-empty lowercase username, non-empty domain, `.com` suffix, and uniqueness.
   - `deleteContact()` shifts subsequent `Contact` elements left by one slot and decrements `contactCount`.
5. **Persistence & Exit**: Option `6` invokes `saveAndExit(&A1)` -> `saveContactsToFile(&A1)`, overwriting `contacts.txt` with the updated count and contact lines. Option `7` calls `exiting()` and exits with status `0`.

---

## 12. Testing

This project does not currently include an automated C unit-test framework. Verification is performed via strict compiler checks and CLI smoke testing:

1. **Clean Build Check**:
   ```powershell
   mingw32-make clean
   mingw32-make
   ```
   Verifies zero warnings and zero errors under `gcc -Wall -Wextra -std=c11`.

2. **Piped CLI Smoke Test (Windows PowerShell)**:
   ```powershell
   "5`n2`n1`npreeti`n7" | .\addressbook.exe
   ```
   Exercises startup, listing all loaded contacts (`5`), case-insensitive name search (`2` -> `1` -> `preeti`), and clean exit (`7`).

---

## 13. Future Improvements

- Relax `valid_email()` to allow digits, dots/underscores in local parts, and general TLDs beyond `.com` (e.g., `.org`, `.net`, `.in`).
- Replace the fixed `MAX_CONTACTS = 100` array with dynamic allocation (`malloc`/`realloc`).
- Add sorting options (alphabetical by name or numeric by phone) in `listContacts()`.
- Support CSV or JSON import/export alongside `contacts.txt`.
- Wire `populateAddressBook()` to an optional CLI flag (e.g., `--demo`) and add an automated unit-test suite.

---

## 14. Author

**Mahesh Sindam**

*(Original source header comments in `main.c` are preserved as provided.)*

---

## 15. License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for full details.
