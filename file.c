#include <stdio.h>
#include "file.h"
#include "contact.h"

void saveContactsToFile(AddressBook *addressBook)    //saving conatacts in files 
{
    FILE*fp=fopen("contacts.txt","w");
    if(fp==NULL)
    {
        fprintf(stderr,"file not found\n");
    }   
    fprintf(fp,"%d\n",addressBook->contactCount);

    for(size_t i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook)   //loading the contacts to the structure from the files
{
    FILE *fp=fopen("contacts.txt","r");
    if(fp==NULL)            //checking the file is present or not returns null if not there
    {
        fprintf(stderr,"file not opened\n");
        return;
    }
    fscanf(fp, "%d\n",&addressBook->contactCount);
    printf("count--->%d\n",addressBook->contactCount);

    for(size_t i=0;i<addressBook->contactCount;i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);//using suitable format specifiers 
    }
    fclose(fp);
}
