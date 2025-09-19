#ifndef CONTACT_H             // Your function declarations and macro definitions go here 

#define CONTACT_H
#include <stdio.h>            // Standard input/output functions
#include <string.h>           // String manipulation functions (e.g., strcpy, strcat, strcmp).
#include <ctype.h>            //  Character classification functions (e.g., isalpha, isdigit, tolower).
#include <stdio_ext.h>        //  Non-standard extensions to the stdio library (e.g., __fpurge, _flushlbf).
#define MAX_CONTACTS 100      // the maximum number of contacts the address book can hold(or)macro defination //

typedef struct {            // This defines a struct type alias named Contact with three members
    char name[50];
    char phone[20];
    char email[50];
} Contact;                                     //contact is a converted into a data type structure//

typedef struct {
    Contact contacts[MAX_CONTACTS];             //An array of Contact structures to hold the contacts. //
    int contactCount;                           //An integer to keep track of the number of contacts currently stored in the address book.//
} AddressBook;                                  //Address book is a data type as well as variable

void createContact(AddressBook *addressBook);   // Creates a new contact and adds it to the address book.
int searchContact(AddressBook *addressBook);    // Searches for a contact in the address book,return The index or identifier of the found contact, or an error code.
void editContact(AddressBook *addressBook);     // Edits an existing contact in the address book
void deleteContact(AddressBook *addressBook);   // Deletes a contact from the address book
void listContacts(AddressBook *addressBook);    // Lists all contacts in the address book
void initialize(AddressBook *addressBook);      // Initializes the address book, setting up any necessary data structures
void saveContactsToFile(AddressBook *AddressBook);          // Saves the contacts in the address book to a file
void populateAddressBook(AddressBook* addressBook);         // Populates the address book with existing contacts from a file or other data source
int validate_phone_no(char * , AddressBook* addressBook);   //  Validates a phone number to ensure it is in the correct format
int validate_email_id(char * , AddressBook* addressBook);   //  Validates an email address to ensure it is in the correct format

#endif
