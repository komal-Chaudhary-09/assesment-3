#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task {
    int id;
    char name[31];
    char status[15];
    struct Task *next;
};

struct QueueNode {
    int id;
    struct QueueNode *next;
};

struct StackNode {
    int id;
    struct StackNode *next;
};

struct Task *head = NULL;
struct Task *tail = NULL;

struct QueueNode *front = NULL;
struct QueueNode *rear = NULL;

struct StackNode *top = NULL;

struct Task *findTask(int id) {
    struct Task *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

int enqueue(int id) {
    struct QueueNode *newNode = malloc(sizeof(struct QueueNode));

    if (newNode == NULL) {
        return 0;
    }

    newNode->id = id;
    newNode->next = NULL;

    if (front == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    return 1;
}

int dequeue() {
    if (front == NULL) {
        return -1;
    }

    struct QueueNode *temp = front;
    int id = temp->id;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    free(temp);

    return id;
}

int push(int id) {
    struct StackNode *newNode = malloc(sizeof(struct StackNode));

    if (newNode == NULL) {
        return 0;
    }

    newNode->id = id;
    newNode->next = top;
    top = newNode;

    return 1;
}

int pop() {
    if (top == NULL) {
        return -1;
    }

    struct StackNode *temp = top;
    int id = temp->id;

    top = top->next;

    free(temp);

    return id;
}

void addTask(int id, char name[]) {
    if (findTask(id) != NULL) {
        printf("DUPLICATE TASK\n");
        return;
    }

    struct Task *newTask = malloc(sizeof(struct Task));

    if (newTask == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    newTask->id = id;
    strcpy(newTask->name, name);
    strcpy(newTask->status, "WAITING");
    newTask->next = NULL;

    if (!enqueue(id)) {
        free(newTask);
        printf("Memory allocation failed\n");
        return;
    }

    if (head == NULL) {
        head = tail = newTask;
    } else {
        tail->next = newTask;
        tail = newTask;
    }

    printf("Task %d added\n", id);
}

void processTask() {
    if (front == NULL) {
        printf("NO TASKS TO PROCESS\n");
        return;
    }

    int id = front->id;

    if (!push(id)) {
        printf("Memory allocation failed\n");
        return;
    }

    dequeue();

    struct Task *task = findTask(id);

    strcpy(task->status, "COMPLETED");

    printf("Processed: %d %s\n", task->id, task->name);
}

void undoTask() {
    if (top == NULL) {
        printf("NOTHING TO UNDO\n");
        return;
    }

    int id = top->id;

    if (!enqueue(id)) {
        printf("Memory allocation failed\n");
        return;
    }

    pop();

    struct Task *task = findTask(id);

    strcpy(task->status, "WAITING");

    printf("Undo successful: %d\n", id);
}

void displayTasks() {
    if (head == NULL) {
        printf("NO TASKS\n");
        return;
    }

    printf("Task Register:\n");

    struct Task *temp = head;

    while (temp != NULL) {
        printf("%d %s %s\n",
               temp->id,
               temp->name,
               temp->status);

        temp = temp->next;
    }
}

void showStatus(int id) {
    struct Task *task = findTask(id);

    if (task == NULL) {
        printf("TASK NOT FOUND\n");
        return;
    }

    printf("%d %s %s\n",
           task->id,
           task->name,
           task->status);
}

void freeAll() {
    struct Task *t;

    while (head != NULL) {
        t = head;
        head = head->next;
        free(t);
    }

    struct QueueNode *q;

    while (front != NULL) {
        q = front;
        front = front->next;
        free(q);
    }

    struct StackNode *s;

    while (top != NULL) {
        s = top;
        top = top->next;
        free(s);
    }
}

int main() {
    int n;
    scanf("%d", &n);

    char command[20];
    char name[31];
    int id;

    for (int i = 0; i < n; i++) {
        scanf("%s", command);

        if (strcmp(command, "ADD") == 0) {
            scanf("%d %30s", &id, name);
            addTask(id, name);
        }
        else if (strcmp(command, "PROCESS") == 0) {
            processTask();
        }
        else if (strcmp(command, "UNDO") == 0) {
            undoTask();
        }
        else if (strcmp(command, "STATUS") == 0) {
            scanf("%d", &id);
            showStatus(id);
        }
        else if (strcmp(command, "DISPLAY") == 0) {
            displayTasks();
        }
        else if (strcmp(command, "EXIT") == 0) {
            break;
        }
    }

    freeAll();

    return 0;
}