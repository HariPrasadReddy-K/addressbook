#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "contact.h"
#include "file.h"


// Displays all contacts
void listContacts(AddressBook *addressBook, int sortChoice) 
{
    // Sort contacts in ascending order
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - 1 - i; j++)
        {
            int cmp = 0;

            if (sortChoice == 1)
                cmp = strcmp(addressBook->contacts[j].name,
                             addressBook->contacts[j + 1].name);

            else if (sortChoice == 2)
                cmp = strcmp(addressBook->contacts[j].phone,
                             addressBook->contacts[j + 1].phone);

            else if (sortChoice == 3)
                cmp = strcmp(addressBook->contacts[j].email,
                             addressBook->contacts[j + 1].email);

            if (cmp > 0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
    printf("                          CONTACTS\n");
    printf("--------------------------------------------------------------------\n");
    printf("%-20s | %-15s | %-25s\n", "NAME", "PHONE-NO", "EMAIL");

    printf("--------------------------------------------------------------------\n");
    // Print each contact from the addressbook
    for(int i=0; i<addressBook->contactCount; i++)
    {
        printf("%-20s | %-15s | %-25s\n", 
                                        addressBook->contacts[i].name, 
                                        addressBook->contacts[i].phone, 
                                        addressBook->contacts[i].email);
    }
    printf("--------------------------------------------------------------------\n");
    printf("Contact displayed successfully..............\n");
}

// Initialize the addressbook and load contacts
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

// Save all the contacts to the file and exit the program
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// Validate the name enter by user before updating
void validateName(AddressBook *addressBook, int index)
{
    char name[30];
    int i;
    getchar();
    while(1)
    {
        printf("Enter name : ");
        scanf("%29[^\n]", name);
        int length = strlen(name);
        getchar();
        if(name[0]==' ')
        {
            printf("Name should not start with space\n");
            continue;
        }
        if(length<3)
        {
            printf("ERROR : Name must contain atleast 3 characters\n");
            continue;
        }
        if(name[length-1]==' ')
        {
            printf("Name should not end with a space\n");
            continue;
        }
        for(i=0; name[i]!='\0'; i++)
        {
            if(!isalpha(name[i]) && name[i]!=' ')
            {
                printf("ERROR : Name must contain only alphabets\n");
                break;
            }
            else if(name[i]==' ' && name[i+1]==' ')
            {
                printf("ERROR : Two consecutive spaces are not accepted\n");
                break;
            }
        }
        if(name[i]!='\0')
        {
            continue;
        }
        break;
    }
    // Store the validate name in the contact
    strcpy(addressBook->contacts[index].name, name);
}

// Validates the phone number before updating 
void validatePhone(AddressBook *addressBook, int index)
{
    char phone[20];
    int i;
    while (1)
    {
        printf("Enter phone number : ");
        scanf(" %19[^\n]", phone);
        if(strlen(phone) != 10)
        {
            printf("ERROR : Phone number must contain exactly 10 digits\n");
            continue;
        }
        if(phone[0] < '6' || phone[0] > '9')
        {
            printf("ERROR : first digit must be between 6 and 9\n");
            continue;
        }
        for(i=0; phone[i]!='\0'; i++)
        {
            if(!isdigit(phone[i]))
            {
                printf("ERROR : Other than digits any other character not allowed in phone number\n");
                break;
            }
        }
        if(phone[i]!='\0')
        {
            continue;
        }
        int duplicate=0;
        for(i=0; i<addressBook->contactCount; i++)
        {
            if (i !=index && (strcmp(addressBook->contacts[i].phone, phone) ==0))
            {
                duplicate=1;
                break;
            }
        }
        if(duplicate)
        {
            printf("Duplicate phone numbers were found\n");
            continue;
        }
        break;
    }
    strcpy(addressBook->contacts[index].phone, phone);
}

// Validates the email address befor updating
void validateEmail(AddressBook *addressBook, int index)
{
    char email[50];
    int i;
    while (1)
    {
        printf("Enter email : ");
        scanf(" %49[^\n]", email);
        char *symbol = strchr(email, '@');
        char *dot = strchr(email, '.');
        int length = strlen(email);
        for(i=0; email[i]!='\0'; i++)
        {               
            if (!isdigit(email[i]) && (!islower(email[i])) && email[i] != '@' && email[i] != '.')
            {
                printf("ERROR : email contains only lower case and digits\n");
                break;
            }
        }
        if(email[i]!='\0')
        {
            continue;
        }
        if(symbol==NULL)
        {
            printf("missing symbol @\n");
            continue;
        }
        if(dot == NULL)
        {
            printf("missing dot .\n");
            continue;
        }
        if(strchr(symbol+1, '@')!=NULL)
        {
            printf("multiple @ are not allowed\n");
            continue;
        }
        if(strchr(dot+1, '.')!=NULL)
        {
            printf("multiple . are not allowed\n");
            continue;
        }
        if(symbol == email)
        {
            printf("ERROR : character must be present before symbol @\n");
            continue;
        }            
        if(dot <= symbol)
        {
            printf("Dot must be present after symbol @\n");
            continue;
        }
        if(dot == symbol+1)
        {
            printf("ERROR : There must be at least one character between symbol @ and dot .\n");
            continue;
        } 
        if((length < 4) || strncmp(email+length - 4, ".com", 4)!= 0)
        {
            printf("After .com no extra spaces should be present\n");
            continue;
        }
        int duplicate=0;
        for(i=0; i<addressBook->contactCount; i++)
        {
            if (i !=index && (strcmp(addressBook->contacts[i].email, email) ==0))
            {
                duplicate=1;
                break;
            }
        }
        if(duplicate)
        {
            printf("Duplicate emails were found\n");
            continue;
        }
        break;
    }  
    strcpy(addressBook->contacts[index].email, email);
}

//  Creates a new contact by validating and storing name, phone number and email
void createContact(AddressBook *addressBook)
{ 
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full\n");
        return;
    }

    int index = addressBook->contactCount;
    validateName(addressBook, index);
    validatePhone(addressBook, index);
    validateEmail(addressBook, index);
    addressBook->contactCount++;
    printf("\n       * Contact Created Successfully! *\n");
}

//  Display a contact with index number, name, phone number and email
void print(AddressBook *addressBook, int i)
{
    printf("%-10d | %-15s | %-15s | %-25s\n", i,
                                        addressBook->contacts[i].name, 
                                        addressBook->contacts[i].phone, 
                                        addressBook->contacts[i].email);
}

// Search for contact by name, phone number and email
void searchContact(AddressBook *addressBook, int searchChoice) 
{    
    char name[20];
    char phone[20];
    char email[50];
    int flag=0;
    
    switch(searchChoice)
    {
        case 1:
            printf("Enter the name : ");
            scanf(" %19[^\n]", name);
            break;
        case 2:
            printf("Enter mobile number : ");
            scanf(" %19[^\n]", phone);
            break;
        case 3:
            printf("Enter email : ");
            scanf(" %49[^\n]", email);
            break;
    }
    printf("\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("%40s\n", "CONTACTS");
    printf("--------------------------------------------------------------------------------\n");

    printf("%-10s | %-15s | %-15s | %-25s\n", "INDEX-NO", "NAME", "PHONE-NO", "EMAIL");

    printf("--------------------------------------------------------------------------------\n");
    // Compare the enter value with every contact in the addressbook
    for (int i=0; i<addressBook->contactCount; i++)
    {
        if ((searchChoice == 1) && (strcmp(addressBook->contacts[i].name, name)==0) )
        {
            print(addressBook, i);
            flag=1;
        }
        else if ( (searchChoice == 2) && (strcmp(addressBook->contacts[i].phone, phone)==0) )
        {
            print(addressBook, i);
            flag=1;
        }
        else if ( (searchChoice == 3) && (strcmp(addressBook->contacts[i].email, email)==0) )
        {
            print(addressBook, i);
            flag=1;
        }
    }
    // Display a message when no matching contact is found
    if(!flag)
    {
        switch (searchChoice)
        {
            case 1:
                printf("No contact is found with name : %s\n", name);
                break;
            case 2:
                printf("No contact is found with phone number : %s\n", phone);
                break;
            case 3:
                printf("No contact is found with email: %s\n", email);
                break;
        }
    }
    else
    {
        printf("--------------------------------------------------------------------------------\n");
        printf("\n       * Contact Found Successfully! *\n");
    }
}

// Edit a contact by searching with name, phone number or email
void editContact(AddressBook *addressBook, int editChoice)
{
    char name[20];
    char phone[20];
    char email[50];
    int  arr[100], size=0;
    switch(editChoice)
    {
        case 1:
            printf("Enter the name : ");
            scanf(" %19[^\n]", name);
            break;
        case 2:
            printf("Enter mobile number : ");
            scanf(" %19[^\n]", phone);
            break;
        case 3:
            printf("Enter email : ");
            scanf(" %49[^\n]", email);
            break;
    }
    printf("\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("%40s\n", "CONTACTS");
    printf("--------------------------------------------------------------------------------\n");

    printf("%-10s | %-15s | %-15s | %-25s\n", "INDEX-NO", "NAME", "PHONE-NO", "EMAIL");

    printf("--------------------------------------------------------------------------------\n");
    // Find all the contacts matching the given search value
    for (int i=0; i<addressBook->contactCount; i++)
    {
        if ((editChoice == 1) && (strcmp(addressBook->contacts[i].name, name)==0) )
        {
            print(addressBook, i);
            arr[size++]=i;
        }
        else if ( (editChoice == 2) && (strcmp(addressBook->contacts[i].phone, phone)==0) )
        {
            print(addressBook, i);
            arr[size++]=i;
        }
        else if ( (editChoice == 3) && (strcmp(addressBook->contacts[i].email, email)==0) )
        {
            print(addressBook, i);
            arr[size++]=i;
        }
    }
    // Display a message if no matching contact is found
    if(size==0)
    {
        switch (editChoice)
        {
            case 1:
                printf("No contact is found with name : %s\n", name);
                break;
            case 2:
                printf("No contact is found with phone number : %s\n", phone);
                break;
            case 3:
                printf("No contact is found with email: %s\n", email);
                break;
        }
        return;
    }
    int index;
    // Select the contact directly when only one match is found
    if(size == 1)
    {
        index = arr[0];
    }
    // Asks for an index when multiple contacts have the same name
    else if(editChoice==1)
    {
        while(1)
        {
            printf("Enter an index number to edit\n");
            scanf("%d", &index);
            int flag=0;
            for(int i=0; i<size; i++)
            {
                if(arr[i]==index)
                {
                    flag=1;
                    break;
                }
            }
            if(flag)
            {
                break;
            }
            printf("Invalid input\n");
        }
    }    
    // Validate and update the selected contact
    switch (editChoice)
    {
        case 1:
            printf("New name : \n");
            validateName(addressBook, index);
            break;
        
        case 2:
            printf("New phone : \n");
            validatePhone(addressBook, index);
            break;

        case 3:
            printf("New email : \n");
            validateEmail(addressBook, index);
            break;
    }
    printf("--------------------------------------------------------------------------------\n");
    printf("\n       * Contact Updated Successfully! *\n");
}

// Delete the contact by searching with name, phone number or email
void deleteContact(AddressBook *addressBook,  int deleteChoice)
{
   char name[30];
   char phone[20];
   char email[50]; 
   int arr[100], size=0;
   switch(deleteChoice)
   {
    case 1:
        printf("Enter the name : ");
        scanf(" %29[^\n]", name);
        break;
    case 2:
        printf("Enter mobile number : ");
        scanf(" %19[^\n]", phone);
        break;
    case 3:
        printf("Enter email : ");
        scanf(" %49[^\n]", email);
        break;
   }

    printf("\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("%40s\n", "CONTACTS");
    printf("--------------------------------------------------------------------------------\n");

    printf("%-10s | %-15s | %-15s | %-25s\n", "INDEX-NO", "NAME", "PHONE-NO", "EMAIL");

    printf("--------------------------------------------------------------------------------\n");
   // Find the all contacts matching by given search value
   for(int i=0; i<addressBook->contactCount; i++)
   {
        if ((deleteChoice == 1) && (strcmp(addressBook->contacts[i].name, name)==0) )
        {
            print(addressBook, i);
            arr[size++] = i;
        }
        else if ((deleteChoice == 2) && (strcmp(addressBook->contacts[i].phone, phone)==0) )
        {
            print(addressBook, i);
            arr[size++] = i;
        }
        else if ((deleteChoice == 3) && (strcmp(addressBook->contacts[i].email, email)==0) )
        {
            print(addressBook, i);
            arr[size++] = i;
        }
    }
    // Display a message if no matching contact is found 
    if(size==0)
    {
        printf("No contact found : \n");
        return;
    }
    int index;
    // Select the contact directly when one match is found
    if(size==1)
    {
        index = arr[0];
    }
    // Asks for an index when multiple matching contacts are found
    else
    {
        while(1)
        {
            printf("Enter index number to delete:\n");
            scanf("%d", &index);
            int flag=0;
            for(int i=0; i<size; i++)
            {
                if(arr[i]==index)
                {
                    flag=1;
                    break;
                }
            }
            if(flag)
            {
                break;
            }
            printf("Invalid input...\n");
        }
    }
    // Shifts the remaining contacts to remove the selected contact
    for(int j=index; j<addressBook->contactCount-1; j++)
    {
        addressBook->contacts[j] = addressBook->contacts[j+1];
    }
    addressBook->contactCount--;
    printf("--------------------------------------------------------------------------------\n");
    printf("\n       * Contact Deleted Successfully! *\n");
}