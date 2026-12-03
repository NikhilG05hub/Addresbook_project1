#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);        //, int sortCriteria
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
int validate_name(char *);
int validate_phone(char *);
int validate_email(char *);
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


#endif
