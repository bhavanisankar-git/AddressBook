/*
 ============================================================================
 Name        : Phonebook Management System
 Author      : K . Bhavani Sankar
 Description : phonebook application written in C.
               It allows users to add, list, and delete contacts. Contacts
               are stored in a text file and loaded at runtime.

 Features:
   -adding contacts 
   -search contacts
   -edit contacts
   -delete contacts
   -list contacts

 File Name(contacts.txt):
   - Line 1: number of contacts
   - Following lines: name,phone,email (comma-separated)

 ============================================================================
*/


#include <stdio.h>
#include "contact.h"


int main() 
{
    AddressBook info;                    //creating the structure variable
    initialize(&info);
    char ch;
    int option;
    do
    {
        printf("\033[1;34m====== PHONEBOOK MENU ======\033[0m\n");                
        printf("\033[1;37m1. Create contact\033[0m\n");                        
        printf("\033[1;37m2. Search contact\033[0m\n");                        
        printf("\033[1;37m3. Edit contact\033[0m\n");                          
        printf("\033[1;37m4. Delete contact\033[0m\n");                        
        printf("\033[1;37m5. List all contacts\033[0m\n");                     
        printf("\033[1;37m6. Save and exit\033[0m\n");                          
        printf("\033[1;33mEnter the option:\033[0m ");
                        

        if (scanf("%d", &option) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');                  //checking for the invalid inputs for the switch options
            continue;
        }

        switch(option)
        {
            case 1: createContact(&info);
                break;
            case 2: searchContact(&info);
                break;
            case 3: editContact(&info);
                break;
            case 4: deleteContact(&info);
                break;
            case 5: listContacts(&info);
                break;
            case 6:
                printf("\033[1;32msaving..\nexited\n\033[0m");
                saveContactsToFile(&info);         
                return 0;
            default:
                printf("Invalid option!\n");
        }

        } while(option != 6);            
}
