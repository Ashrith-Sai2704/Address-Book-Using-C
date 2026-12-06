#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>
#include<ctype.h>

//structure definition.
struct Contact{
    char name[50];
    char phone[15];
    char email[50];
};

//components/elements of a structure.
struct AddressBook {
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};

//various function used in the project.
void add_contact(struct AddressBook *addressBook);
void search_contact(struct AddressBook *addressBook);
void edit_contact(struct AddressBook *addressBook);
void delete_contact(struct AddressBook *addressBook);
void list_contacts(struct AddressBook *addressBook);
int phone_validations(char phone_no[], struct AddressBook *addressbook);
int email_validations(char email_id[], struct AddressBook *addressbook);
void save_contacts_to_file(struct AddressBook *addressBook);
void load_contacts_from_file(struct AddressBook *addressBook);

#endif
