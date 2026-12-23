#include"addressbook.h"

// Removes the newline character from input read with fgets.
static void trim_newline(char *str)
{
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
}

// Returns whether the user entered an affirmative delete confirmation.
static int is_yes(const char *answer)
{
    return strcmp(answer, "YES") == 0 || strcmp(answer, "yes") == 0 ||
           strcmp(answer, "Y") == 0 || strcmp(answer, "y") == 0;
}

// Reads a non-empty line and removes its trailing newline.
static int read_line(const char *prompt, char *buffer, size_t size)
{
    int character;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL)
    {
        return 0;
    }

    if (strchr(buffer, '\n') == NULL)
    {
        while ((character = getchar()) != '\n' && character != EOF)
        {
        }
    }
    trim_newline(buffer);
    return 1;
}

// Reads an integer menu choice without leaving invalid input in stdin.
static int read_integer(const char *prompt, int *value)
{
    char input[32];
    char extra;

    if (!read_line(prompt, input, sizeof(input)))
    {
        return 0;
    }
    return sscanf(input, "%d %c", value, &extra) == 1;
}

// Finds every contact matching the selected field.
static int find_matches(struct AddressBook *addressbook, int field,
                        const char *value, int matches[])
{
    int match_count = 0;

    for (int i = 0; i < addressbook->contactCount; i++)
    {
        const char *contact_value = addressbook->contacts[i].name;
        if (field == 2)
        {
            contact_value = addressbook->contacts[i].phone;
        }
        else if (field == 3)
        {
            contact_value = addressbook->contacts[i].email;
        }

        if (strcmp(contact_value, value) == 0)
        {
            matches[match_count++] = i;
        }
    }
    return match_count;
}

// Prints one contact in the common selection format.
static void print_contact(struct contact *contact)
{
    printf("Name: %s | Phone: %s | Email: %s\n",
           contact->name, contact->phone, contact->email);
}

// Lets the user choose one matching contact or exit with zero.
static int select_match(struct AddressBook *addressbook, int matches[],
                        int match_count)
{
    int selection;

    if (match_count == 1)
    {
        return matches[0];
    }

    printf("Matching contacts:\n");
    for (int i = 0; i < match_count; i++)
    {
        printf("%d. ", i + 1);
        print_contact(&addressbook->contacts[matches[i]]);
    }
    printf("0. Exit\n");

    while (1)
    {
        if (!read_integer("Select a contact: ", &selection))
        {
            printf("Invalid choice. Enter a number from 0 to %d\n", match_count);
            continue;
        }
        if (selection == 0)
        {
            return -1;
        }
        if (selection >= 1 && selection <= match_count)
        {
            return matches[selection - 1];
        }
        printf("Invalid choice. Enter a number from 0 to %d\n", match_count);
    }
}

// Displays the field-selection menu shared by edit, search, and delete.
static int choose_field(void)
{
    int choice;

    printf("1. Name\n");
    printf("2. Phone number\n");
    printf("3. Email\n");
    printf("0. Exit\n");
    if (!read_integer("Enter your choice: ", &choice) || choice < 0 || choice > 3)
    {
        printf("Invalid choice. Choose 0, 1, 2, or 3\n");
        return -1;
    }
    return choice;
}

// Validates that a name has at least four alphabetic characters.
int name_verify(char name[])
{
    if (strlen(name) < 4)
    {
        printf("Name must contain at least 4 characters\n");
        return 0;
    }

    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)name[i]))
        {
            printf("Name should contain only alphabets\n");
            return 0;
        }
    }

    return 1;
}

// Loads contact records from the CSV database.
void pull_file_data(struct AddressBook *addressbook, char *file_name)
{
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL)
    {
        printf("File not found\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp))
    {
        trim_newline(line);
        sscanf(line, "%[^,],%[^,],%s",
               addressbook->contacts[addressbook->contactCount].name,
               addressbook->contacts[addressbook->contactCount].phone,
               addressbook->contacts[addressbook->contactCount].email);
        addressbook->contactCount++;
    }

    fclose(fp);
}

// Collects, validates, and adds one contact.
void add_contact(struct AddressBook *addressbook)
{
    char input[128];

    if (addressbook->contactCount >= 100)
    {
        printf("Address book is full\n");
        return;
    }

    printf("Enter name: ");
    if (!fgets(input, sizeof(input), stdin))
    {
        return;
    }
    trim_newline(input);
    if (name_verify(input) == 0)
    {
        return;
    }
    strcpy(addressbook->contacts[addressbook->contactCount].name, input);

    printf("Enter phone number: ");
    if (!fgets(input, sizeof(input), stdin))
    {
        return;
    }
    trim_newline(input);
    if (mobile_verify(input) == 0)
    {
        return;
    }
    strcpy(addressbook->contacts[addressbook->contactCount].phone, input);

    printf("Enter email: ");
    if (!fgets(input, sizeof(input), stdin))
    {
        return;
    }
    trim_newline(input);
    strcpy(addressbook->contacts[addressbook->contactCount].email, input);
    if (gmail_verify(addressbook, addressbook->contacts[addressbook->contactCount].email) == 0)
    {
        printf("Invalid email\n");
        return;
    }

    addressbook->contactCount++;
    printf("Contact added successfully\n");
}

// Validates phone length, characters, and first-digit range.
int mobile_verify(char mobile[])
{
    int len = strlen(mobile);
    if (len != 10)
    {
        printf("Phone number must contain exactly 10 digits\n");
        return 0;
    }

    for (int i = 0; i < 10; i++)
    {
        if (isalpha((unsigned char)mobile[i]))
        {
            printf("Alphabets are not allowed in phone number\n");
            return 0;
        }
        if (!isdigit((unsigned char)mobile[i]))
        {
            printf("Symbols are not allowed in phone number\n");
            return 0;
        }
    }

    if (mobile[0] < '6' || mobile[0] > '9')
    {
        printf("First digit must be between 6 and 9\n");
        return 0;
    }

    return 1;
}

// Validates that an email ends with the supported Gmail domain.
int gmail_verify(struct AddressBook *addressbook, char gmail[])
{
    (void)addressbook;
    int len = strlen(gmail);
    if (len < 11)
    {
        return 0;
    }

    if (strcmp(gmail + len - 10, "@gmail.com") != 0)
    {
        return 0;
    }

    return 1;
}

// Searches contacts by name, phone number, or email.
void search_contact(struct AddressBook *addressbook)
{
    int choice;
    char value[128];

    while (1)
    {
        printf("Search by:\n");
        choice = choose_field();
        if (choice == 0 || choice == -1)
        {
            return;
        }

        if (!read_line("Enter search value: ", value, sizeof(value)))
        {
            return;
        }
        if (choice == 1)
        {
            search_by_name(addressbook, value);
        }
        else if (choice == 2)
        {
            search_by_phone(addressbook, value);
        }
        else
        {
            search_by_email(addressbook, value);
        }
    }
}

// Prints every contact matching a name.
void search_by_name(struct AddressBook *addressbook, char name[])
{
    int matches[100];
    int match_count = find_matches(addressbook, 1, name, matches);

    for (int i = 0; i < match_count; i++)
    {
        print_contact(&addressbook->contacts[matches[i]]);
    }
    if (match_count == 0)
    {
        printf("No matching contact found\n");
    }
}

// Prints every contact matching a phone number.
void search_by_phone(struct AddressBook *addressbook, char phone[])
{
    int matches[100];
    int match_count = find_matches(addressbook, 2, phone, matches);

    for (int i = 0; i < match_count; i++)
    {
        print_contact(&addressbook->contacts[matches[i]]);
    }
    if (match_count == 0)
    {
        printf("No matching contact found\n");
    }
}

// Prints every contact matching an email.
void search_by_email(struct AddressBook *addressbook, char email[])
{
    int matches[100];
    int match_count = find_matches(addressbook, 3, email, matches);

    for (int i = 0; i < match_count; i++)
    {
        print_contact(&addressbook->contacts[matches[i]]);
    }
    if (match_count == 0)
    {
        printf("No matching contact found\n");
    }
}

// Prints every contact in the address book.
void list_contact(struct AddressBook *addressbook)
{
    if (addressbook->contactCount == 0)
    {
        printf("Address book is empty\n");
        return;
    }

    for (int i = 0; i < addressbook->contactCount; i++)
    {
        printf("%d.%s,%s,%s\n", i + 1, addressbook->contacts[i].name,addressbook->contacts[i].phone,addressbook->contacts[i].email);
    }
}

// Selects and deletes a contact after confirmation.
void delete_contact(struct AddressBook *addressbook)
{
    char value[128];
    int matches[100];
    int choice;
    int match_count;
    int delete_pos;
    char answer[10];

    printf("Delete by:\n");
    choice = choose_field();
    if (choice <= 0)
    {
        return;
    }

    if (!read_line("Enter value to delete: ", value, sizeof(value)))
    {
        return;
    }
    match_count = find_matches(addressbook, choice, value, matches);

    if (match_count == 0)
    {
        printf("No matching contact found\n");
        return;
    }

    delete_pos = select_match(addressbook, matches, match_count);
    if (delete_pos == -1)
    {
        return;
    }

    printf("Do you want to delete this contact?\n");
    print_contact(&addressbook->contacts[delete_pos]);
    printf("Type YES to delete or NO to cancel: ");
    if (!read_line("", answer, sizeof(answer)))
    {
        return;
    }

    if (!is_yes(answer))
    {
        printf("Deletion cancelled\n");
        return;
    }

    for (int j = delete_pos; j < addressbook->contactCount - 1; j++)
    {
        addressbook->contacts[j] = addressbook->contacts[j + 1];
    }
    addressbook->contactCount--;
    printf("Contact deleted successfully\n");
}

// Selects a contact and atomically updates all validated fields.
void edit_contact(struct AddressBook *addressbook)
{
    char value[128];
    char new_name[50];
    char temp_phone[128];
    char temp_gmail[50];
    int matches[100];
    int choice;
    int match_count;
    int index;

    printf("Edit by:\n");
    choice = choose_field();
    if (choice <= 0)
    {
        return;
    }

    if (!read_line("Enter value to edit: ", value, sizeof(value)))
    {
        return;
    }
    match_count = find_matches(addressbook, choice, value, matches);

    if (match_count == 0)
    {
        printf("No matching contact found\n");
        return;
    }
    index = select_match(addressbook, matches, match_count);
    if (index == -1)
    {
        return;
    }

    if (!read_line("Enter new name: ", new_name, sizeof(new_name)))
    {
        return;
    }
    if (name_verify(new_name) == 0)
    {
        return;
    }

    if (!read_line("Enter new phone number: ", temp_phone, sizeof(temp_phone)))
    {
        return;
    }
    if (mobile_verify(temp_phone) == 0)
    {
        return;
    }

    if (!read_line("Enter new email: ", temp_gmail, sizeof(temp_gmail)))
    {
        return;
    }
    if (gmail_verify(addressbook, temp_gmail) == 0)
    {
        printf("Invalid email\n");
        return;
    }

    strcpy(addressbook->contacts[index].name, new_name);
    strcpy(addressbook->contacts[index].email, temp_gmail);
    strcpy(addressbook->contacts[index].phone, temp_phone);

    printf("Contact updated successfully\n");
}

// Saves all contact records to the CSV database.
void push_data_to_file(struct AddressBook *addressbook, char *file_name)
{
    FILE *fp = fopen(file_name, "w");
    if (fp == NULL)
    {
        printf("Unable to open file for writing\n");
        return;
    }

    for (int i = 0; i < addressbook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressbook->contacts[i].name,
                addressbook->contacts[i].phone,
                addressbook->contacts[i].email);
    }

    fclose(fp);
    printf("Saved and Existing...\n");
}
