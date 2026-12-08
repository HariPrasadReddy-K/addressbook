#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100 // Maximum number of contacts

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS]; // Store all contacts
    int contactCount;  // store number of contacts
} AddressBook;


void createContact(AddressBook *addressBook);  // Create a new contact

void searchContact(AddressBook *addressBook, int searchChoice);  // Search for a contact

void editContact(AddressBook *addressBook, int editChoice); // Edit an existing contact

void deleteContact(AddressBook *addressBook, int deleteChoice); // Delete an existing contact

void listContacts(AddressBook *addressBook, int sortChoice); // Display the contacts

void initialize(AddressBook *addressBook); // Initialize the addressbook

void saveAndExit(AddressBook *addressBook); //  Save the contacts


void validateName(AddressBook *addressBook, int index); // Validate the contact name

void validatePhone(AddressBook *addressBook, int index); // Validate the contact phone number

void validateEmail(AddressBook *addressBook, int index); // Validate the contact email

void print(AddressBook *addressBook, int i); // print the contact

#endif
