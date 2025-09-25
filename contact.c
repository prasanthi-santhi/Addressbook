#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
#include <stdio_ext.h>
int arr[MAX_CONTACTS];
int count;
void listContacts(AddressBook *addressBook) 
{
    printf("%-20s %-15s %20s\n","NAME","PHONE","EMAIL");
    // Sort contacts based on the chosen criteria
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-20s ",addressBook->contacts[i].name);
        printf("%-15s ",addressBook->contacts[i].phone);
        printf("%-20s\n",addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook);
   // Save contacts to file
    exit(EXIT_SUCCESS);
    // Exit the program
}

void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[50];
    is_valid_name(addressBook, name); 
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    char phno[10];
    is_valid_mbl(addressBook, phno);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phno);
    char email[50];
    is_valid_email(addressBook, email);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    addressBook->contactCount++;
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    printf("1.sreach by name\n");
    printf("2.search by phn.no\n");
    printf("3.search by email.id\n");
    int op;
    printf("Enter which data u want to search\n");
    __fpurge(stdin);
    scanf("%d",&op);
    switch(op)
    {
        case 1:
        char name[50];
        is_search_name(addressBook, name);
        break;
        case 2:
        char phno[10];
        is_search_phno(addressBook, phno);
        break;
        case 3:
        char email[50];
        is_search_email(addressBook, email);
        break;
        default:
        printf("Invalid\n");
    }
} 

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    searchContact(addressBook);
    int SN=1;
    if(count == 0)
    return;
    if( count == 1);
    else
    {
        printf("found more matches with single name\n please enter the serial no that u want to modify🤔\n");
        scanf("%d",&SN);
    }
    printf("1.edit name\n");
    printf("2.edit phonenumber\n");
    printf("3.edit email\n");
    int choice;
    printf("enter which one u want to edit:");
    __fpurge(stdin);
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
        char name[50];
        is_valid_name(addressBook, name);
        strcpy(addressBook->contacts[arr[SN-1]].name,name);
        break;
        case 2:
        char phno[10];
        is_valid_mbl(addressBook, phno);
        strcpy(addressBook->contacts[arr[SN-1]].phone,phno);
        break;
        case 3:
        char email[50];
        is_valid_email(addressBook, email); 
        strcpy(addressBook->contacts[arr[SN-1]].email,email);
        break;
        default:
        printf("option not found\n");   
    }  
}
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    if (addressBook->contactCount < 0)
    {
        printf("contact must be greater than zero\n");
        return;
    } 
    searchContact(addressBook);
    if(count == 0)
    return;
    if(count == 1)
    return;
    int SN=1;
    if (count>1)
    {
        printf("found more matches with single name\n please enter the serial no that u want to modify🤔\n");
        scanf("%d",&SN);
    }
      for(int i=arr[SN-1];i<addressBook->contactCount;i++)
      {
        strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
        strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
        strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
      }
    addressBook->contactCount--;

}
