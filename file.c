#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fptr=fopen("contact.csv","w");
    if(fptr==NULL)
    {
        printf("File failed to open\n");
        return;
    }
    fprintf(fptr,"#%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook -> contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
    }
    fclose(fptr);
  
}

void loadContactsFromFile(AddressBook *addressBook)
 {
    FILE *fpts=fopen("contact.csv","r");
    if(fpts==NULL)
    {
        printf("File failed to open\n");
        return;
    }
     fscanf(fpts,"#%d\n",&addressBook->contactCount);
    for(int i=0;i<addressBook -> contactCount;i++)
    {
        fscanf(fpts,"%[^,],%[^,],%[^\n]\n",addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
    }
    fclose(fpts);
    
}
