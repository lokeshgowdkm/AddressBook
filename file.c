#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)           // save the sturcture data in file 
{
    FILE *fp=fopen("contacts.txt","w");         // open the file in write mode
    if(fp==NULL)
    {
        printf("file not found\n");
        return ;
    }
    fprintf(fp,"%d\n",addressBook->contactCount);       // increment the contact count 
    for(int i=0;i<addressBook->contactCount;i++)        // save the sturcture data in file
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);             // close the file 
    
}

void loadContactsFromFile(AddressBook *addressBook)   //read the contact data from file and stored in structure
{
    FILE *fp=fopen("contacts.txt","r");     // open the file in write mode
    if(fp==NULL)
    {
        printf("file not found\n");
        return;
    }
    fscanf(fp,"%d\n",&addressBook->contactCount);       // intialize the contactcount
    printf("count-->%d\n",addressBook->contactCount);
    // fseek(fp,0,SEEK_SET);
    for(int i=0;i<addressBook->contactCount;i++)        // based on count printf the data into the structure
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);   //  , is for read untill camma(,)//
    }
    
    
}
