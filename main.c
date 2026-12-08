/*
    Name         : Katherapalli Hari Prasad Reddy
    Batch ID     : 26018F
    Project Name : AddressBook Management System
    Description  : 
                    ---> Developed a simple Address Book application in C.
                    ---> Added features to add, search, edit, and delete contacts.
                    ---> Used structures and file handling to store contact details.
                    ---> Implemented input validation for names, phone numbers, and email IDs.

*/

#include <stdio.h>
#include <string.h>
#include "contact.h"

int main() {
    int choice;
    char search[100];
    int found=0;
    AddressBook addressBook; // Declare the AddressBook structure variable
    initialize(&addressBook); // Initialize the address book
    do {
        // Display the main menu
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        // Read the user's menu choice
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        
        switch (choice) {
            case 1:
                // Create a new contact
                createContact(&addressBook);
                break;
            case 2:
                printf("Search the contacts\n");
                printf("1. Search by name\n");
                printf("2. Search by phone\n");
                printf("3. Search by email\n");
                printf("4. Exit\n");
                printf("Enter your choice\n");

                int searchChoice;
                scanf("%d", &searchChoice); // Read search option
                // Validate the search option 
                if(searchChoice >= 1 && searchChoice <=3)
                {
                    searchContact(&addressBook, searchChoice);
                }
                else if(searchChoice == 4)
                {
                    printf("Return to the main menu.....\n");
                }
                else
                {
                    printf("Invalid.... Please try again..\n"); // Display invalid choice message
                }
                break;
            case 3:
                // Display edit options
                printf("Edit the contacts\n");
                printf("1. Edit by name\n");
                printf("2. Edit by phone\n");
                printf("3. Edit by email\n");
                printf("4. Exit\n");
                printf("Enter your choice\n");
                int editChoice;
                scanf("%d", &editChoice); // Read edit option 
                // Validate the edit option 
                if(editChoice>=1 && editChoice<=3)
                {
                    editContact(&addressBook, editChoice);
                }
                else if(editChoice == 4)
                {
                    printf("Return to the main menu.....\n");
                }
                else
                {
                    printf("Invalid.... Please try again..\n");  // Display invalid choice message
                }
                break;
            case 4:
                // Display delete options
                printf("Delete the Contacts:\n");
                printf("1. Delete by name\n");
                printf("2. Delete by phone\n");
                printf("3. Delete by email\n");
                printf("4. Exit\n");
                printf("Enter your choice: ");
                int deleteChoice;
                scanf("%d", &deleteChoice); // Read delete option
                // Validate the delete option
                if(deleteChoice >= 1 && deleteChoice <=3)
                {
                    deleteContact(&addressBook, deleteChoice);
                }
                else if(deleteChoice == 4)
                {
                    printf("Return to the main menu.....\n");
                }
                else
                {
                    printf("Invalid.... Please try again..\n"); // Display invalid choice message 
                }
                break;
            case 5:
                // Display list options
                printf("List the Contacts:\n");
                printf("1. List by name\n");
                printf("2. List by phone\n");
                printf("3. List by email\n");
                printf("4. List by all\n");
                printf("5. Exit\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice); // Read list option
                // Validate the list option 
                if(sortChoice >= 1 && sortChoice <=4)
                {
                    listContacts(&addressBook, sortChoice);
                }
                else if(sortChoice == 5)
                {
                    printf("Return to the main menu.....\n");
                }
                else
                {
                    printf("Invalid.... Please try again..\n"); // Display invalid choice message
                }
                break;
            case 6:
                // Save contacts and exit the program
                printf("Saving and Exiting...\n");
                saveAndExit(&addressBook);
                break;
            default:
                // Handle invalid main menu choice
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6); // Continue until the user selects exit
    
       return 0; // End the program
}
