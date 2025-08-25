#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


/*    List contacts from the structure    */
void listContacts(AddressBook *addressBook)   
{
    printf("\n---ALL CONTACTS---\n");
    printf("\033[1;033m%-5s %-20s %-15s %-30s\n\033[0m","NO.", "NAME", "PHONE", "EMAIL");
    printf("----------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d %-20s %-15s %-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount=0;
    loadContactsFromFile(addressBook); //loading contacts from the file

}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


/*        create new contact       */
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[100];
    char phone[100];
    char email[100];
    printf("\033[1;33menter the name\n\033[0m");
    scanf(" %[^\n]",name);
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);//copying the name to the structure


    
    if((read_phone_number(phone, addressBook, 0)) != -1)//checking for the validation
        strcpy(addressBook->contacts[addressBook->contactCount].phone,phone); //copying the phone number

    else
    {
        strcpy(addressBook->contacts[addressBook->contactCount].phone,"----------"); //input if phone number not entered 
    }    
    
    
    enter:
    printf("\033[1;33menter the mail id\n\033[0m");
    scanf(" %[^\n]",email);
    
    if((validate_email(email, addressBook,0))!=1) //creating contacts need to check duplicates so sending the 0
    {
            printf("\033[1;31mInvalid email\n\033[0m");
            printf("\033[1;33mpress (Y/y) to re-enter the email (N/n) to exit program\n\033[0m");
            char option;
            scanf(" %c",&option);
            switch(option)
            {
                case 'Y':
                case 'y':
                goto enter;
                break;
                case 'n':
                case 'N':
                return;
                break;
            } 
    } 
    
    else
    {
        printf("\033[1;32mNew contact added\033[0m\n");
        strcpy(addressBook->contacts[addressBook->contactCount].email,email); // copying the email
        addressBook->contactCount=addressBook->contactCount+1; // incrementing the contact count
    }
    
}


/*    search contacts    */
int searchContact(AddressBook *addressBook) 
{
    printf("\033[1;33mselect a option to search the contact\n\033[0m");
        char name[100];
        char phone[100];
        char email[100];
    int option;
    int found=-1;//taking found -1 because it shouldnt match with any index
    printf("\033[1;37m1.Name\n2.Phone number\n3.Email\n\033[0m");
    scanf("%d",&option);
    switch(option)
    {
        // search with the name
        case 1:
        printf("\033[1;33menter the name\n\033[0m");
        scanf(" %[^\n]",name);
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(name,addressBook->contacts[i].name)==0)
            {
                found=i;//assign index to the found
                break;
            }
        }
        break;

        case 2:
        //search with the phone number
        if((read_phone_number(phone, addressBook, 3)) != -1)//sending 3 it should skip checking the duplicates
            {
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(phone,addressBook->contacts[i].phone)==0)
                {

                    found=i;
                    break;
                }
            }
            }

            break;  


        case 3:
        //search with the email
        enter:
        printf("\033[1;33menter the email\n\033[0m");
        scanf(" %[^\n]",email);
        if(validate_email(email,addressBook,3)!=1)
        {
            printf("enter valid email\n");
            printf("press Y/y to re-enter the email or N/n to exit program\n");
            char option;
            scanf(" %c",&option);
            switch(option)
            {
                case 'Y':
                case 'y':
                goto enter;
                break;
                case 'n':
                case 'N':
                exit(0);
                break;
            } 
        }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(email,addressBook->contacts[i].email)==0)
            {
                found=i;
                break;
            }
        }
        break;
        default: 
            printf("\033[1;31mInvalid option\n\033[0m");
            exit(0);
        
    }

    
        if(found==-1)
        {
            printf("\033[1;31mcontact not found\033[0m\n");
        }

        if(found!=-1)
        {
            printf("\033[1;32mContact found\n\033[0m");
            printf("name: %s\nphone: %s\nemail: %s\n",addressBook->contacts[found].name,addressBook->contacts[found].phone,addressBook->contacts[found].email);
        }
        if(found!=-1)
        {
           return found;
        }
        return found;
}


/*    edit contact    */
void editContact(AddressBook *addressBook)  
{
	/* logic for Editcontact */
   
    int found= searchContact(addressBook);
    if(found == -100)
    {
        return;
    }
    if(found==-1)
    {
        return;

    }
    // Show contact details before editing
    // printf("\nContact found:\n");
    // printf("Name:  %s\n", addressBook->contacts[found].name);
    // printf("Phone: %s\n", addressBook->contacts[found].phone);
    // printf("Email: %s\n\n", addressBook->contacts[found].email);


    // Ask user what they want to edit
    printf("\033[1;33m\nSelect the field to edit:\n\033[0m");
    printf("1. Name\n2. Phone\n3. Email\n");
    int option;
    scanf("%d",&option);


    switch(option)
    {
        // editing the name
        case 1:{
        char newName[100];
        printf("\033[1;33mEnter the name\n\033[0m");
        scanf(" %[^\n]",newName);
        strcpy(addressBook->contacts[found].name,newName);
        printf("\033[1;32mname updated\033[0m\n");
        printf("%s\t%s\t%s\t\n",addressBook->contacts[found].name,addressBook->contacts[found].phone,addressBook->contacts[found].email);
        break;
        }
        // editing the phone number
        case 2:{
        char phonenumber[100];
        if((read_phone_number(phonenumber, addressBook, 0)) != -1)
        strcpy(addressBook->contacts[found].phone,phonenumber);
        printf("\033[1;32mPhone number updated\033[0m\n");
        printf("%s\t%s\t%s\t\n",addressBook->contacts[found].name,addressBook->contacts[found].phone,addressBook->contacts[found].email);
        break;
        }
        // editing the email
        case 3:{
        char email[100];
        enter:
        printf("Enter the email\n");
        scanf(" %[^\n]",email);
        if(validate_email(email,addressBook,0)!=1) 
        {
            printf("enter valid email\n");
            printf("\033[1;33mpress Y/y to re-enter the email or N/n to exit program\n\033[0m");
            char option;
            scanf(" %c",&option);
            switch(option)
            {
                case 'Y':
                case 'y':
                goto enter;
                break;
                case 'n':
                case 'N':
                return;
                break;
            } 
        }
        
        strcpy(addressBook->contacts[found].email,email);
        printf("\033[1;32memail updated\033[0m\n");
        printf("%s\t%s\t%s\t\n",addressBook->contacts[found].name,addressBook->contacts[found].phone,addressBook->contacts[found].email);
        break;
        }
        default:
        printf("\033[1;31mInvalid option.\033[0m\n");
        return;
    }
        
}

/*    delete contact    */
void deleteContact(AddressBook *addressBook)
{
	/* logic for deletecontact */
    int found;
    start:
    found = searchContact(addressBook);
    // for re-search of the contact
    if(found == -1)
    {
        enter:
        printf("\033[1;33mEnter(Y/y) to search again\npress(N/n) to exit\n\033[0m");
        char option;
        scanf(" %c",&option);
        switch(option)
        {
            case 'Y':
            case 'y': goto start;
            break;
            case 'N':
            case 'n': return;
            break;
            default :printf("\033[1;33mEnter valid option\n\033[0m");
            goto enter;
        }
    }
    if(found!=-1)
    {
    printf("\033[1;33mAre you sure want to delete\n\033[0m");//asking for confirmation
    printf("\033[1;33mPress (Y/y) to delete or (N/n) to cancel\n\033[0m");
    char option;
    scanf(" %c",&option);

    if(option=='y' || option=='Y') // checking for Yes
    {
    for(int i=found;i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }
    printf("\033[1;31mContact deleted\033[0m\n");
    addressBook->contactCount=addressBook->contactCount-1; // decrementing the contact count
    }
    else if(option=='n' || option=='N') // checking for No
    {
        printf("\033[1;33mDeletion cancelled\033[0m\n");
    }
    }
}
    

/*   phone number validation  */
int validate_phone(char *phone,AddressBook *addressBook,int operation)
{
    if(strlen(phone)!=10) // checking for the lenght of the phone number
    {
        printf("\033[1;37mphone number should be 10 digits\n\033[0m");
        return 0;
    }
    for(int i=0;i<10;i++)
    {
        if(!isdigit(phone[i])) // checking for the digits 
        {
            printf("\033[1;37mnumber should have all digits\n\033[0m");
            return 0;
        }
    }
    if(operation!=3) // exception case for the duplicates 
    {
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if((strcmp(phone,addressBook->contacts[i].phone))==0) // checking for the duplicates 
        {
            printf("\033[1;37mduplicates are not allowed\n\033[0m");
            return 0;
        }
    }
    }
    return 1;
   
}


/*    Email validation    */
int validate_email(char *email,AddressBook *addressbook,int option)
{
    int i;
    int len=strlen(email);
    char *at_ptr  = strchr(email,'@');
    char *com_ptr = strstr(email,".com");
    char sub_str2[50]=".com";
    if(!(at_ptr) || !(com_ptr)) // to check the @ and .com are there or not
    {
        return 0;
    }
    if(at_ptr > com_ptr) ///checking if @ coming before the .com
    {
        return 0;
    }
    if((com_ptr-at_ptr)<=1) //checking for something is there between the @ and .com
    {
        return 0;
    }

    if(!(islower(email[0]))) // checking wheather the first letter is lowercase or not
    {
        return 0;
    }
    int first=0;
    int second=0;
    for(int i=0;i<len;i++)
    {
        if(email[i]=='@') // checking for the @ and .com should be ones 
        {
            first++;
        }
        if(email[i]=='.') // checking for the @ and .com should be ones 
        {
            second++;
        }
    }
    if(first!=1)
    {
        return 0;
    }
    if(second!=1)
    {
        return 0;
    }
    for(int i=0;i<len;i++)
    {
        if((islower(email[i]) || (email[i]>='0' && email[i]<='9') || email[i]=='@' || email[i]=='.')) // upper case and space checking in the mail
        {
            continue;
        }
else
{
    return 0;
}
    }

    if(option!=3)
    {
    for(int i=0;i<addressbook->contactCount;i++)
    {
        if(strcmp(addressbook->contacts[i].email,email)==0) // checking for the duplicates
        {
            return 0;
        }
    }
    }
    return 1;
}

/*   function to give promts after the validation of the phone number   */
int read_phone_number(char *phone, AddressBook *addressBook, int oper) 
{
    printf("\033[1;33mEnter phone number\n\033[0m");
    scanf(" %[^\n]",phone);
    if((validate_phone(phone,addressBook,oper))==0)
    {
        printf("\033[1;31minvalid phone number\n\033[0m");
        printf("\033[1;33mpress (y/Y) to re-enter the phone number\npress (n/N) to exit\n\033[0m");
        char option;
        getchar();
        scanf("%c",&option);
        if(option=='n' || option=='N')
        {
            printf("\033[1;32mExited from read phone number.\n\033[0m");
            return -1;
        }
        else if(option!='y' || option!='Y')
        {
           read_phone_number(phone, addressBook, oper);
        }
        else
        {
            printf("\033[1;31mInvalid option\n\033[0m");
            read_phone_number(phone, addressBook, oper);
        } 
    }
    return 1;
}
