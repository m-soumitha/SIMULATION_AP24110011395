#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char problem[100];
    char priority[20];
    struct Patient *next;
};

struct Patient *head = NULL;
struct Patient *currentPatient = NULL;


// ---------------------- CREATE PATIENT NODE -------------------------
struct Patient* createPatient(int id, char name[], int age, char problem[], char priority[]) {
    struct Patient *newP = (struct Patient*)malloc(sizeof(struct Patient));
    newP->id = id;
    strcpy(newP->name, name);
    newP->age = age;
    strcpy(newP->problem, problem);
    strcpy(newP->priority, priority);
    newP->next = NULL;
    return newP;
}


// ---------------------- LOAD FROM FILE AT START -------------------------
void loadFromFile() {
    FILE *fp = fopen("patients.txt", "r");
    if (fp == NULL) {
        return;  // No previous data
    }

    int id, age;
    char name[50], problem[100], priority[20];

    // Read formatted text
    while (fscanf(fp, "ID: %d\nName: %s\nAge: %d\nProblem: %s\nPriority: %s\n\n",
                  &id, name, &age, problem, priority) == 5)
    {
        struct Patient *newP = createPatient(id, name, age, problem, priority);

        if (head == NULL) {
            head = newP;
        } else {
            struct Patient *temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newP;
        }
    }

    fclose(fp);
}


// ---------------------- ADD NORMAL PATIENT -------------------------
void addPatient() {
    int id, age;
    char name[50], problem[100];

    printf("Enter Patient ID: ");
    scanf("%d", &id);
    printf("Enter Name: ");
    scanf("%s", name);
    printf("Enter Age: ");
    scanf("%d", &age);
    printf("Enter Problem: ");
    scanf("%s", problem);

    struct Patient *newP = createPatient(id, name, age, problem, "Normal");

    if (head == NULL) {
        head = newP;
    } else {
        struct Patient *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newP;
    }

    printf("\nPatient added successfully!\n");
}


// ---------------------- ADD EMERGENCY PATIENT -------------------------
void addEmergencyPatient() {
    int id, age;
    char name[50], problem[100];

    printf("Enter Patient ID: ");
    scanf("%d", &id);
    printf("Enter Name: ");
    scanf("%s", name);
    printf("Enter Age: ");
    scanf("%d", &age);
    printf("Enter Problem: ");
    scanf("%s", problem);

    struct Patient *newP = createPatient(id, name, age, problem, "Emergency");

    newP->next = head;
    head = newP;

    printf("\nEmergency Patient added at front!\n");
}


// ---------------------- TREAT SPECIFIC PATIENT -------------------------
void treatPatient() {
    if (head == NULL) {
        printf("\nNo patients to treat.\n");
        return;
    }

    int choice, id;
    printf("\nTreat Which Patient?\n");
    printf("1. Emergency\n");
    printf("2. Normal\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter Patient ID to treat: ");
    scanf("%d", &id);

    struct Patient *temp = head, *prev = NULL;

    while (temp != NULL) {
        if (temp->id == id &&
           ((choice == 1 && strcmp(temp->priority, "Emergency") == 0) ||
            (choice == 2 && strcmp(temp->priority, "Normal") == 0)))
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            currentPatient = temp;

            printf("\nTreating Patient:\n");
            printf("ID: %d\nName: %s\nAge: %d\nProblem: %s\nPriority: %s\n",
                   temp->id, temp->name, temp->age, temp->problem, temp->priority);
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nNo patient found with that ID and category.\n");
}


// ---------------------- SHOW CURRENTLY TREATED -------------------------
void showCurrentPatient() {
    if (currentPatient == NULL) {
        printf("\nNo patient is being treated currently.\n");
        return;
    }

    printf("\n--- Currently Treated Patient ---\n");
    printf("ID: %d\nName: %s\nAge: %d\nProblem: %s\nPriority: %s\n",
           currentPatient->id, currentPatient->name, currentPatient->age,
           currentPatient->problem, currentPatient->priority);
}


// ---------------------- SEARCH PATIENT -------------------------
void searchPatient() {
    if (head == NULL) {
        printf("\nNo patients available.\n");
        return;
    }

    int id;
    printf("Enter Patient ID to search: ");
    scanf("%d", &id);

    struct Patient *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nPatient Found!\n");
            printf("ID: %d\nName: %s\nAge: %d\nProblem: %s\nPriority: %s\n",
                    temp->id, temp->name, temp->age, temp->problem, temp->priority);
            return;
        }
        temp = temp->next;
    }

    printf("\nPatient NOT found!\n");
}


// ---------------------- COUNT PATIENTS -------------------------
void countPatients() {
    int count = 0;
    struct Patient *temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    printf("\nTotal Patients Waiting: %d\n", count);
}


// ---------------------- DISPLAY ALL PATIENTS -------------------------
void displayPatients() {
    if (head == NULL) {
        printf("\nNo patients in the list.\n");
        return;
    }

    struct Patient *temp = head;

    printf("\n--- Patient List ---\n");

    while (temp != NULL) {
        printf("\nID: %d\nName: %s\nAge: %d\nProblem: %s\nPriority: %s\n",
                temp->id, temp->name, temp->age, temp->problem, temp->priority);
        temp = temp->next;
    }
}


// ---------------------- SAVE TO FILE ON EXIT -------------------------
void exportToFile() {
    FILE *fp = fopen("patients.txt", "w");  // rewrite entire database

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Patient *temp = head;
    while (temp != NULL) {
        fprintf(fp, "ID: %d\nName: %s\nAge: %d\nProblem: %s\nPriority: %s\n\n",
                temp->id, temp->name, temp->age, temp->problem, temp->priority);
        temp = temp->next;
    }

    fclose(fp);

    printf("\nDatabase saved successfully to patients.txt!\n");
}


// ---------------------- MAIN MENU -------------------------
int main() {
    loadFromFile();   // Load saved patients

    int choice;

    while (1) {
        printf("\n===== HOSPITAL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Normal Patient\n");
        printf("2. Add Emergency Patient\n");
        printf("3. Treat Patient (Choose Emergency/Normal + ID)\n");
        printf("4. Show Currently Treated Patient\n");
        printf("5. Search Patient by ID\n");
        printf("6. Count Patients\n");
        printf("7. Display All Patients\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: addEmergencyPatient(); break;
            case 3: treatPatient(); break;
            case 4: showCurrentPatient(); break;
            case 5: searchPatient(); break;
            case 6: countPatients(); break;
            case 7: displayPatients(); break;
            case 8: exportToFile(); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
}
