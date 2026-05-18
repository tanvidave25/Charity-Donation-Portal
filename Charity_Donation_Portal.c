#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Donation {
    char name[50];
    float amount;
    char purpose[100];
    char date[15];
    struct Donation* next;
};

struct Donation* head = NULL;

// Add Donation
void addDonation() {
    struct Donation* newNode = (struct Donation*)malloc(sizeof(struct Donation));

    printf("Enter Donor Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Amount: ");
    scanf("%f", &newNode->amount);

    printf("Enter Purpose: ");
    scanf(" %[^\n]", newNode->purpose);

    printf("Enter Date (DD/MM/YYYY): ");
    scanf(" %[^\n]", newNode->date);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Donation* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    printf("Donation Added Successfully!\n");
}

// Display Donations
void displayDonations() {
    if (head == NULL) {
        printf("No donations available.\n");
        return;
    }

    struct Donation* temp = head;
    while (temp != NULL) {
        printf("\nName: %s", temp->name);
        printf("\nAmount: %.2f", temp->amount);
        printf("\nPurpose: %s", temp->purpose);
        printf("\nDate: %s\n", temp->date);
        printf("---------------------------\n");
        temp = temp->next;
    }
}

// Search Donation
void searchDonation() {
    char searchName[50];
    int found = 0;

    printf("Enter donor name to search: ");
    scanf(" %[^\n]", searchName);

    struct Donation* temp = head;

    while (temp != NULL) {
        if (strcmp(temp->name, searchName) == 0) {
            printf("\nRecord Found:");
            printf("\nName: %s", temp->name);
            printf("\nAmount: %.2f", temp->amount);
            printf("\nPurpose: %s", temp->purpose);
            printf("\nDate: %s\n", temp->date);
            found = 1;
        }
        temp = temp->next;
    }

    if (!found) {
        printf("No record found.\n");
    }
}

// Total Donation
void totalDonation() {
    float total = 0;
    struct Donation* temp = head;

    while (temp != NULL) {
        total += temp->amount;
        temp = temp->next;
    }

    printf("Total Donation Amount: %.2f\n", total);
}

// Delete Donation
void deleteDonation() {
    char name[50];

    printf("Enter donor name to delete: ");
    scanf(" %[^\n]", name);

    struct Donation *temp = head, *prev = NULL;

    if (temp != NULL && strcmp(temp->name, name) == 0) {
        head = temp->next;
        free(temp);
        printf("Record Deleted.\n");
        return;
    }

    while (temp != NULL && strcmp(temp->name, name) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Record not found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Record Deleted.\n");
}

// Sort by Amount
void sortDonations() {
    if (head == NULL) return;

    struct Donation *i, *j;
    struct Donation temp;

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->amount > j->amount) {
                temp = *i;
                *i = *j;
                *j = temp;

                // Fix next pointers after swap
                struct Donation* tempNext = i->next;
                i->next = j->next;
                j->next = tempNext;
            }
        }
    }

    printf("Donations Sorted by Amount.\n");
}

// Main Menu
int main() {
    int choice;

    while (1) {
        printf("\n===== Charity Donation Portal =====\n");
        printf("1. Add Donation\n");
        printf("2. Display Donations\n");
        printf("3. Search Donation\n");
        printf("4. Total Donation\n");
        printf("5. Delete Donation\n");
        printf("6. Sort by Amount\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addDonation(); break;
            case 2: displayDonations(); break;
            case 3: searchDonation(); break;
            case 4: totalDonation(); break;
            case 5: deleteDonation(); break;
            case 6: sortDonations(); break;
            case 7: exit(0);
            default: printf("Invalid choice.\n");
        }
    }
}