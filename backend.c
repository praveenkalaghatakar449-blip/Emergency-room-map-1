#include <stdio.h>
#include <stdlib.h>

struct Patient {
    int id;
    int priority;
};

struct Patient pq[100];
int size = 0;

// Insert patient based on priority
void insert(int id, int priority) {
    int i = size++;
    pq[i].id = id;
    pq[i].priority = priority;

    // arrange based on priority
    while (i > 0 && pq[i].priority < pq[i-1].priority) {
        struct Patient temp = pq[i];
        pq[i] = pq[i-1];
        pq[i-1] = temp;
        i--;
    }
}

// Remove highest priority patient
void removePatient() {
    if (size == 0) {
        printf("No patients in queue\n");
        return;
    }

    printf("Treating Patient ID: %d\n", pq[0].id);

    for (int i = 0; i < size-1; i++) {
        pq[i] = pq[i+1];
    }
    size--;
}

void display() {
    if (size == 0) {
        printf("Queue is empty\n");
        return;
    }

    printf("Patients in Queue:\n");
    for (int i = 0; i < size; i++) {
        printf("ID: %d  Priority: %d\n", pq[i].id, pq[i].priority);
    }
}

int main() {
    int choice, id, priority;

    while (1) {
        printf("\n1. Add Patient\n2. Treat Patient\n3. Display Queue\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Patient ID: ");
                scanf("%d", &id);
                printf("Enter Priority (1-High, 2-Medium, 3-Low): ");
                scanf("%d", &priority);
                insert(id, priority);
                break;

            case 2:
                removePatient();
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
