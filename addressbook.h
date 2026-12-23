#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>
#include<ctype.h>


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
	//int ir_size;
};

//Functions for all operations

void pull_file_data(struct AddressBook *,char *);//1
void push_data_to_file(struct AddressBook *,char *);//11
void add_contact(struct AddressBook * addressbook);//2
void search_contact(struct AddressBook * addressbook);//6
void edit_contact(struct AddressBook * addressbook);//12
void delete_contact(struct AddressBook * addressbook);//10
void list_contact(struct AddressBook * addressbook);//5
int mobile_verify(char mobile[]);//3
int name_verify(char name[]);//name validation
int gmail_verify(struct AddressBook *,char gmail[]);//4
void search_by_name(struct AddressBook *,char name[]);//7
void search_by_phone(struct AddressBook *,char phone[]);//8
void search_by_email(struct AddressBook *,char email[]);//9
// int check_duplicate_mobile(struct AddressBook *,char mobile[]);//13


#endif


