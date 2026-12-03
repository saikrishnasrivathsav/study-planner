/*
 * Student Study Planner
 * A simple console app in C: add, view, complete and delete study tasks.
 * Tasks are saved to tasks.txt so they are still there next time.
 */

#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100
#define FILE_NAME "tasks.txt"

typedef struct {
    char subject[50];
    char topic[100];
    char deadline[20];   /* e.g. 15-12-2026 */
    int priority;        /* 1 = High, 2 = Medium, 3 = Low */
    int done;            /* 0 = pending, 1 = done */
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;

/* ---------- Helpers ---------- */

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Reads a non-empty line of text. '|' is replaced because the save file uses it. */
void readText(const char *prompt, char *buffer, int size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) == NULL) {
            strcpy(buffer, "-");
            return;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '|') buffer[i] = '-';
        }
        if (strlen(buffer) > 0) return;
        printf("This cannot be empty.\n");
    }
}

/* Reads a whole number between min and max. */
int readNumber(const char *prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= min && value <= max) {
            clearInput();
            return value;
        }
        clearInput();
        printf("Please enter a number from %d to %d.\n", min, max);
    }
}

const char *priorityName(int p) {
    if (p == 1) return "High";
    if (p == 2) return "Medium";
    return "Low";
}

/* ---------- File saving and loading ---------- */

void saveTasks(void) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Could not save tasks.\n");
        return;
    }
    for (int i = 0; i < taskCount; i++) {
        fprintf(file, "%s|%s|%s|%d|%d\n",
                tasks[i].subject, tasks[i].topic, tasks[i].deadline,
                tasks[i].priority, tasks[i].done);
    }
    fclose(file);
}

void loadTasks(void) {
    FILE *file = fopen(FILE_NAME, "r");
    char line[300];
    if (file == NULL) return;   /* first run: no file yet */

    while (taskCount < MAX_TASKS && fgets(line, sizeof(line), file) != NULL) {
        Task t;
        if (sscanf(line, "%49[^|]|%99[^|]|%19[^|]|%d|%d",
                   t.subject, t.topic, t.deadline, &t.priority, &t.done) == 5) {
            tasks[taskCount++] = t;
        }
    }
    fclose(file);
}

/* ---------- Features ---------- */

void addTask(void) {
    if (taskCount >= MAX_TASKS) {
        printf("Task list is full.\n");
        return;
    }
    Task t;
    readText("Subject (e.g. Maths): ", t.subject, sizeof(t.subject));
    readText("Topic (e.g. Chapter 3 revision): ", t.topic, sizeof(t.topic));
    readText("Deadline (e.g. 15-12-2026): ", t.deadline, sizeof(t.deadline));
    t.priority = readNumber("Priority (1=High, 2=Medium, 3=Low): ", 1, 3);
    t.done = 0;

    tasks[taskCount++] = t;
    saveTasks();
    printf("Task added!\n");
}

void viewTasks(void) {
    if (taskCount == 0) {
        printf("\nNo tasks yet. Add one from the menu.\n");
        return;
    }
    printf("\n%-3s %-15s %-25s %-12s %-8s %s\n",
           "No", "Subject", "Topic", "Deadline", "Priority", "Status");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < taskCount; i++) {
        printf("%-3d %-15s %-25s %-12s %-8s %s\n",
               i + 1, tasks[i].subject, tasks[i].topic, tasks[i].deadline,
               priorityName(tasks[i].priority),
               tasks[i].done ? "Done" : "Pending");
    }
}

void markDone(void) {
    if (taskCount == 0) {
        printf("No tasks to mark.\n");
        return;
    }
    viewTasks();
    int n = readNumber("\nTask number to mark as done: ", 1, taskCount);
    tasks[n - 1].done = 1;
    saveTasks();
    printf("Nice work! Task marked as done.\n");
}

void deleteTask(void) {
    if (taskCount == 0) {
        printf("No tasks to delete.\n");
        return;
    }
    viewTasks();
    int n = readNumber("\nTask number to delete: ", 1, taskCount);
    for (int i = n - 1; i < taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    taskCount--;
    saveTasks();
    printf("Task deleted.\n");
}

void showProgress(void) {
    if (taskCount == 0) {
        printf("No tasks yet.\n");
        return;
    }
    int done = 0;
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].done) done++;
    }
    printf("\nProgress: %d of %d tasks done (%d%%)\n",
           done, taskCount, done * 100 / taskCount);
}

/* ---------- Main menu ---------- */

int main(void) {
    int choice;
    loadTasks();

    printf("=== Student Study Planner ===\n");

    do {
        printf("\n1. Add task\n");
        printf("2. View tasks\n");
        printf("3. Mark task as done\n");
        printf("4. Delete task\n");
        printf("5. Show progress\n");
        printf("0. Exit\n");
        choice = readNumber("Choose an option: ", 0, 5);

        switch (choice) {
            case 1: addTask();      break;
            case 2: viewTasks();    break;
            case 3: markDone();     break;
            case 4: deleteTask();   break;
            case 5: showProgress(); break;
            case 0: printf("Good luck with your studies!\n"); break;
        }
    } while (choice != 0);

    return 0;
}
