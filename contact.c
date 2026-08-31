#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>

int validate_name(char *);
int validate_phone(char *);
int validate_email(char *);
void search_name(AddressBook *);
void search_phone(AddressBook *);
void search_email(AddressBook *);
void editContact(AddressBook *addressBook);

void search_name_edit(AddressBook *addressBook);
void search_phone_edit(AddressBook *addressBook);
void search_email_edit(AddressBook *addressBook);

void edit_name(int index, AddressBook *addressBook);
void edit_phone(int index, AddressBook *addressBook);
void edit_email(int index, AddressBook *addressBook);

int validate_name(char *name);
int validate_phone(char *phone);
int validate_email(char *email);
void search_name_delet(AddressBook *addressBook);
void search_phone_delet(AddressBook *addressBook);
void search_email_delet(AddressBook *addressBook);
void delet(int i, AddressBook *addressBook);
void listContacts(AddressBook *addressBook)   //, int sortCriteria 
{
    printf("Name\tPhone number\tEmail ID\n");
    // Sort contacts based on the chosen criteria
    for(int i=0;i< addressBook -> contactCount;i++)
    {
        printf("%s\t%s\t %s\n",addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
    }
    printf("Total = %d\n",addressBook->contactCount);
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
 {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	// Define the logic to create a Contacts 

        static int flag=0;
        if(flag==0)
        {
            printf("Enter the name:\n");
            scanf(" %[^\n]",addressBook -> contacts[addressBook ->contactCount].name);
            int ret1=validate_name(addressBook ->contacts[addressBook ->contactCount].name);
            if(ret1==0)
            {
                flag++;
            }
            else
            {
                printf("Invalid name, please enter valid name...!\n");
                return;
            }
        }
        if(flag==1)
        {
            printf("Enter the mobile number: ");
            scanf(" %[^\n]",addressBook -> contacts[addressBook ->contactCount].phone);
            int ret2=validate_phone(addressBook ->contacts[addressBook ->contactCount].phone);
            if(ret2==0)
            {
                flag++;
            }
            else
            {
                printf("Invalid Mobile number, please enter valid mobile number...!\n");
                return;
            }

        }
        if(flag==2)
        {
            printf("Enter email id : ");
            scanf(" %[^\n]",addressBook -> contacts[addressBook ->contactCount].email);
            int ret3=validate_email(addressBook ->contacts[addressBook ->contactCount].email);
            if(ret3==0)
            {
                printf("Contact created Successfully.\n");
                flag=0;
                addressBook ->contactCount++;
            }
            else
            {
                printf("Invalid email...please enter valid email...!\n");
                return;
            }
        }
}

void searchContact(AddressBook *addressBook) 
{
    int num;
    printf("Enter 1 to search by name\nEnter 2 tow search by Mobile number\nEnter 3 to search by email\n");
    scanf("%d",&num);
    if(num==1)
    {
        search_name(addressBook);
    }
    else if(num==2)
    {
        search_phone(addressBook);
    }
    else if(num==3)
    {
        search_email(addressBook);
    }
    else{
        printf("Enter valid choice\n");
        return;
    }
    
    /* Define the logic for search */
}

void editContact(AddressBook *addressBook)
{
    
    printf("1> Search the Contact\n");
    printf("1 for search by name\n");
    printf("2 for search by mobile number\n");
    printf("3 for search by email\n");
    int i;
    scanf("%d",&i);
    switch(i)
    {
        case 1: search_name_edit(addressBook);
            break;
        case 2: search_phone_edit(addressBook);
            break;
        case 3: search_email_edit(addressBook);
            break;
        default: printf("select correct choice...!");
            return;

    }
	/* Define the logic for Editcontact */
 
}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int i;
    printf("Press 1 to search by Name\n");
    printf("Press 2 to search by Phone\n");
    printf("Press 3 to search by Email\n");
    scanf("%d",&i);
    switch(i)
    {
        case 1: search_name_delet(addressBook);
            break;
        case 2: search_phone_delet(addressBook);
            break;
        case 3: search_email_delet(addressBook);
            break;
        default: printf("select correct choice...!");
            return;
    }
}

int validate_name(char *str)
{
    int flag2=0;
    for(int i=0;str[i]!=0;i++)
    {
       
        if((isalpha(str[i])) || (str[i]==' '))
        {
            continue;
        }
        else
        {
            flag2=1;
            break;
        }
    }
    return flag2;
}
int validate_phone(char *str)
{
    int count=strlen(str);
    if(count==10)
    {
        if(str[0]>'5')
        {
            for(int i=0;str[i]!=0;i++)
            {
                if(isdigit(str[i])==0)
                {
                    printf("Invalid Mobile number...");
                    return 1;
                }
            }
            
        }
        else
        {
            return 1;
        }
        
    }
    else
    {
        return 1;
    }
    return 0;

}
int validate_email(char *str)
{
    int length=strlen(str);
    int at_position=-1;
    int dot_position=-1;
    for(int i=0;str[i]!=0;i++)
    {
        if(str[i]==' ')
        {
           // printf("Invalid Email...!\n");
            return 1;
        }
    }
    int count=0;
    for(int i=0;str[i]!=0;i++)
    {
        if(str[i]=='@')
        {
            count++;
            at_position=i;
            if(count>1)
            {
                 printf("Invalid Email...!\n");
                return 1;
            }
        }
    }
    count =0;
    for(int i=0;str[i]!=0;i++)
    {
        if(str[i]=='.')
        {
            count++;
            dot_position=i;
            
        }
    }
    if(count==0)
    {
        printf("Invalid Email...!\n");
        return 1;
    }
    char email[]=".com";
    
    if(!(strstr(str,email)))
    {
        printf("Invalid Email...!\n");
        return 1;
    }
    if(str[0]=='@'|| str[0]=='.'||str[length-1]=='@'||str[length-1]=='.')
    {
        printf("Invalid email...!");
        return 1;
    }
    int flagbit=0;
    for(int j=0;j<at_position;j++)
    {
        
        if(!(islower(str[j]) || isdigit(str[j])))
        {
            flagbit++;
        }
        
    }
    if(flagbit>0)
    {
        printf("Invalide email...!");
        return 1;
    }

    return 0;

    

}
void search_name(AddressBook *addressBook)
{
    int j=1;
    char name[100];
    printf("Enter the name to search: ");
    scanf(" %[^\n]",name);
    printf("Sr.No\tName\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {
       
       // char *ret = strcasestr(name,addressBook ->contacts[i].name);
        if((strcasestr(addressBook ->contacts[i].name,name)))
        { 
            printf("%d\t%s\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            j++;

        }

        
    }
}
void search_phone(AddressBook *addressBook)
{
    int j=1;
    char phone[100];
    printf("Enter the Mobile number to search: ");
    scanf(" %[^\n]",phone);
    printf("Sr.No\tName\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {
        char * ret = strstr(addressBook ->contacts[i].phone,phone);
        if(ret==0)
        {
            printf("%d\t%s\t%s\t%s\t",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            j++;

        }
    }

}
void search_email(AddressBook *addressBook)
{
    int j=1;
    char email[100];
    printf("Enter the email to search: ");
    scanf(" %[^\n]",email);
    int ret=validate_email(email);
    if(ret==0)
    {
        printf("Sr.No\tName\tMobile No.\tEmail.id\n");
        for(int i=0;i< addressBook ->contactCount;i++)
        {
            int ret = strcmp(email,addressBook ->contacts[i].email);
           if(ret==0)
            {
                printf("%d\t%s\t%s\t%s\t",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
                j++;
            }
        }

    }
    else
    {
        printf("Invalid email...\n");
        return;
    }
    

}
void search_name_edit(AddressBook *addressBook)
{
    int j=1;
    char name[100];
    int arr[100];
    int selected;
    printf("Enter the name to search: ");
    scanf(" %[^\n]",name);
    printf("Sr.No\tName\t\t\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {
       
       // char *ret = strcasestr(name,addressBook ->contacts[i].name);
        if((strcasestr(addressBook ->contacts[i].name,name)))
        {
            printf("%d\t%s\t\t\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            arr[j-1]=i;
            j++;

        }
    }
    if(j == 1)
    {
        printf("Contact not found\n");
        return;
    }
    printf("Enter Sr.No of contact to edit: ");
    scanf("%d", &selected);
    if(selected < 1 || selected >= j)
    {
        printf("Invalid Sr.No\n");
        return;
    }
    int index = arr[selected - 1];

    int s;

    printf("Press 1 to edit name\n");
    printf("Press 2 to edit phone number\n");
    printf("Press 3 to edit email\n");
    scanf("%d", &s);
       
    switch(s)
    {
        case 1: edit_name(index,addressBook);
            break;
        case 2: edit_phone(index,addressBook);
            break;
        case 3: edit_email(index,addressBook);
            break;
        default:
            printf("Invalid Choice...!");
            return;
    }
}
void search_phone_edit(AddressBook *addressBook)
{
    int j=1;
    char phone[100];
    int arr[100];
    int selected;
    printf("Enter the Phone Number to search: ");
    scanf(" %[^\n]",phone);
    printf("Sr.No\tName\t\t\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {
       
       // char *ret = strcasestr(name,addressBook ->contacts[i].name);
        if((strstr(addressBook ->contacts[i].phone,phone)))
        {
            printf("%d\t%s\t\t\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            arr[j-1]=i;
            j++;

        }
        /*if(j == 1)
        {
            printf("Contact not found\n");
            return;
        }
        printf("Enter Sr.No of contact to edit: ");
        scanf("%d", &selected);
        if(selected < 1 || selected >= j)
        {
            printf("Invalid Sr.No\n");
            return;
        }
        int index = arr[selected - 1];

        int s;

        printf("Press 1 to edit name\n");
        printf("Press 2 to edit phone number\n");
        printf("Press 3 to edit email\n");
        scanf("%d", &s);
       
        switch(s)
        {
            case 1: edit_name(index,addressBook);
                break;
            case 2: edit_phone(index,addressBook);
                break;
            case 3: edit_email(index,addressBook);
                break;
            default:
                printf("Invalid Choice...!");
                return;
        }*/

        
    }
    if(j == 1)
    {
        printf("Contact not found\n");
        return;
    }
    printf("Enter Sr.No of contact to edit: ");
    scanf("%d", &selected);
    if(selected < 1 || selected >= j)
    {
        printf("Invalid Sr.No\n");
        return;
    }
    int index = arr[selected - 1];

    int s;

    printf("Press 1 to edit name\n");
    printf("Press 2 to edit phone number\n");
    printf("Press 3 to edit email\n");
    scanf("%d", &s);
       
    switch(s)
    {
        case 1: edit_name(index,addressBook);
            break;
        case 2: edit_phone(index,addressBook);
            break;
        case 3: edit_email(index,addressBook);
            break;
        default:
            printf("Invalid Choice...!");
            return;
    }
}
void search_email_edit(AddressBook *addressBook)
{
    int j=1;
    char email[100];
    int arr[100];
    int selected;
    printf("Enter the email to search: ");
    scanf(" %[^\n]",email);
    printf("Sr.No\tName\t\t\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {
       
       // char *ret = strcasestr(name,addressBook ->contacts[i].name);
        if((strcasestr(email,addressBook ->contacts[i].email)))
        {
            printf("%d\t%s\t\t\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            arr[j-1]=i;
            j++;

        }
        /*if(j == 1)
        {
            printf("Contact not found\n");
            return;
        }
        printf("Enter Sr.No of contact to edit: ");
        scanf("%d", &selected);
        if(selected < 1 || selected >= j)
        {
            printf("Invalid Sr.No\n");
            return;
        }
        int index = arr[selected - 1];

        int s;

        printf("Press 1 to edit name\n");
        printf("Press 2 to edit phone number\n");
        printf("Press 3 to edit email\n");
        scanf("%d", &s);
       
        switch(s)
        {
            case 1: edit_name(index,addressBook);
                break;
            case 2: edit_phone(index,addressBook);
                break;
            case 3: edit_email(index,addressBook);
                break;
            default:
                printf("Invalid Choice...!");
                return;
        }*/

        
    }
    if(j == 1)
    {
        printf("Contact not found\n");
        return;
    }
    printf("Enter Sr.No of contact to edit: ");
    scanf("%d", &selected);
    if(selected < 1 || selected >= j)
    {
        printf("Invalid Sr.No\n");
        return;
    }
    int index = arr[selected - 1];

    int s;

    printf("Press 1 to edit name\n");
    printf("Press 2 to edit phone number\n");
    printf("Press 3 to edit email\n");
    scanf("%d", &s);
       
    switch(s)
    {
        case 1: edit_name(index,addressBook);
            break;
        case 2: edit_phone(index,addressBook);
            break;
        case 3: edit_email(index,addressBook);
            break;
        default:
            printf("Invalid Choice...!");
        return;
    }
}
void edit_name(int index, AddressBook *addressBook)
{
    char new_name[100];

    printf("Enter new name: ");
    scanf(" %[^\n]", new_name);

    if(validate_name(new_name)==0)
    {
        strcpy(addressBook->contacts[index].name, new_name);
        printf("Name updated successfully!\n");
    }
    else
    {
        printf("Invalid name!\n");
    }
}
void edit_phone(int index, AddressBook *addressBook)
{
    char new_phone[100];

    printf("Enter new phone number: ");
    scanf(" %[^\n]", new_phone);

    if(validate_phone(new_phone)==0)
    {
        strcpy(addressBook->contacts[index].phone, new_phone);
        printf("Phone number updated successfully!\n");
    }
    else
    {
        printf("Invalid phone number!\n");
    }
}
void edit_email(int index, AddressBook *addressBook)
{
    char new_email[100];

    printf("Enter new email: ");
    scanf(" %[^\n]", new_email);

    if(validate_email(new_email)==0)
    {
        strcpy(addressBook->contacts[index].email, new_email);
        printf("Email updated successfully!\n");
    }
    else
    {
        printf("Invalid email!\n");
    }
}
void search_name_delet(AddressBook *addressBook)
{
    int j=1;
    char name[100];
    int arr[100];
    int selected;
    printf("Enter the name to search: ");
    scanf(" %[^\n]",name);
    printf("Sr.No\tName\t\t\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {
       
       // char *ret = strcasestr(name,addressBook ->contacts[i].name);
        if((strcasestr(addressBook ->contacts[i].name,name)))
        {
            printf("%d\t%s\t\t\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            arr[j-1]=i;
            j++;

        }
        /*if(j == 1)
        {
            printf("Contact not found\n");
           // return;
        }
        printf("Enter Sr.No of contact to delet: ");
        scanf("%d", &selected);
        if(selected < 1 || selected >= j)
        {
            printf("Invalid Sr.No\n");
            return;
        }
        int index = arr[selected - 1];

        delet(index,addressBook);*/

        
    }
    if(j == 1)
    {
    printf("Contact not found\n");
            return;
    }
    printf("Enter Sr.No of contact to delet: ");
    scanf("%d", &selected);
    if(selected < 1 || selected >= j)
    {
        printf("Invalid Sr.No\n");
        return;
    }
    int index = arr[selected - 1];

    delet(index,addressBook);
}
void search_phone_delet(AddressBook *addressBook)
{
    int j=1;
    char phone[100];
    int arr[100];
    int selected;
    printf("Enter the Phone number to search: ");
    scanf(" %[^\n]",phone);
    printf("Sr.No\tName\t\t\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {   
        if((strstr(addressBook ->contacts[i].phone,phone)))
        {
            printf("%d\t%s\t\t\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            arr[j-1]=i;
            j++;

        }        
    }
    if(j == 1)
    {
    printf("Contact not found\n");
            return;
    }
    printf("Enter Sr.No of contact to delet: ");
    scanf("%d", &selected);
    if(selected < 1 || selected >= j)
    {
        printf("Invalid Sr.No\n");
        return;
    }
    int index = arr[selected - 1];

    delet(index,addressBook);
}
void search_email_delet(AddressBook *addressBook)
{
    int j=1;
    char email[100];
    int arr[100];
    int selected;
    printf("Enter the email to search: ");
    scanf(" %[^\n]",email);
    printf("Sr.No\tName\t\t\tMobile No.\tEmail.id\n");
    for(int i=0;i< addressBook ->contactCount;i++)
    {   
        if((strstr(addressBook ->contacts[i].email,email)))
        {
            printf("%d\t%s\t\t\t%s\t%s\n",j, addressBook->contacts[i].name,addressBook-> contacts[i].phone,addressBook->contacts[i].email);
            arr[j-1]=i;
            j++;

        }        
    }
    if(j == 1)
    {
    printf("Contact not found\n");
            return;
    }
    printf("Enter Sr.No of contact to delet: ");
    scanf("%d", &selected);
    if(selected < 1 || selected >= j)
    {
        printf("Invalid Sr.No\n");
        return;
    }
    int index = arr[selected - 1];

    delet(index,addressBook);
}
void delet(int i,AddressBook *addressBook)
{
    for(int j=i;j<addressBook->contactCount-1;j++)
    {
       addressBook->contacts[j] = addressBook->contacts[j+1];
    }
    addressBook->contactCount--;
    printf("Contact deleted successfully\n");
}