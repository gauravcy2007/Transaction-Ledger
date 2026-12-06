#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ID_LENGTH 6 // 5 characters + 1 null terminator

typedef struct trxn_node { 
    char account_id[ID_LENGTH]; // alphanumeric
    bool trxn_type; // 1 = credit, 0 = debit
    int trxn_amount;
    struct trxn_node *next;
} trxn_node;

void clear_input_buffer(void);
void new_trxn(trxn_node **head);
int fetch_balance(trxn_node *head, const char account_id[ID_LENGTH]);
void read_ledger(trxn_node *head);

int main(void) {
    printf("Welcome to the ledger terminal !!!\n");
    int option;
    char key[ID_LENGTH];
    trxn_node *head = NULL;

    while (1) {
        printf("\nPlease choose an option from the menu:\n");
        printf("1 = Append new trxn\n");
        printf("2 = Calculate balance of an account\n");
        printf("3 = Read full ledger\n");
        printf("4 = EXIT\n");
        printf("Choice: ");

        if (scanf("%d", &option) != 1) {
            clear_input_buffer();
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        clear_input_buffer(); // Consume leftover '\n'

        switch (option) {
            case 1:
                new_trxn(&head); // Pass address of head
                break;
            case 2:
                printf("Enter the account ID (5 characters): ");
                fgets(key, ID_LENGTH, stdin);
                key[strcspn(key, "\n")] = '\0';
                clear_input_buffer(); 
                printf("\nID = %s | Balance = %d\n", key, fetch_balance(head, key));
                break;
            case 3:
                printf("\n--- Full Ledger History ---\n");
                read_ledger(head);
                break;
            case 4:
                printf("Closing the ledger terminal ...\n");
                return 0; 
            default:
                printf("Wrong option !!!\n");
                break;
        }
    }
    return 0;
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void new_trxn(trxn_node **head) {
    trxn_node *temp = malloc(sizeof(trxn_node));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    int data;
    printf("Enter the account ID (5 characters): ");
    fgets(temp->account_id, ID_LENGTH, stdin);
    temp->account_id[strcspn(temp->account_id, "\n")] = '\0';
    clear_input_buffer();

    printf("Enter 1 for credit or 0 for debit: ");
    scanf("%d", &data);
    clear_input_buffer();
    temp->trxn_type = (data != 0);

    printf("Enter trxn amount: ");
    scanf("%d", &data);
    clear_input_buffer();
    temp->trxn_amount = data;
    temp->next = NULL;

    if (*head == NULL) {
        *head = temp;
    } else {
        trxn_node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = temp;
    }
}

int fetch_balance(trxn_node *head, const char account_id[ID_LENGTH]) {
    int balance = 0;
    while (head != NULL) {
        if (strcmp(account_id, head->account_id) == 0) {
            if (head->trxn_type) {
                balance += head->trxn_amount;
            } else {
                balance -= head->trxn_amount;
            }
        }
        head = head->next;
    }
    return balance;
}

void read_ledger(trxn_node *head) {
    if (head == NULL) {
        printf("Ledger is empty !!!\n");
        return;
    }
    while (head != NULL) {
        int signed_amount = head->trxn_type ? head->trxn_amount : -head->trxn_amount;
        printf("%s = %+d\n", head->account_id, signed_amount);
        head = head->next;
    }
}
