# ConectaTCC

**Academic Advisor Recommendation System for the School of Computing at the Federal University of Pará (FACOMP/UFPA).**

ConectaTCC is a software application developed in C to help undergraduate students identify potential advisors based on the compatibility between their academic interests and professors' research areas.

Developed as part of the **Data Structures II** course, the project applies data structures and search and recommendation algorithms to an academic context.

The system provides two versions: a command-line application and a native Windows graphical interface. Both versions share the same recommendation engine.

---

## Demonstration

### Graphical Interface

The graphical version allows students to select academic interests, explore recommended professors, and visualize the compatibility percentage for each recommendation.

![ConectaTCC graphical interface](docs/conectatcc-interface.png)

---

## Features

- Browse the academic research areas catalog.
- Select up to four academic interests.
- Prevent duplicate interest selections.
- Identify professors with matching research areas.
- Calculate compatibility percentages.
- Rank professors by compatibility.
- Display the research areas shared between students' interests and professors' expertise.

ConectaTCC is designed as a decision-support tool for exploring potential academic advisors. **It does not officially assign thesis advisors.**

## Available Versions

### 1. Command-Line Version

A text-based application executed through the terminal.

Documentation: [ReadMeConectaTCC.txt](ReadMeConectaTCC.txt)

### 2. Graphical Version

A native Windows desktop application developed using the Win32 API.

Documentation: [ReadMeConectaTCC_GUI.txt](ReadMeConectaTCC_GUI.txt)

Both versions share the same modules responsible for data processing and recommendation logic.

---

## Data Structures and Concepts

The project implements the following data structures in C:

- **Hash tables:** organize and retrieve professors and research areas.
- **Singly linked lists:** manage academic interests and professor-to-research-area associations.
- **Recommendation linked list:** stores and organizes recommendation results.
- **Search and sorting algorithms:** identify and rank professors according to compatibility.

### Compatibility Calculation

The compatibility percentage is calculated using the following formula:

\[
\text{Compatibility} =
\frac{\text{Matching Research Areas}}{\text{Selected Interests}}
\times 100
\]

Only professors with a compatibility score greater than zero are included in the recommendations.

---

## Data Catalogs

The application uses locally stored text files in the `data` directory.

The current catalogs contain:

| Data | Records |
|---|---:|
| Research areas | 86 |
| Professors | 34 |
| Professor-to-area associations | 172 |

Catalog data is loaded locally when the application starts. The system does not require an external database, user authentication, or user registration.

---

## Technologies and Tools

- C
- GCC
- Windows API (Win32)
- Makefile
- Git and GitHub

---

## Project Structure

```text
ConectaTCC/
├── .vscode/
├── data/
│   ├── areas_catalogo.txt
│   ├── professores_catalogo.txt
│   └── vinculos_catalogo.txt
├── docs/
│   └── conectatcc-interface.png
├── include/
├── src/
├── .gitignore
├── Makefile
├── README.md
├── ReadMeConectaTCC.txt
└── ReadMeConectaTCC_GUI.txt
```

---

## Requirements

- Windows operating system
- GCC compiler (MSYS2 UCRT64)
- Make
- Complete project directory, including the data catalogs

## Compilation and Execution

The project includes a `Makefile` to simplify compilation.

From the project's root directory, run:

```powershell
C:/msys64/usr/bin/make.exe
```

To remove previously generated executables, run:

```powershell
C:/msys64/usr/bin/make.exe clean
```

For detailed compilation and execution instructions for each version, refer to the corresponding documentation:

- [Command-Line Version Manual](ReadMeConectaTCC.txt)
- [Graphical Version Manual](ReadMeConectaTCC_GUI.txt)

---

## Author

**Camila Evangelista**

Developed as an academic project for the **Data Structures II** course at the **School of Computing, Federal University of Pará (FACOMP/UFPA)**.

---

*An academic software project exploring the application of data structures and recommendation algorithms to support undergraduate thesis advisor discovery.*

