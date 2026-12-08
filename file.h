#ifndef FILE_H
#define FILE_H

#include "contact.h"

void saveContactsToFile(AddressBook *addressBook); // Save contacts to the CSV file

void loadContactsFromFile(AddressBook *addressBook); // Load the contacts from the CSV file

#endif
