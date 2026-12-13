# Address Book Management System

A menu-driven command-line application developed in C to create, store, search, edit, list, and delete contact information.

The application stores contacts permanently in a CSV file, so the data remains available even after closing the program.

## Features

- Create a new contact
- Search contacts by name, phone number, or email ID
- Edit existing contact details
- Delete a contact
- List all contacts
- Save contacts permanently in a CSV file
- Load saved contacts when the program starts
- Validate phone numbers
- Validate email IDs
- Prevent duplicate contact entries
- Menu-driven user interface

## Contact Details Stored

Each contact contains:

- Name
- Phone Number
- Email ID

## Technologies Used

- C Programming
- File Handling
- Structures
- Arrays
- Strings
- Pointers
- CSV File Handling
- Makefile

## Project Structure

```text
Address-Book/
├── main.c
├── contact.c
├── contact.h
├── file.c
├── file.h
├── Makefile
├── README.md
└── .gitignore
```

> File names may vary depending on the project implementation.

## File Description

| File | Description |
| --- | --- |
| `main.c` | Displays the menu and controls program execution |
| `contact.c` | Contains create, search, edit, delete, and list operations |
| `contact.h` | Contains contact structure and function declarations |
| `file.c` | Loads contacts from and saves contacts to the CSV file |
| `file.h` | Contains file-handling function declarations |
| `Makefile` | Automates compilation |

## Compilation

Using GCC:

```bash
gcc main.c contact.c file.c -o addressbook
```

Using Makefile:

```bash
make
```

## Usage

Run the application:

```bash
./addressbook
```

The following menu will be displayed:

```text
====== ADDRESS BOOK ======
1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Save and Exit
Enter your choice:
```

## Operations

### 1. Create Contact

Adds a new contact by accepting:

```text
Enter Name:
Enter Phone Number:
Enter Email ID:
```

The program validates the phone number and email ID before storing the contact.

### 2. Search Contact

Searches for a contact using:

- Name
- Phone Number
- Email ID

If the contact is found, its complete details are displayed.

### 3. Edit Contact

Allows the user to modify the name, phone number, or email ID of an existing contact.

### 4. Delete Contact

Deletes a selected contact from the address book.

### 5. List Contacts

Displays all saved contacts in a structured format.

### 6. Save and Exit

Saves all contacts into the CSV file and exits the application.

## Data Storage

Contacts are stored in a CSV file in the following format:

```csv
Name,Phone,Email
John,9876543210,john@example.com
Alice,9123456789,alice@example.com
```

When the program starts, contacts are loaded from the CSV file. When the user selects **Save and Exit**, the updated contacts are written back to the file.

## Validation

The application performs the following validations:

- Name should not be empty
- Phone number should contain exactly 10 digits
- Phone number should contain only numeric characters
- Email ID should contain `@` and `.`
- Duplicate phone numbers or email IDs are not allowed

## How It Works

1. The program loads existing contacts from the CSV file.
2. A menu is displayed to the user.
3. The user selects an operation such as create, search, edit, delete, or list.
4. Contact details are validated before adding or updating.
5. Contacts are stored using an array of structures.
6. Updated contacts are saved back to the CSV file before exiting.

## Sample Output

```text
====== ADDRESS BOOK ======
1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Save and Exit
Enter your choice: 5

Name            Phone           Email

John            9876543210      john@example.com
Alice           9123456789      alice@example.com

```

## Concepts Used

- Structures
- Array of structures
- File handling
- CSV parsing
- String handling
- Pointers
- Menu-driven programming
- Input validation
- Modular programming

## Limitations

- Command-line interface only
- Limited number of contacts can be stored
- Contacts are stored in a local CSV file
- No database or graphical user interface

## Future Enhancements

- Add graphical user interface
- Store contacts using a database
- Add sorting by name
- Add contact groups
- Add import and export options
- Add search by partial name

## Author

Developed as a C programming project to understand structures, file handling, data validation, and contact management.
