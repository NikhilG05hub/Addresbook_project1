#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contact.csv", "w");
    if (fptr == NULL)
    {
        printf("File failed to open\n");
        return;
    }
    fprintf(fptr, "#%d\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n", addressBook->contacts[i].name,
                addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contact.csv", "r");
    int count = 0;
    if (fptr == NULL)
        return;
    if (fscanf(fptr, "#%d", &count) != 1)
    {
        fclose(fptr);
        return;
    }
    for (int i = 0; i < count && i < MAX_CONTACTS; i++)
    {
        if (fscanf(fptr, " %49[^,],%19[^,],%49[^\r\n]",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email) != 3)
            break;
        addressBook->contactCount++;
    }
    fclose(fptr);
}
