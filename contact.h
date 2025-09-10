#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct
{
    int contactCount;
    Contact contacts[100];
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);

//Our own defined functions for create contact returns 1 for invalid
int name_invalid(const char *name);
int mob_invalid(const char *mob);
int mail_invalid(const char *mail);

//own Defined functions for SEARCH CONTACT
/*Note : Returns 1 if not found*/

int srch_name(AddressBook *adbk);
int srch_mob(AddressBook *adbk);
int srch_mail(AddressBook *adbk);

//Defined functions for Edit

int edit_name(AddressBook *adbk);
int edit_mob(AddressBook *adbk);
int edit_mail(AddressBook *adbk);


//Defined functions for Delete
int del_name(AddressBook *adbk);
int del_mob(AddressBook *adbk);
int del_mail(AddressBook *adbk);


//Sorting technique--Bubble sort
void sort_name(AddressBook * adbk);
void sort_mob(AddressBook * adbk);
void sort_mail(AddressBook * adbk);



//Appendix-I Checking for UNIQUENESS
/*Note : Returns 2 (positive number other than 0,1)if unique(i.e that is already present) ,else 0;*/

int uniq_name(const char *name,AddressBook *adbk); //For uniq name (mainly used)
int uniq_mob(const char *mob,AddressBook *adbk);
int uniq_mail(const char *mail,AddressBook *adbk);
//-----------------APPENDIX -II---------------list printing
//Printing list
void print_list(AddressBook *adbk);

#endif
