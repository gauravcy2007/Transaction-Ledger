#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define ID_LENGTH 5
typedef struct trxn_node { 
    char account_id[ID_LENGTH]; // alphanumeric
    bool trxn_type; // 1 = credit 0 = debit
    int trxn_amount;
    struct trxn_node *next;
}trxn_node;
void new_trxn();
int fetch_balance(char account_id[5]);
void read_ledger();
int main(){
    printf("Welcom to the ledger terminal !!!\n");
    int option;
    char key[ID_LENGTH];
    trxn_node *head = NULL;
    while(1)
    {
        printf("\nPlease choose options from menu to append and calculate the ledger\n");
        printf("1 = Append new trxn\n");
        printf("2 = Calculate balance of a account\n");
        printf("3 = Read full ledger\n");
        printf("4 = EXIT\n");

        scanf("%d",&option);
        switch (option)
        {
            case 1 :
                new_trxn();
            break;
            case 2 :
                printf("Enter the account ID");
                fgets(key,ID_LENGTH,stdin);
                printf("\nID = %s Balance = %d",key,fetch_balance(key));
            break;
            case 3 :
                printf("Full ledger history");
                read_ledger();
            break;
            case 4 :
                printf("Closing the ledger terminal ...\n");
                return 0; 
            default :
                printf("Wrong option !!!");
            break;
        }
    }
    return 0;
}
void new_trxn()
{

}
int fetch_balance(char account_id[5])
{
    return 0;
}
void read_ledger()
{

}
