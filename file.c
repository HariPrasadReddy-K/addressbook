#include <stdio.h>
#include <string.h>
#include "file.h"

// Save all contacts from the addressbook to a CSV file
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fp = fopen("AddressBook.csv", "w");
    if (fp == NULL)
    {
        printf("Unable to open AddressBook.csv");
        return;
    } 
    // Write the contacts into the CSV file
    for(int i=0; i<addressBook->contactCount; i++) 
    {
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);    
    } 
    fclose(fp); // Closing the file
}


// Loads contacts from CSV file into the addressbook
void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE* fp = fopen("AddressBook.csv", "r");
    if(fp == NULL) // Checks whether file pointer is NULL
    {
        printf("File does not exists\n");
        return;
    }
    while (addressBook->contactCount < MAX_CONTACTS)
    {
        int index = addressBook->contactCount;
        if (fscanf(fp, "%49[^,],%19[^,],%49[^\n]\n", addressBook->contacts[index].name, addressBook->contacts[index].phone,
            addressBook->contacts[index].email) != 3)
        {
            break;
        }
        addressBook->contactCount++;
    }
    fclose(fp);    
}
