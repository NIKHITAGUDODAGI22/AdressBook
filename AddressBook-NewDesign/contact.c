#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"

/* Function Prototypes */
int validate_name(char *name);
int validate_phone(char *phone);
int validate_email(char *email);

/* Initialize Address Book */
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

/* Save contacts and exit */
void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    printf("\nContacts saved successfully.\n");
    exit(EXIT_SUCCESS);
}

/* Name Validation */
int validate_name(char *name)
{
    if(strlen(name) < 4)
    {
        printf("Name must contain at least 4 characters.\n");
        return 0;
    }

    for(int i = 0; name[i] != '\0'; i++)
    {
        if(!(isalpha(name[i]) || name[i] == ' '))
        {
            printf("Name should contain only alphabets.\n");
            return 0;
        }
    }

    return 1;
}

/* Phone Validation */
int validate_phone(char *phone)
{
    if(strlen(phone) != 10)
    {
        printf("Phone number must contain exactly 10 digits.\n");
        return 0;
    }

    if(phone[0] < '6' || phone[0] > '9')
    {
        printf("First digit must be between 6 and 9.\n");
        return 0;
    }

    for(int i = 0; i < 10; i++)
    {
        if(!isdigit(phone[i]))
        {
            printf("Phone number should contain only digits.\n");
            return 0;
        }
    }

    return 1;
}

/* Email Validation */
int validate_email(char *email)
{
    int atCount = 0;
    int dotCount = 0;

    char *at = strchr(email, '@');
    char *dot = strrchr(email, '.');

    for(int i = 0; email[i] != '\0'; i++)
    {
        if(email[i] == '@')
            atCount++;

        else if(email[i] == '.')
            dotCount++;

        else if(!isalnum(email[i]))
        {
            printf("Only @ and . are allowed as symbols.\n");
            return 0;
        }
    }

    if(atCount != 1)
    {
        printf("Email must contain exactly one @.\n");
        return 0;
    }

    if(dotCount < 1)
    {
        printf("Email must contain at least one dot.\n");
        return 0;
    }

    if(dot < at)
    {
        printf("Dot must appear after @.\n");
        return 0;
    }

    if(dot == at + 1)
    {
        printf("Domain missing after @.\n");
        return 0;
    }

    if(strcmp(dot, ".com") != 0)
    {
        printf("Email must end with .com\n");
        return 0;
    }

    return 1;
}
/* Create a new contact */
void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is Full.\n");
        return;
    }

    int i = addressBook->contactCount;
    int attempts;

    /* Name */
    attempts = 3;
    while(attempts--)
    {
        printf("Enter Name : ");
        scanf(" %[^\n]", addressBook->contacts[i].name);

        if(validate_name(addressBook->contacts[i].name))
            break;

        if(attempts == 0)
        {
            printf("Maximum attempts exceeded.\n");
            return;
        }

        printf("Attempts left : %d\n", attempts);
    }

    /* Phone */
    attempts = 3;
    while(attempts--)
    {
        int duplicate = 0;

        printf("Enter Phone : ");
        scanf("%s", addressBook->contacts[i].phone);

        if(!validate_phone(addressBook->contacts[i].phone))
        {
            if(attempts == 0)
            {
                printf("Maximum attempts exceeded.\n");
                return;
            }

            printf("Attempts left : %d\n", attempts);
            continue;
        }

        for(int j = 0; j < addressBook->contactCount; j++)
        {
            if(strcmp(addressBook->contacts[j].phone,
                      addressBook->contacts[i].phone) == 0)
            {
                duplicate = 1;
                printf("Phone number already exists.\n");
                break;
            }
        }

        if(!duplicate)
            break;

        if(attempts == 0)
        {
            printf("Maximum attempts exceeded.\n");
            return;
        }

        printf("Attempts left : %d\n", attempts);
    }

    /* Email */
    attempts = 3;
    while(attempts--)
    {
        int duplicate = 0;

        printf("Enter Email : ");
        scanf("%s", addressBook->contacts[i].email);

        if(!validate_email(addressBook->contacts[i].email))
        {
            if(attempts == 0)
            {
                printf("Maximum attempts exceeded.\n");
                return;
            }

            printf("Attempts left : %d\n", attempts);
            continue;
        }

        for(int j = 0; j < addressBook->contactCount; j++)
        {
            if(strcmp(addressBook->contacts[j].email,
                      addressBook->contacts[i].email) == 0)
            {
                duplicate = 1;
                printf("Email already exists.\n");
                break;
            }
        }

        if(!duplicate)
            break;

        if(attempts == 0)
        {
            printf("Maximum attempts exceeded.\n");
            return;
        }

        printf("Attempts left : %d\n", attempts);
    }

    addressBook->contactCount++;

    printf("\nContact Added Successfully.\n");
}
/* Display all contacts */
void listContacts(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n");
        return;
    }

    printf("\n==========================================================================\n");
    printf("%-5s %-20s %-15s %-30s\n", "No", "Name", "Phone", "Email");
    printf("==========================================================================\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}
/* Search Contact */
void searchContact(AddressBook *addressBook)
{
    int choice;
    char key[50];
    int found = 0;

    while(1)
    {
        printf("\n========== SEARCH MENU ==========\n");
        printf("1. Search by Name\n");
        printf("2. Search by Phone\n");
        printf("3. Search by Email\n");
        printf("4. Exit\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

        if(choice == 4)
            return;

        if(choice < 1 || choice > 4)
        {
            printf("Invalid Choice.\n");
            continue;
        }

        printf("Enter Search Key : ");
        scanf(" %[^\n]", key);

        found = 0;

        printf("\n---------------------------------------------------------------\n");

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if((choice == 1 &&
                strstr(addressBook->contacts[i].name, key)) ||

               (choice == 2 &&
                strcmp(addressBook->contacts[i].phone, key) == 0) ||

               (choice == 3 &&
                strcmp(addressBook->contacts[i].email, key) == 0))
            {
                printf("%d. %s | %s | %s\n",
                       i + 1,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);

                found = 1;
            }
        }

        if(!found)
        {
            printf("No matching contact found.\n");
        }

        printf("---------------------------------------------------------------\n");
    }
}
void deleteContact(AddressBook *addressBook)
{
    char key[50];
    int index[MAX_CONTACTS];
    int count = 0;

    printf("Enter Name/Phone/Email: ");
    scanf(" %[^\n]", key);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, key) ||
           strcmp(addressBook->contacts[i].phone, key) == 0 ||
           strcmp(addressBook->contacts[i].email, key) == 0)
        {
            index[count++] = i;
            printf("%d. %s | %s | %s\n",
                   count,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    }

    if(count == 0)
    {
        printf("No contact found.\n");
        return;
    }

    int choice;

    printf("Select contact number: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > count)
    {
        printf("Invalid selection.\n");
        return;
    }

    int pos = index[choice - 1];

    char confirm;

    printf("Delete this contact? (y/n): ");
    scanf(" %c", &confirm);

    if(confirm == 'y' || confirm == 'Y')
    {
        for(int i = pos; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;

        printf("Contact deleted successfully.\n");
    }
    else
    {
        printf("Deletion cancelled.\n");
    }
}
/* Edit Contact */
void editContact(AddressBook *addressBook)
{
    int choice, option;
    char key[50];
    int index[MAX_CONTACTS];
    int count = 0;

    while(1)
    {
        printf("\n========== EDIT MENU ==========\n");
        printf("1. Search by Name\n");
        printf("2. Search by Phone\n");
        printf("3. Search by Email\n");
        printf("4. Exit\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

        if(choice == 4)
            return;

        if(choice < 1 || choice > 4)
        {
            printf("Invalid Choice.\n");
            continue;
        }

        printf("Enter Search Key : ");
        scanf(" %[^\n]", key);

        count = 0;

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if((choice == 1 && strstr(addressBook->contacts[i].name, key)) ||
               (choice == 2 && strcmp(addressBook->contacts[i].phone, key) == 0) ||
               (choice == 3 && strcmp(addressBook->contacts[i].email, key) == 0))
            {
                index[count] = i;

                printf("%d. %s | %s | %s\n",
                       count + 1,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);

                count++;
            }
        }

        if(count == 0)
        {
            printf("No matching contact found.\n");
            return;
        }

        int select;

        printf("Select Contact Number : ");
        scanf("%d", &select);

        if(select < 1 || select > count)
        {
            printf("Invalid Selection.\n");
            return;
        }

        int pos = index[select - 1];

        printf("\n1. Edit Name\n");
        printf("2. Edit Phone\n");
        printf("3. Edit Email\n");
        printf("4. Exit\n");
        printf("Enter choice : ");
        scanf("%d", &option);

        if(option == 4)
            return;

        int attempts = 3;

        switch(option)
        {
            case 1:

                while(attempts--)
                {
                    printf("Enter New Name : ");
                    scanf(" %[^\n]", addressBook->contacts[pos].name);

                    if(validate_name(addressBook->contacts[pos].name))
                    {
                        printf("Name Updated Successfully.\n");
                        return;
                    }

                    if(attempts)
                        printf("Attempts Left : %d\n", attempts);
                }

                printf("Maximum attempts exceeded.\n");
                return;

            case 2:

                while(attempts--)
                {
                    int duplicate = 0;

                    printf("Enter New Phone : ");
                    scanf("%s", addressBook->contacts[pos].phone);

                    if(!validate_phone(addressBook->contacts[pos].phone))
                    {
                        if(attempts)
                            printf("Attempts Left : %d\n", attempts);

                        continue;
                    }

                    for(int i = 0; i < addressBook->contactCount; i++)
                    {
                        if(i != pos &&
                           strcmp(addressBook->contacts[i].phone,
                                  addressBook->contacts[pos].phone) == 0)
                        {
                            duplicate = 1;
                            printf("Phone Number Already Exists.\n");
                            break;
                        }
                    }

                    if(!duplicate)
                    {
                        printf("Phone Updated Successfully.\n");
                        return;
                    }

                    if(attempts)
                        printf("Attempts Left : %d\n", attempts);
                }

                printf("Maximum attempts exceeded.\n");
                return;

            case 3:

                while(attempts--)
                {
                    int duplicate = 0;

                    printf("Enter New Email : ");
                    scanf("%s", addressBook->contacts[pos].email);

                    if(!validate_email(addressBook->contacts[pos].email))
                    {
                        if(attempts)
                            printf("Attempts Left : %d\n", attempts);

                        continue;
                    }

                    for(int i = 0; i < addressBook->contactCount; i++)
                    {
                        if(i != pos &&
                           strcmp(addressBook->contacts[i].email,
                                  addressBook->contacts[pos].email) == 0)
                        {
                            duplicate = 1;
                            printf("Email Already Exists.\n");
                            break;
                        }
                    }

                    if(!duplicate)
                    {
                        printf("Email Updated Successfully.\n");
                        return;
                    }

                    if(attempts)
                        printf("Attempts Left : %d\n", attempts);
                }

                printf("Maximum attempts exceeded.\n");
                return;

            default:
                printf("Invalid Choice.\n");
                return;
        }
    }
}