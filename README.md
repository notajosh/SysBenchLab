# 🖥️ SysBenchLab : Computer and Software Lab Management System

SysBenchLab is a *Command Line Interface* (CLI) application designed to manage and monitor computer lab inventory: the PCs in each lab, the registered software, and which software is installed on which PC. It is built with **C++** as a Final Project (*Tugas Besar*) for the Data Structures course, S1 Informatics study program, School of Informatics, Telkom University.

The application implements a **Multi Linked List** to model the *many-to-many* relationship between PCs and software. All lists, searching, insertion, and deletion logic is written manually using pointers, without STL containers.

---

## ✨ Main Features

1. **PC Data Management (CRUD)**
   * Add, view, update, and delete PCs (ID, room, brand, CPU).
   * Duplicate PC IDs are rejected.

2. **Software Data Management (CRUD)**
   * Add, view, update, and delete software (ID, name, category).
   * Duplicate software IDs or names are rejected when adding.

3. **Installation Management**
   * Record software installations on a PC, including version and license status (`Open_Source` / `Freeware` / `Licensed`).
   * Update a single installation, or update the version/license of one software across **all PCs** at once.
   * Uninstall software with a confirmation prompt.
   * Deleting a PC or software automatically removes its related installation records (*cascading delete*).

4. **Search and Filtering**
   * **Sequential Search** to find PCs, software, and installation records.
   * Filter PCs by hardware (room, brand, CPU).
   * Filter PCs by software (name, version, license status).
   * Filter software by category.
   * List the software on a PC, or the PCs that have a given software, with totals.

5. **Lab Statistics**
   * Total PCs, software, and installations.
   * PC with the most software installed.
   * Most widely installed software.

6. **Sample Data**
   * Optional preloaded data at startup: **5 labs, 50 PCs, and 20 software packages**, so the program can be demonstrated without manual input.

---

## 🧩 Data Structure

| List | Type | Insertion | Contents |
|------|------|-----------|----------|
| `ListPC` (parent) | Singly Linked List | Insert First | PC ID, room, brand, CPU |
| `ListSW` (child) | Singly Linked List with `first` and `last` | Insert Last | Software ID, name, category |
| `ListRel` (relation) | Singly Linked List | Insert First | Relation ID, version, license status, pointer to PC, pointer to software |

---

## 📂 Repository Structure

```
SysBenchLab/
├── main.cpp          # Menus, user interaction, and sample data
├── SBL.h             # Structs, type definitions, and function prototypes
├── SBL.cpp           # Linked list operations, searching, reports, and statistics
└── SysBenchLab.cbp   # Code::Blocks project file
```

---

## 🚀 Installation and Running the Program

### Prerequisites
Make sure your computer has a **C++ compiler** with C++11 support (such as GCC/MinGW), or [Code::Blocks](https://www.codeblocks.org/) bundled with MinGW.

### Steps
1. *Clone* this repository to your local directory:
   ```bash
   git clone https://github.com/notajosh/SysBenchLab.git
   ```
2. Move into the source directory:
   ```bash
   cd SysBenchLab/SysBenchLab
   ```
3. Compile the program:
   ```bash
   g++ -std=c++11 main.cpp SBL.cpp -o SysBenchLab
   ```
4. Run it:
   ```bash
   ./SysBenchLab
   ```
   On Windows (PowerShell or CMD):
   ```
   .\SysBenchLab.exe
   ```

**Using Code::Blocks:** open `SysBenchLab.cbp`, make sure `main.cpp`, `SBL.cpp`, and `SBL.h` are all added to the project (*Project → Add files*), then press **F9** to build and run.

---

## 📝 Usage Notes

* Use underscores instead of spaces in text input (e.g. `Lab_A`, `VS_Code`).
* Searches and filters are **case-sensitive**.
* Menu choices must be entered as numbers.
* Data is stored in memory only and is lost when the program exits.

---

## 🧑‍💻 Developers
* Joshua Prasetyo Sadewo Paundu (103012530050)
* Suryo Kusumo (103012530063)
* Satria Bisma Bagaskara (103012500110)