#include <stdio.h>
#include "contact.h"
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "w");

    if(fp == NULL)
    {
        printf("Unable to open contacts.txt\n");
        return;
    }

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "r");

    if(fp == NULL)
    {
        return;
    }

    addressBook->contactCount = 0;

    while(addressBook->contactCount < MAX_CONTACTS)
    {
        if(fscanf(fp,
                  " %49[^,],%19[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) != 3)
        {
            break;
        }

        addressBook->contactCount++;
    }

    fclose(fp);
}