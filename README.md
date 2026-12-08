
# 📒 Address Book Management System in C

A menu-driven, command-line Address Book Management System developed in C to efficiently manage and organize contact information. The application supports creating, searching, editing, deleting, and sorting contacts, with input validation, duplicate detection, and persistent data storage using CSV file handling.

The project demonstrates the practical implementation of structures, pointers, arrays, string manipulation, searching and sorting algorithms, file handling, and modular programming in C.

## 📌 Features

### 👤 Contact Management

- Create new contacts.
- Search contacts by name, phone number, or email address.
- Edit existing contact information.
- Delete unwanted contacts.
- Display all stored contacts in a structured tabular format.
- Handle multiple contacts with the same name using index-based selection.
- Store up to 100 contacts.

### 🔍 Searching and Sorting

**Searching — Linear Search**

Contacts can be searched using:

- Name
- Phone number
- Email address

The application traverses the contact array and compares the entered information with stored records using string comparison functions.

**Sorting — Bubble Sort**

Contacts can be displayed in ascending order based on:

- Name
- Phone number
- Email address

Bubble sort is implemented by comparing adjacent contact records and swapping them whenever necessary.

### ✅ Input Validation

The application validates contact information before creating or updating records.

**Name**

- Must contain at least three characters.
- Allows only alphabets and spaces.
- Rejects leading and trailing spaces.
- Prevents consecutive spaces.
- Rejects numbers and special characters.

**Phone Number**

- Must contain exactly 10 digits.
- Must begin with a digit between 6 and 9.
- Accepts only numeric characters.
- Prevents duplicate phone numbers.

**Email Address**

- Accepts lowercase alphabets and numeric characters along with `@` and `.`.
- Requires exactly one `@` symbol and one dot.
- Requires characters before the `@` symbol.
- Requires at least one character between the `@` symbol and the dot.
- Must end with `.com`.
- Prevents duplicate email addresses.

### 💾 Persistent Data Storage

- Automatically loads existing contacts when the application starts.
- Stores contact information in `AddressBook.csv`.
- Automatically saves contact records before exiting.
- Preserves contact information between program executions.
- Creates the CSV file during saving if it does not already exist.

### 🛡️ Data Integrity

- Prevents duplicate phone numbers and email addresses during contact creation and editing.
- Validates contact information before storing it.
- Restricts contact storage to the defined maximum capacity.
- Validates index selection when multiple matching contacts are found during deletion or name editing.
- Handles unsuccessful contact searches with appropriate messages.

## 🏗️ Project Structure

```text
Address_Book/
│
├── main.c           # Main program and interactive menu
├── contact.c        # Contact management and validation
├── contact.h        # Structures and function declarations
├── file.c           # CSV file reading and writing
├── file.h           # File handling function declarations
├── AddressBook.csv  # Persistent contact database
└── README.md        # Project documentation
```

### File Responsibilities

| File | Description |
|---|---|
| `main.c` | Controls program execution and menu-driven operations |
| `contact.c` | Implements contact management, validation, searching and sorting |
| `contact.h` | Defines contact structures, maximum capacity and function prototypes |
| `file.c` | Implements loading and saving of contact records |
| `file.h` | Declares file handling functions |
| `AddressBook.csv` | Stores contact information in CSV format |
| `README.md` | Provides project documentation |

## 🛠️ Technologies & Concepts

### Technologies

| Technology | Description |
|---|---|
| Programming Language | C |
| Compiler | GCC |
| Environment | Linux / WSL / Ubuntu |
| Data Storage | CSV File |
| Interface | Command-Line Interface (CLI) |

### C Programming Concepts

- Structures and nested structures
- Arrays of structures
- Pointers
- Structure pointers and arrow operators
- String manipulation
- Standard library functions
- File handling
- Preprocessor directives
- Header files
- Conditional statements and loops
- Input validation
- Modular programming
- Fixed-size memory allocation

### Data Structures & Algorithms

- Arrays
- Linear Search
- Bubble Sort
- Array shifting during deletion
- Duplicate detection using string comparison

## 🧠 Data Structure Design

The application uses two structures to organize and manage contact information.

### Contact Structure

```c
typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;
```

Each `Contact` structure stores the name, phone number and email address of an individual contact.

### AddressBook Structure

```c
#define MAX_CONTACTS 100

typedef struct
{
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;
```

The `AddressBook` structure maintains an array of contacts and tracks the total number of stored records.

This approach enables structured data organization and simplifies contact management operations.

## 🚀 Getting Started

### Prerequisites

Make sure the GCC compiler is installed on your system.

```bash
gcc --version
```

The application can be compiled and executed in Linux, Ubuntu, WSL and other compatible environments.

### 🔨 Compilation

Navigate to the project directory and compile all C source files using:

```bash
gcc *.c
```

This generates the default executable:

```text
a.out
```

### ▶️ Running the Application

```bash
./a.out
```

The application automatically loads previously saved contacts and displays the interactive main menu.

## 📋 Menu Options

```text
Address Book Menu:

1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit

Enter your choice:
```

### 1️⃣ Create Contact

Creates a new contact by accepting and validating the user's name, phone number and email address.

Example:

```text
Enter name : Alex
Enter phone number : 9000000000
Enter email : alex@example.com

* Contact Created Successfully! *
```

The application checks for duplicate phone numbers and email addresses before storing the contact.

### 2️⃣ Search Contact

Allows the user to search for existing contacts.

```text
Search the contacts

1. Search by name
2. Search by phone
3. Search by email
4. Exit
```

Linear search is used to identify matching records.

All matching contacts are displayed along with their corresponding index numbers.

### 3️⃣ Edit Contact

Allows the user to update an existing contact's information.

```text
Edit the contacts

1. Edit by name
2. Edit by phone
3. Edit by email
4. Exit
```

When multiple contacts have the same name, the application displays the matching records and allows the user to select the required contact using its index number.

The updated information is validated before being stored.

### 4️⃣ Delete Contact

Allows users to remove an existing contact.

```text
Delete the Contacts:

1. Delete by name
2. Delete by phone
3. Delete by email
4. Exit
```

The application identifies matching contacts and allows index-based selection when multiple matches are found.

After deletion, the remaining contacts are shifted to fill the empty position, and the contact count is decremented.

### 5️⃣ List Contacts

Displays all stored contacts with optional sorting.

```text
List the Contacts:

1. List by name
2. List by phone
3. List by email
4. List by all
5. Exit
```

Bubble sort is used to arrange contacts in ascending order according to the selected field.

Example output using illustrative contact records:

```text
                          CONTACTS
--------------------------------------------------------------------
NAME                 | PHONE-NO        | EMAIL
--------------------------------------------------------------------
Alex                 | 9000000000      | alex@example.com
David                | 9000000001      | david@example.com
John                 | 9000000002      | john@example.com
--------------------------------------------------------------------
```

### 6️⃣ Save and Exit

When the user selects the exit option, the application automatically writes all current contact records to `AddressBook.csv` and terminates.

```text
Saving and Exiting...
```

## 💾 CSV File Handling

Contact information is stored in:

```text
AddressBook.csv
```

Each record contains three comma-separated fields:

```text
Name,Phone Number,Email Address
```

Example file contents:

```csv
Alex,9000000000,alex@example.com
David,9000000001,david@example.com
John,9000000002,john@example.com
```

The CSV file stores contact records without a header row or a separate contact count.

### Loading Contacts

When the application starts:

```text
AddressBook.csv
       │
       ▼
Open file in read mode
       │
       ▼
Read records using fscanf()
       │
       ▼
Store records in contact array
       │
       ▼
Update contact count
       │
       ▼
Display main menu
```

### Saving Contacts

When the application exits:

```text
AddressBook Structure
       │
       ▼
Open CSV file in write mode
       │
       ▼
Write records using fprintf()
       │
       ▼
Close file using fclose()
       │
       ▼
Terminate application
```

### File Handling Functions

| Function | Purpose |
|---|---|
| `fopen()` | Opens the CSV file |
| `fscanf()` | Reads formatted contact records |
| `fprintf()` | Writes formatted contact records |
| `fclose()` | Closes the opened file |

This mechanism provides persistent storage without requiring an external database.

## ⚙️ Algorithm Complexity

| Operation | Time Complexity |
|---|---|
| Search Contact | O(n) |
| Create Contact with duplicate validation | O(n) |
| Edit Contact | O(n) |
| Delete Contact | O(n) |
| Sort Contacts using Bubble Sort | O(n²) |
| Display Contacts without sorting | O(n²)* |
| Load Contacts | O(n) |
| Save Contacts | O(n) |

Here, `n` represents the number of stored contacts. String field lengths are bounded.

*The current list function traverses the nested sorting loops even when the unsorted display option is selected.

## 🔄 Program Flow

```text
                    START
                      │
                      ▼
            Initialize AddressBook
                      │
                      ▼
             Load AddressBook.csv
                      │
                      ▼
               Display Main Menu ◄─────────┐
                      │                    │
                      ▼                    │
                Select Operation           │
                      │                    │
        ┌─────────────┴─────────────┐      │
        │                           │      │
        ▼                           ▼      │
   Create Contact              Search Contact
   Edit Contact                List Contacts
   Delete Contact                    │
        │                            │
        └─────────────┬──────────────┘
                      │
                      └────────────────────┘

             When Exit is selected
                      │
                      ▼
            Save to AddressBook.csv
                      │
                      ▼
                     END
```

## 🎯 Project Objective

The primary objective of this project is to design and develop a structured contact management application using fundamental C programming concepts.

The project focuses on:

- Organizing data efficiently using structures and arrays.
- Implementing CRUD operations.
- Developing searching and sorting mechanisms.
- Ensuring data consistency through input validation.
- Managing persistent storage using file handling.
- Separating application functionality into independent modules.
- Developing an interactive command-line application.

## 🧩 Key Challenges & Learning Outcomes

- Implemented comprehensive input validation to restrict invalid contact information and maintain data consistency.
- Handled duplicate phone numbers and email addresses while creating and editing contact records.
- Developed linear searching and index-based selection to manage multiple contacts with identical names.
- Applied bubble sort to organize structured contact records according to different fields.
- Managed contact deletion through array shifting while maintaining an accurate contact count.
- Implemented CSV-based persistent storage to retain contact information across program executions.
- Strengthened understanding of structure pointers, string manipulation and modular programming.
- Gained practical experience in managing user input, file operations and structured record processing.

## 🔮 Future Enhancements

- Implement dynamic memory allocation to remove the fixed contact capacity.
- Support partial-name and case-insensitive searching.
- Replace bubble sort with a more efficient sorting algorithm.
- Improve input-buffer handling and error recovery.
- Support additional email formats and domain extensions.
- Add confirmation before deleting contacts.
- Implement manual saving without exiting the application.
- Add backup and restore functionality.
- Support importing and exporting contacts in different formats.
- Implement password-protected access.
- Develop a graphical user interface.

## 📚 Conclusion

The Address Book Management System demonstrates how fundamental C programming concepts can be combined to develop a functional, structured and persistent contact management application.

By integrating data structures, searching and sorting algorithms, input validation, file handling and modular programming, the project provides practical experience in software development and strengthens the programming foundations required for embedded systems and systems software engineering.


## 👨‍💻 Author

**Hari Prasad Reddy**

*C Programmer | Aspiring Embedded Software Engineer*
