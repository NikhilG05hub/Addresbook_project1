#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    for(int i=0;i< addressBook -> contactCount;i++)
    {
        printf("Name : %s\tPhone : %s\tEmail : %s\n",addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    
   
    
        printf("Enter the name:\n");
        scanf("%[^\n]",addressBook -> contacts[contactCount].name);
        int ret=validate_name(addressBook->contacts[contactCount].name)
        if(ret==0)
        {
            printf("Enter the Mobile number:");
            scanf("%[^\n]",addressBook -> contacts[contactCount].phone);
            int ret2=validate_phone(contacts[contactCount].phone);
            if(ret2==0)
            {
                printf("Enter the email:\n");
                scanf("%[^\n]",addressBook -> contacts[contactCount].email);
            }
            }
        }
        else
        {
            printf("Plesase enter valid name:\n");
            createContact(&addressBook);
           //scanf("%[^\n]",addressBook -> contacts[contactCount].name);
            //validate(&addressBook);

        }
        `
    
    
}

void searchContact(AddressBook *addressBook) 
{
    int num;
    printf("Enter 1 to search by name\nEnter 2 tow search by Mobile number\nEnter 3 to search by email\n");
    scanf("%d\n",&num);
    if(num==1)
    {
        search_name(&addressBook);
    }
    else if(num==2)
    {
        search_phone(&addressBook);
    }
    else if(num==3)
    {
        search_email(&addressBook);
    }
    else{
        printf("Enter valid choice\n");
        searchContact(AddressBook *addressBook);
    }
    /* Define the logic for search */
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   
}
void search_name(AddressBook *addressBook)
{
    char str[50];
    printf("Enter the name:\n");
    scanf(%[^\n],str);
    for(int i=0;i<contactCount;i++)
    {
        for(int j=0;contactCount[i].name!=0;j++)
        {
            for(int r=0;str[i]!=0;i++)
            {
                //cheking each character with user entered string
            }
        }
    }
}
int validate_name(AddressBook *name)
{
    int count=strlen()
    for(int i=0;)
}