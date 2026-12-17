#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Process {
    int pid;
    char name[30];
    int priority;
    int burstTime;
    char status[15];
    struct Process *next;
};

struct QueueNode {
    int pid;
    struct QueueNode *next;
};

struct StackNode {
    int pid;
    struct StackNode *next;
};

struct HashNode {
    struct Process *process;
    struct HashNode *next;
};

struct Process *head = NULL;
struct Process *tail = NULL;

struct QueueNode *front = NULL;
struct QueueNode *rear = NULL;

struct StackNode *top = NULL;

struct HashNode **hashTable;

int M, Q, count = 0;

int hashFunction(int pid) {
    return pid % M;
}

struct Process *searchProcess(int pid) {
    int index = hashFunction(pid);

    struct HashNode *temp = hashTable[index];

    while (temp != NULL) {
        if (temp->process->pid == pid) {
            return temp->process;
        }

        temp = temp->next;
    }

    return NULL;
}

int enqueue(int pid) {
    if (count == Q) {
        return 0;
    }

    struct QueueNode *newNode = malloc(sizeof(struct QueueNode));

    if (newNode == NULL) {
        return 0;
    }

    newNode->pid = pid;
    newNode->next = NULL;

    if (front == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    count++;

    return 1;
}

int dequeue() {
    if (front == NULL) {
        return -1;
    }

    struct QueueNode *temp = front;
    int pid = temp->pid;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    free(temp);
    count--;

    return pid;
}

int push(int pid) {
    struct StackNode *newNode = malloc(sizeof(struct StackNode));

    if (newNode == NULL) {
        return 0;
    }

    newNode->pid = pid;
    newNode->next = top;
    top = newNode;

    return 1;
}

int pop() {
    if (top == NULL) {
        return -1;
    }

    struct StackNode *temp = top;
    int pid = temp->pid;

    top = top->next;

    free(temp);

    return pid;
}

void createProcess(int pid, char name[], int priority, int burstTime) {
    if (searchProcess(pid) != NULL) {
        printf("PROCESS ALREADY EXISTS\n");
        return;
    }

    if (count == Q) {
        printf("READY QUEUE FULL\n");
        return;
    }

    struct Process *newProcess = malloc(sizeof(struct Process));
    struct HashNode *newHash = malloc(sizeof(struct HashNode));

    if (newProcess == NULL || newHash == NULL) {
        free(newProcess);
        free(newHash);
        printf("Memory allocation failed\n");
        return;
    }

    newProcess->pid = pid;
    strcpy(newProcess->name, name);
    newProcess->priority = priority;
    newProcess->burstTime = burstTime;
    strcpy(newProcess->status, "READY");
    newProcess->next = NULL;

    if (!enqueue(pid)) {
        free(newProcess);
        free(newHash);
        printf("Memory allocation failed\n");
        return;
    }

    if (head == NULL) {
        head = tail = newProcess;
    } else {
        tail->next = newProcess;
        tail = newProcess;
    }

    int index = hashFunction(pid);

    newHash->process = newProcess;
    newHash->next = hashTable[index];
    hashTable[index] = newHash;

    printf("Process %d created successfully\n", pid);
}

void executeProcess() {
    if (front == NULL) {
        printf("NO READY PROCESS\n");
        return;
    }

    int pid = front->pid;

    if (!push(pid)) {
        printf("Memory allocation failed\n");
        return;
    }

    dequeue();

    struct Process *p = searchProcess(pid);

    strcpy(p->status, "RUNNING");

    printf("\nExecuting: %d %s\n", p->pid, p->name);

    strcpy(p->status, "COMPLETED");

    printf("Process %d completed\n", pid);
}

void rollback() {
    if (top == NULL) {
        printf("NO COMPLETED PROCESS TO RESTORE\n");
        return;
    }

    if (count == Q) {
        printf("READY QUEUE FULL\n");
        return;
    }

    int pid = top->pid;

    if (!enqueue(pid)) {
        printf("Memory allocation failed\n");
        return;
    }

    pop();

    struct Process *p = searchProcess(pid);

    strcpy(p->status, "READY");

    printf("Rollback successful: %d\n", pid);
}

void searchByPID(int pid) {
    struct Process *p = searchProcess(pid);

    if (p == NULL) {
        printf("PROCESS NOT FOUND\n");
        return;
    }

    printf("\nProcess Found:\n");
    printf("PID: %d\n", p->pid);
    printf("Name: %s\n", p->name);
    printf("Priority: %d\n", p->priority);
    printf("Burst Time: %d\n", p->burstTime);
    printf("Status: %s\n", p->status);
}

void displayProcesses() {
    if (head == NULL) {
        printf("NO REGISTERED PROCESSES\n");
        return;
    }

    printf("\nProcess Registry:\n");

    struct Process *temp = head;

    while (temp != NULL) {
        printf("%d %s %d %d %s\n",
               temp->pid,
               temp->name,
               temp->priority,
               temp->burstTime,
               temp->status);

        temp = temp->next;
    }
}

void displayReadyQueue() {
    if (front == NULL) {
        printf("READY QUEUE EMPTY\n");
        return;
    }

    printf("\nReady Queue:\n");

    struct QueueNode *temp = front;

    while (temp != NULL) {
        printf("%d", temp->pid);

        if (temp->next != NULL) {
            printf(" ");
        }

        temp = temp->next;
    }

    printf("\n");
}

void freeMemory() {
    struct Process *p;

    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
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

    for (int i = 0; i < M; i++) {
        struct HashNode *temp = hashTable[i];

        while (temp != NULL) {
            struct HashNode *next = temp->next;
            free(temp);
            temp = next;
        }
    }

    free(hashTable);
}

int main() {
    scanf("%d %d", &M, &Q);

    hashTable = calloc(M, sizeof(struct HashNode *));

    if (hashTable == NULL) {
        return 1;
    }

    int n;
    scanf("%d", &n);

    char command[20];
    int pid, priority, burstTime;
    char name[30];

    for (int i = 0; i < n; i++) {
        scanf("%s", command);

        if (strcmp(command, "CREATE") == 0) {
            scanf("%d %s %d %d",
                  &pid, name, &priority, &burstTime);

            createProcess(pid, name, priority, burstTime);
        }
        else if (strcmp(command, "EXECUTE") == 0) {
            executeProcess();
        }
        else if (strcmp(command, "ROLLBACK") == 0) {
            rollback();
        }
        else if (strcmp(command, "SEARCH") == 0) {
            scanf("%d", &pid);
            searchByPID(pid);
        }
        else if (strcmp(command, "DISPLAY") == 0) {
            displayProcesses();
        }
        else if (strcmp(command, "READY") == 0) {
            displayReadyQueue();
        }
        else if (strcmp(command, "EXIT") == 0) {
            break;
        }
    }

    freeMemory();

    return 0;
}