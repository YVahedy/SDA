# SDA - OBE System (Qt)

A desktop **Objective-Based Education (OBE)** management system built with **C++17** and **Qt Widgets** (Qt Creator project).

The application lets users manage OBE data through a GUI hierarchy:

**Program → PLO → Course → CLO → Topics**

It also supports:
- **Evaluations** (Quiz, Assignment, MidTerm, Project, Final)
- **Questions** mapped to CLOs
- Checking whether a CLO (or all CLOs in a course) is tested in at least **2 questions**

## User Roles

- **ACADEMIC_OFFICER**
  - Can manage Program, PLO, Course, CLO
- **TEACHER**
  - Can work with Topic, Evaluation, Question, and CLO-testing checks

## Tech Stack

- C++17
- Qt Widgets (Qt5/Qt6 compatible CMake setup)
- CMake
- File-based persistence using text files and directories

## Repository Structure

- `/home/runner/work/SDA/SDA/OBE` - main Qt project
  - `main.cpp` - app entry
  - `mainwindow.*` + `mainwindow.ui` - UI and interaction flow
  - `obe/program/plo/course/clo/evaluation/question` classes - core domain model
  - `CMakeLists.txt` - build configuration

## Data Persistence Model

The app stores data on disk (relative to the run/build directory) using plain text files:

- `progs.txt`
- `<ProgramName>/plos.txt`
- `<ProgramName>/<PLO_ID>/courses.txt`
- `<ProgramName>/<PLO_ID>/<CourseCode>/clos.txt`
- `<ProgramName>/<PLO_ID>/<CourseCode>/<CLO_ID>/topics.txt`
- `<ProgramName>/<PLO_ID>/<CourseCode>/evaluations.txt`
- `<ProgramName>/<PLO_ID>/<CourseCode>/<EvaluationType>/questions.txt`

## Build and Run

### Option 1: Qt Creator (recommended)
1. Open the project in Qt Creator using:
   - `/home/runner/work/SDA/SDA/OBE/CMakeLists.txt`
2. Configure a Qt Kit (Qt 6 or Qt 5 with Widgets)
3. Build and run `sdaFinalProject`

### Option 2: CMake CLI
```bash
cd /home/runner/work/SDA/SDA/OBE
cmake -S . -B build
cmake --build build
```
Then run the generated executable for your platform.

## Notes

- Main window title: **OBE SYSTEM**
- Fixed window size: **800x480**
- Background image is provided via Qt resources (`res.qrc`)
