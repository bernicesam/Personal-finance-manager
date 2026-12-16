
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Transaction {
    int id;
    char type[10];
    char category[30];
    char description[100];
    float amount;
};

struct Transaction t[MAX];
int count = 0;

void addTransaction();
void displayTransactions();
void calculateBalance();
void saveToFile();
void loadFromFile();

int main() {
    int choice;

    loadFromFile();

    do {
        printf("\n===== PERSONAL FINANCE MANAGER =====\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. View Transactions\n");
        printf("4. Check Balance\n");
        printf("5. Save and Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addTransaction();
                break;

            case 2:
                addTransaction();
                break;

            case 3:
                displayTransactions();
                break;

            case 4:
                calculateBalance();
                break;

            case 5:
                saveToFile();
                printf("Data saved. Goodbye!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}

void addTransaction() {
    if(count >= MAX) {
        printf("Transaction limit reached!\n");
        return;
    }

    t[count].id = count + 1;

    printf("Enter category: ");
    scanf(" %29[^\n]", t[count].category);

    printf("Enter description: ");
    scanf(" %99[^\n]", t[count].description);

    printf("Enter amount: ");
    scanf("%f", &t[count].amount);

    printf("Enter type (income/expense): ");
    scanf("%9s", t[count].type);

    count++;

    printf("Transaction added successfully!\n");
}

void displayTransactions() {
    int i;

    if(count == 0) {
        printf("No transactions found.\n");
        return;
    }

    printf("\n--- TRANSACTION HISTORY ---\n");

    for(i = 0; i < count; i++) {
        printf("\nID: %d", t[i].id);
        printf("\nType: %s", t[i].type);
        printf("\nCategory: %s", t[i].category);
        printf("\nDescription: %s", t[i].description);
        printf("\nAmount: %.2f\n", t[i].amount);
    }
}

void calculateBalance() {
    int i;
    float income = 0, expense = 0;

    for(i = 0; i < count; i++) {
        if(strcmp(t[i].type, "income") == 0)
            income += t[i].amount;
        else if(strcmp(t[i].type, "expense") == 0)
            expense += t[i].amount;
    }

    printf("\nTotal Income: %.2f", income);
    printf("\nTotal Expense: %.2f", expense);
    printf("\nCurrent Balance: %.2f\n", income - expense);
}

void saveToFile() {
    FILE *fp = fopen("transactions.dat", "wb");

    if(fp == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(t, sizeof(struct Transaction), count, fp);

    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen("transactions.dat", "rb");

    if(fp == NULL)
        return;

    fread(&count, sizeof(int), 1, fp);

    if(count < 0 || count > MAX) {
        count = 0;
        fclose(fp);
        return;
    }

    fread(t, sizeof(struct Transaction), count, fp);

    fclose(fp);
}

