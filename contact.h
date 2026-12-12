#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100           

typedef struct {                    //structure declaration containg the members of structure
    char name[50];
    char phone[20];
    char email[50];
} Contact;                         // datatype os structure

typedef struct {
    Contact contacts[100];        //declaring array of structure
    int contactCount;             //variable to keep try of no. of contacts in array
} AddressBook;                    //datatype of structure


//Declaration of all the function present in the project

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
void saveAndExit(AddressBook *addressBook);

void valid_phone(AddressBook *addressBook, char* phone);
void valid_email(AddressBook *addressBook, char* email);

void starting();
void saving();
void editing();
void deleting();
void exiting();

#endif
