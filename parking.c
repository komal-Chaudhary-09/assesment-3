#include <stdio.h>
#include <stdlib.h>

struct Node {
    int id;
    struct Node *next;
};

int **parking;
int rows, cols, capacity;
struct Node *front = NULL;
struct Node *rear = NULL;
int count = 0;

void initializeParking() {
    parking = (int **)malloc(rows * sizeof(int *));

    if (parking == NULL) {
        exit(1);
    }

    for (int i = 0; i < rows; i++) {
        parking[i] = (int *)malloc(cols * sizeof(int));

        if (parking[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(parking[j]);
            }
            free(parking);
            exit(1);
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", *(parking + i) + j);
        }
    }
}

void enqueue(int id) {
    if (count == capacity) {
        printf("QUEUE FULL\n");
        return;
    }

    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->id = id;
    newNode->next = NULL;

    if (front == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    count++;

    printf("Vehicle %d added to queue\n", id);
}

int dequeue() {
    if (front == NULL) {
        return -1;
    }

    struct Node *temp = front;
    int id = temp->id;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    free(temp);
    count--;

    return id;
}

void parkVehicle() {
    if (front == NULL) {
        printf("NO VEHICLES WAITING\n");
        return;
    }

    int r = -1, c = -1;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (*(*(parking + i) + j) == 0) {
                r = i;
                c = j;
                break;
            }
        }

        if (r != -1) {
            break;
        }
    }

    if (r == -1) {
        printf("PARKING FULL\n");
        return;
    }

    int id = dequeue();

    *(*(parking + r) + c) = id;

    printf("Vehicle %d parked at (%d,%d)\n", id, r, c);
}

void exitVehicle(int id) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (*(*(parking + i) + j) == id) {
                *(*(parking + i) + j) = 0;
                printf("Vehicle %d exited from (%d,%d)\n", id, i, j);
                return;
            }
        }
    }

    printf("VEHICLE NOT FOUND\n");
}

void displayParking() {
    printf("\nParking Lot:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", *(*(parking + i) + j));
        }
        printf("\n");
    }
}

void displayQueue() {
    printf("\nWaiting Queue:\n");

    if (front == NULL) {
        printf("EMPTY\n");
        return;
    }

    struct Node *temp = front;

    while (temp != NULL) {
        printf("%d", temp->id);

        if (temp->next != NULL) {
            printf(" ");
        }

        temp = temp->next;
    }

    printf("\n");
}

void blockSlot(int r, int c) {
    if (*(*(parking + r) + c) == 0) {
        *(*(parking + r) + c) = -1;
        printf("Slot (%d,%d) blocked\n", r, c);
    } else if (*(*(parking + r) + c) == -1) {
        printf("SLOT ALREADY BLOCKED\n");
    } else {
        printf("SLOT OCCUPIED\n");
    }
}

void freeMemory() {
    for (int i = 0; i < rows; i++) {
        free(parking[i]);
    }

    free(parking);

    while (front != NULL) {
        struct Node *temp = front;
        front = front->next;
        free(temp);
    }

    rear = NULL;
}

int main() {
    scanf("%d %d", &rows, &cols);

    initializeParking();

    scanf("%d", &capacity);

    int n;
    scanf("%d", &n);

    char command[20];
    int id, r, c;

    for (int i = 0; i < n; i++) {
        scanf("%s", command);

        if (command[0] == 'E' && command[1] == 'N') {
            scanf("%d", &id);
            enqueue(id);
        } 
        else if (command[0] == 'P') {
            parkVehicle();
        } 
        else if (command[0] == 'E' && command[1] == 'X') {
            scanf("%d", &id);
            exitVehicle(id);
        } 
        else if (command[0] == 'D') {
            displayParking();
        } 
        else if (command[0] == 'W') {
            displayQueue();
        } 
        else if (command[0] == 'B') {
            scanf("%d %d", &r, &c);
            blockSlot(r, c);
        }
    }

    freeMemory();

    return 0;
}