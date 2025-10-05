#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "database.txt"
#define MAX_NAME_LENGTH 100
#define ID_LENGTH 5

typedef struct {
    char firstName[MAX_NAME_LENGTH];
    char lastName[MAX_NAME_LENGTH];
    char id[ID_LENGTH + 1]; // 5 digits + null terminator
} Person;

void addPerson();
void findPerson();
void removePerson();
void listAllPeople();

int main() {
    int choice;

    while (1) {
        printf("1. Add Person\n");
        printf("2. Find Person\n");
        printf("3. Remove Person\n");
        printf("4. List All People\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline character

        switch (choice) {
            case 1:
                addPerson();
                break;
            case 2:
                findPerson();
                break;
            case 3:
                removePerson();
                break;
            case 4:
                listAllPeople();
                break;
            case 5:
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void addPerson() {
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("Could not open file");
        return;
    }

    Person person;
    printf("Enter first name: ");
    fgets(person.firstName, MAX_NAME_LENGTH, stdin);
    person.firstName[strcspn(person.firstName, "\n")] = '\0'; // remove newline

    printf("Enter last name: ");
    fgets(person.lastName, MAX_NAME_LENGTH, stdin);
    person.lastName[strcspn(person.lastName, "\n")] = '\0'; // remove newline

    printf("Enter ID (5 digits): ");
    fgets(person.id, ID_LENGTH + 1, stdin);
    person.id[strcspn(person.id, "\n")] = '\0'; // remove newline

    fprintf(file, "%s %s %s\n", person.firstName, person.lastName, person.id);
    fclose(file);

    printf("Person added successfully.\n");
}

void findPerson() {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char id[ID_LENGTH + 1];
    printf("Enter ID to find: ");
    fgets(id, ID_LENGTH + 1, stdin);
    id[strcspn(id, "\n")] = '\0'; // remove newline

    Person person;
    int found = 0;
    while (fscanf(file, "%s %s %s", person.firstName, person.lastName, person.id) != EOF && found != 1) {
        if (strcmp(person.id, id) == 0) {
            printf("First Name: %s\n", person.firstName);
            printf("Last Name: %s\n", person.lastName);
            printf("ID: %s\n", person.id);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Person with ID %s not found.\n", id);
    }

    fclose(file);
}

void removePerson() {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char id[ID_LENGTH + 1];
    printf("Enter ID to remove: ");
    fgets(id, ID_LENGTH + 1, stdin);
    id[strcspn(id, "\n")] = '\0'; // remove newline

    FILE *tempFile = fopen("temp.txt", "w");
    if (!tempFile) {
        perror("Could not open temporary file");
        fclose(file);
        return;
    }

    Person person;
    int found = 0;
    while (fscanf(file, "%s %s %s", person.firstName, person.lastName, person.id) != EOF) {
        if (strcmp(person.id, id) == 0) {
            found = 1;
        } else {
            fprintf(tempFile, "%s %s %s\n", person.firstName, person.lastName, person.id);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove(FILENAME);
        rename("temp.txt", FILENAME);
        printf("Person removed successfully.\n");
    } else {
        printf("Person with ID %s not found.\n", id);
        remove("temp.txt");
    }
}

void listAllPeople() {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    Person person;
    printf("First Name\tLast Name\tID\n");
    printf("-------------------------------------------------\n");
    while (fscanf(file, "%s %s %s", person.firstName, person.lastName, person.id) != EOF) {
        printf("%s\t\t%s\t\t%s\n", person.firstName, person.lastName, person.id);
    }

    fclose(file);
}
