# Student Study Planner

A simple console app written in C to help students plan their studies.

## Features
- Add study tasks (subject, topic, deadline, priority)
- View all tasks in a table
- Mark tasks as done
- Delete tasks
- Show overall progress
- Tasks are saved automatically in `tasks.txt`

## How to run
1. Install a C compiler (such as GCC).
2. Compile:
   ```
   gcc main.c -o planner
   ```
3. Run:
   ```
   ./planner        (Windows: planner.exe)
   ```

## Project files
- `main.c` – the whole program
- `tasks.txt` – created automatically when you add your first task
