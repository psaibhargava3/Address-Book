#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>
struct contact
{
	char name[50];
	char phone[11];
	char email[50];	
};

struct AddressBook
{
	struct contact contacts[100];
        int contactCount;
	int index_record[100];	
};

//Functions Prototype for all Operations
void pull_file_data(struct AddressBook * addressBook,char *);//1
void add_contact(struct AddressBook * addressBook);//2
int mobile_verify(struct AddressBook *,char mobile[]);//3
int gmail_verify(struct AddressBook *,char gmail[]);//4
void list_contacts(struct AddressBook * addressBook);//5
void search_contact(struct AddressBook *addressBook);//6
void search_by_name(struct AddressBook *,char name[]);//7
void search_by_phone(struct AddressBook *,char mobile[]);//8
void search_by_gmail(struct AddressBook *,char email[]);//9
void delete_contact(struct AddressBook * addressBook);//10
void push_data_to_file(struct AddressBook *addressBook,char *);//11
void edit_contact(struct AddressBook *addressBook);//12
int name_verify(char name[]);//13
#endif
