#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Customer {
    int accNo;
    char name[50];
    float balance;
    struct Customer *next;
};

struct Customer *head = NULL;

// ✅ Create Customer
struct Customer* createCustomer(int accNo, char name[], float balance) {
    struct Customer *newNode = (struct Customer*)malloc(sizeof(struct Customer));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(0);
    }

    newNode->accNo = accNo;
    strcpy(newNode->name, name);
    newNode->balance = balance;
    newNode->next = NULL;

    return newNode;
}

// ✅ Load from file
void loadFromFile() {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return;

    int accNo;
    char name[50];
    float balance;

    while (fscanf(fp, "%d %49s %f", &accNo, name, &balance) == 3) {
        struct Customer *newNode = createCustomer(accNo, name, balance);
        newNode->next = head;
        head = newNode;
    }

    fclose(fp);
}

// ✅ Save to file
void saveToFile() {
    FILE *fp = fopen("data.txt", "w");
    struct Customer *temp = head;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    while (temp != NULL) {
        fprintf(fp, "%d %s %.2f\n", temp->accNo, temp->name, temp->balance);
        temp = temp->next;
    }

    fclose(fp);
}

// ✅ Add Customer
void addCustomer() {
    int accNo;
    char name[50];
    float balance;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Name (no spaces): ");
    scanf("%49s", name);

    printf("Enter Balance: ");
    scanf("%f", &balance);

    struct Customer *newNode = createCustomer(accNo, name, balance);
    newNode->next = head;
    head = newNode;

    saveToFile();

    printf("✅ Customer Added Successfully!\n");
}

// ✅ Display
void displayCustomers() {
    struct Customer *temp = head;

    if (temp == NULL) {
        printf("No Records Found!\n");
        return;
    }

    printf("\n--- Customer List ---\n");
    while (temp != NULL) {
        printf("AccNo: %d | Name: %s | Balance: %.2f\n",
               temp->accNo, temp->name, temp->balance);
        temp = temp->next;
    }
}

// ✅ Search
void searchCustomer() {
    int accNo;
    printf("Enter Account Number to Search: ");
    scanf("%d", &accNo);

    struct Customer *temp = head;

    while (temp != NULL) {
        if (temp->accNo == accNo) {
            printf("Found: %d %s %.2f\n",
                   temp->accNo, temp->name, temp->balance);
            return;
        }
        temp = temp->next;
    }

    printf("❌ Customer Not Found!\n");
}

// ✅ Update
void updateCustomer() {
    int accNo;
    printf("Enter Account Number to Update: ");
    scanf("%d", &accNo);

    struct Customer *temp = head;

    while (temp != NULL) {
        if (temp->accNo == accNo) {
            printf("Enter New Name: ");
            scanf("%49s", temp->name);

            printf("Enter New Balance: ");
            scanf("%f", &temp->balance);

            saveToFile();

            printf("✅ Updated Successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("❌ Customer Not Found!\n");
}

// ✅ Delete
void deleteCustomer() {
    int accNo;
    printf("Enter Account Number to Delete: ");
    scanf("%d", &accNo);

    struct Customer *temp = head, *prev = NULL;

    while (temp != NULL) {
        if (temp->accNo == accNo) {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            saveToFile();

            printf("✅ Deleted Successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("❌ Customer Not Found!\n");
}

// ✅ Transaction
void transaction() {
    int accNo, choice;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    struct Customer *temp = head;

    while (temp != NULL) {
        if (temp->accNo == accNo) {
            printf("1. Deposit\n2. Withdraw\nChoose: ");
            scanf("%d", &choice);

            printf("Enter Amount: ");
            scanf("%f", &amount);

            if (choice == 1) {
                temp->balance += amount;
                printf("✅ Deposited Successfully!\n");
            } else if (choice == 2) {
                if (temp->balance >= amount) {
                    temp->balance -= amount;
                    printf("✅ Withdrawn Successfully!\n");
                } else {
                    printf("❌ Insufficient Balance!\n");
                }
            } else {
                printf("Invalid choice!\n");
            }

            saveToFile();
            return;
        }
        temp = temp->next;
    }

    printf("❌ Customer Not Found!\n");
}

// ✅ MAIN
int main() {
    int choice;

    loadFromFile();

    do {
        printf("\n--- Bank Management System ---\n");
        printf("1. Add Customer\n");
        printf("2. Display Customers\n");
        printf("3. Search Customer\n");
        printf("4. Update Customer\n");
        printf("5. Delete Customer\n");
        printf("6. Deposit/Withdraw\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addCustomer(); break;
            case 2: displayCustomers(); break;
            case 3: searchCustomer(); break;
            case 4: updateCustomer(); break;
            case 5: deleteCustomer(); break;
            case 6: transaction(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (choice != 7);

    return 0;
}