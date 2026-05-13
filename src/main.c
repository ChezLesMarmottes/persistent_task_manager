#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    int done;
} Task;

void add_task(Task tasks[], int *task_count);
void list_tasks(Task tasks[], int *task_count);
void mark_done(Task tasks[], int *task_count);
void delete_task(Task tasks[], int *task_count);
void save_tasks(Task tasks[], int *task_count);

int main(void) {
    Task tasks[100];
    int task_count = 0;
    int select;

    FILE* txtptr = fopen("tasks.txt", "r");

    if (txtptr != NULL) {
        char line[200];

        while (fgets(line, sizeof(line), txtptr)) {
            sscanf(line, "%d|%99[^|]|%d",
                &tasks[task_count].id,
                tasks[task_count].name,
                &tasks[task_count].done);

            task_count++;

        }

        fclose(txtptr);
    }
    
    while (1) {

        printf(
        "\n1. Add task\n"
        "2. List tasks\n"
        "3. Mark done\n"
        "4. Delete task\n"
        "0. Exit\n"
        "Choice: "
        );

        if (scanf("%d", &select) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }

        printf("\n");

        switch (select) {
            case 1:
                add_task(tasks, &task_count);
                break;
            case 2:
                list_tasks(tasks, &task_count);
                break;
            case 3:
                mark_done(tasks, &task_count);
                break;
            case 4:
                delete_task(tasks, &task_count);
                break;
            case 0:
                save_tasks(tasks, &task_count);
                printf("Exiting program.\n");
                return 0;      
            default:
                printf("Invalid input\n");
        }
    }
    return 0;
}

void add_task(Task tasks[], int *task_count) {
    char task_name[100];

    if (*task_count >= 100) {
    printf("Task list full\n");
    return;
    }

    printf("Enter task name: \n");

    while (getchar() != '\n');

    fgets(task_name, sizeof(task_name), stdin);

    task_name[strcspn(task_name, "\n")] = '\0';

    tasks[*task_count].id = *task_count + 1;
    strcpy(tasks[*task_count].name, task_name);
    tasks[*task_count].done = 0;
    (*task_count)++;

    printf("Task added with ID %d\n", tasks[*task_count - 1].id);
}

void list_tasks(Task tasks[], int *task_count) {

    if (*task_count == 0) {
    printf("No tasks available\n");
    return;
    }   
    
    for (int i = 0; i < *task_count; i++) {
        printf("[%d] %s - %s\n",
            tasks[i].id,
            tasks[i].name,
            tasks[i].done ? "DONE": "NOT DONE"
        );
    }
}

void mark_done(Task tasks[], int *task_count) {
    int id;

    if (*task_count == 0) {
    printf("Nothing to mark done\n");
    return;
    }

    printf("Enter ID of completed task: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid input\n");
        while (getchar() != '\n');
        return;
    }

    if (id < 1 || id > *task_count) {
        printf("Invalid ID\n");
        return;
    }

    if (tasks[id - 1].done == 1) {
        printf("Task already marked done\n");
        return;
    }

    tasks[id - 1].done = 1;
    printf("Task %d is now done\n", id);
}

void delete_task(Task tasks[], int *task_count) {
    int del_id;

    if (*task_count == 0) {
    printf("Nothing to delete\n");
    return;
    }

    printf("Enter ID of task you want to delete: ");

    if (scanf("%d", &del_id) != 1) {
        printf("Invalid input\n");
        while (getchar() != '\n');
        return;
    }

    if (del_id < 1 || del_id > *task_count) {
        printf("Invalid ID\n");
        return;
    }

    for (int i = del_id - 1; i < *task_count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    (*task_count)--;

    for (int i = 0; i < *task_count; i++) {
        tasks[i].id = i + 1;
    }

    printf("Task deleted with ID %d\n", del_id);
}

void save_tasks(Task tasks[], int *task_count) {
    FILE* txtptr = fopen("tasks.txt", "w");
    if (txtptr == NULL) {
        printf("Could not open file");
        return;
    }

    for (int i = 0; i < *task_count; i++) {
        fprintf(txtptr, "%d|%s|%d\n",
            tasks[i].id,
            tasks[i].name,
            tasks[i].done
        );
    }
    fclose(txtptr);             
}