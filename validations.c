#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
#include <stdio_ext.h>
extern int arr[MAX_CONTACTS];
extern int count;
void is_valid_name(AddressBook *addressBook,char *name)
{
	int i,valid;
	do{
		printf("Enter name:");
		valid=0;
		__fpurge(stdin);
		scanf("%[^\n]",name);
		for(i=0;name[i];i++)
		{
			if(!(isalpha(name[i]) || name[i] == ' ' ))
			{
				valid=1;
				printf("Name must be having character\n");
				break;
			}
		}
	}while(valid!=0);
}
void is_valid_mbl(AddressBook *addressBook, char *phno)
{
	int i,valid;
	do
	{
		printf("Enter phno:");
		__fpurge(stdin);
		valid=0;
		scanf("%[^\n]",phno);
		int len=strlen(phno);
		if(len != 10)
		{
			printf("phno must be having 10 digits\n"); 
			valid=1; 
		} 
		if(valid == 0)
		{
			for(i=0;phno[i];i++)
			{
				if(!isdigit(phno[i]))
				{
					valid=1;
					printf("phn no having only digits\n");
					break;
				}
			}
		}
		if(valid == 0)
		{
			for(i=0;i<addressBook -> contactCount;i++)
			{
				if(strcmp(phno,addressBook -> contacts[i].phone) ==0)
				{
					printf("Please enter unique nbr\n");
					valid=1;
					break;
				}
			}
		} 
	}while (valid!=0);
}
void is_valid_email(AddressBook *addressBook, char *email)
{
	int i,valid;
	do
	{
		printf("Enter email:");
		__fpurge(stdin);
		valid=0;
		scanf("%s",email);
		if(!strchr(email,'@'))
		{
			valid=1;
			printf("mail must have @ special char\n");
			continue;
		}
		char *ptr1=(strchr(email,'@'));
		if(!strstr(email,".com"))
		{
			valid=1;
			printf("mail must have .com\n");
			continue;
		}
		char *ptr2=(strstr(email,".com"));
		if(!isalnum(*(--ptr1)))
		{
			printf("char present at the before @\n");
			valid=1;
			continue;
		}
		if(!isalnum(*(--ptr2)))
		{
			printf("char present at the before .com\n");
			valid=1;
			continue;
		}
		for(i=0;i<addressBook -> contactCount;i++)
		{
			if(!strcasecmp(email,addressBook -> contacts[i].email))
			{
				printf("Please enter unique email\n");
				valid=1;
				break;
			}
		}
	}while (valid != 0);
}
void is_search_name(AddressBook *addressBook,char *name)
{
	int i,valid=0,x=1;
	printf("Enter name:");
	__fpurge(stdin);
	scanf("%[^\n]",name);
	count=0;
	for(i=0;i<addressBook -> contactCount;i++)
	{
		
		if(!(strcmp(name,addressBook -> contacts[i].name)))
		{
			printf("%d ",x++);
			printf("%-20s",addressBook -> contacts[i].name);
			printf("%-20s",addressBook -> contacts[i].phone);
			printf("%-20s\n",addressBook -> contacts[i].email);
			arr[count++]=i;//index we have to store
			valid=1;
		}
	}
	if(valid == 0)
	{
		printf("contact not found\n");
	}
}
void is_search_phno(AddressBook *addressBook,char *phno)
{
	int i,valid=0;
	printf("Enter phone number:");
	__fpurge(stdin);
	scanf("%[^\n]",phno);
	count=0;
	for(i=0;i<addressBook -> contactCount;i++)
	{
		if(!strcmp(phno,addressBook -> contacts[i].phone))
		{
			valid=1;
			printf("%-20s",addressBook -> contacts[i].name);
			printf("%-20s",addressBook -> contacts[i].phone);
			printf("%-20s",addressBook -> contacts[i].email);
			arr[count++]=i;
		}
	}
	if(valid == 0)
	{
		printf("contact not found\n");
	}
}
void is_search_email(AddressBook *addressBook,char *email)
{
	int i,valid=0;
	printf("Enter email:");
	__fpurge(stdin);
	count=0;
	scanf("%s",email);
	for(i=0;i<addressBook -> contactCount;i++)
	{
		if(!strcmp(email,addressBook -> contacts[i].email))
		{
			valid=1;
			printf("%-20s",addressBook -> contacts[i].name);
			printf("%-20s",addressBook -> contacts[i].phone);
			printf("%-20s",addressBook -> contacts[i].email);
			arr[count]=i;
			count++;
		}
	}
	if(valid == 0)
	{
		printf("contact not present\n");
	}
}

