# Address Book

A console-based address book in C to store and manage contacts. Contacts
are validated before they are added and are saved in a CSV file.

## Features
- Create, search, edit, delete and list contacts (name, phone, email)
- Search and select a contact by name, phone number or email
- Validation of name, phone number and email before saving
- Contacts are saved to contact.csv and loaded when the program starts

## Build and run
    gcc main.c contact.c file.c -o addressbook
    ./addressbook

## Usage
Choose an option from the menu:

    1. Create contact
    2. Search contact
    3. Edit contact
    4. Delete contact
    5. List all contacts
    6. Save contacts
    7. Exit

Use option 6 to save before exiting.

## Design
- Each contact is a structure with name, phone and email.
- The address book holds an array of up to 100 contacts and a count.
- contact.csv stores the count on the first line (#N), followed by one
  contact per line as name,phone,email.
- Files: main.c (menu), contact.c (operations and validation),
  file.c (save and load).

## Limitations
- Maximum 100 contacts.
- Commas are not allowed inside a field because of the CSV format.
