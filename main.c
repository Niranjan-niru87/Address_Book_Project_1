#include<stdio.h>
#include"addressbook.h"

// Reads a valid integer from the main menu.
static int read_main_choice(int *choice)
{
    char input[32];
    char extra;

    printf("Enter your choice: ");
    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        return 0;
    }
    return sscanf(input, "%d %c", choice, &extra) == 1;
}

// Runs the address book menu until the user chooses exit.
int main()
{
    struct AddressBook addressbook;
    addressbook.contactCount = 0;
    pull_file_data(&addressbook,"database.csv");
    int choice;
    while(1)
    {
        printf("\nAddress book menu:\n");
        printf("1. Add contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. List all contacts\n");
        printf("5. Delete contact\n");
        printf("6. Save and exit\n");
        if (!read_main_choice(&choice))
        {
            printf("Invalid choice. Choose a number from 1 to 6\n");
            continue;
        }
        switch(choice)
        {
            case 1:add_contact(&addressbook);
            break;
            case 2:search_contact(&addressbook);
            break;
            case 3:edit_contact(&addressbook);
            break;
            case 4:list_contact(&addressbook);
            break;
            case 5:delete_contact(&addressbook);
            break;
            case 6:push_data_to_file(&addressbook,"database.csv");
            return 0;
            default:
            printf("Invalid choice. Choose a number from 1 to 6\n");
        }
    }
    return 0;
}