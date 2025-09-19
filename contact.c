#include <stdio.h>              // Standard input/output functions
#include <stdlib.h>
#include <string.h>             //String manipulation functions (e.g., strcpy, strcat, strcmp).
#include "contact.h"
#include "file.h"
#include "populate.h" 
char name[50];                  /*  global variables */
char phone[20];
char email[50];

int validate_phone_no(char phone[], AddressBook* addressBook)       //  Validates a phone number to ensure it is in the correct format
{
    int len=0;
    while(phone[len])           // find the length of the contact
    {
        len++;
    }
    if(len == 10)                // if length is 10 check the next opertions or else invalid contact
    {
        int count=0;
        for(int i=0;i<=9;i++)
        {
            if(phone[i] >= '0' && phone[i] <= '9')      //check the all the characters are numbers or not //
            {
                count++;
            }
        }
        if(count == 10)
        {
            for(int i=0;i <= addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,phone) == 0)          // checking the duplicate numbers is present or not
                {
                    return 0;
                }
            }
            return 1;
        }
        else
        {
            return 0;
        }
    }  
    else
    {
        return 0;
    }
    
}

int validate_email_id(char email[], AddressBook* addressBook)    //  Validates an email address to ensure it is in the correct format
{
    int count = 0, count1=0;
    if(!strcasestr(email,".com") || !strchr(email,'@'))     // checking .com and @ is present in entered email 
    {
        return 0;
    }
    if(!isalpha(email[0]))                     // checks if the first character of the email string is not an alphabet lette
    {
        return 0;
    }
    for(int i=0;email[i];i++)           // run the loop string length times
    {
        if(isupper(email[i]) || !(isalnum(email[i]) || (email[i]=='.') || (email[i] == '@')))       //  Checks if the character is an uppercase letter Checks if the character is not alphanumeric, not a period, and not an @ symbol
        {
            return 0;
        }
        if(email[i] == '@' && email[i+1] == '.')    // checks if the current character in the email string is an @ symbol and the next character is a period (.)
        {
            return 0;
        }
        if(email[i]=='@')        // checking  @ is enter more than one time in entered email
        {
            count++;
            if(count>1)
            {
                return 0;
            }
        }
        if(email[i] == '.')     // checking  . is enter more than one time in entered email
        {
            count1++;
            if(count1>1)
            {
                return 0;
            }
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)                // checking duplicate is present or not  
    {
        if(strcmp(addressBook->contacts[i].email,email) == 0)
        {
            return 0;
        }
    }
    return 1;
}

void listContacts(AddressBook *addressBook)     // Sort contacts based on the chosen criteria
{
    
    printf("Name  \t\t Phone \t\t Email id\n");
    printf(" \n");
    // printf( " size in list --- %d\n", addressBook->contactCount);
    for(size_t i=0; i < addressBook->contactCount; i++)
    {
        printf("%s\t%s\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("------------------------------------------------\n");
    
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount=0;                // intialize the contact count intially with 0
    loadContactsFromFile(addressBook);          // load the Contacts deatails From File
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook);            // Save contacts to file
    exit(EXIT_SUCCESS);                         // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    // printf("--->%d\n",addressBook->contactCount);
    __fpurge(stdin);                                    // clearing the buffer 
    // char str[20];
    printf("name: ");
    scanf(" %[^\n]",name);                      // read the name string from user //
    printf("phone: ");
    scanf("%s",phone);                           // read the phone string from user //
    printf("email: ");
    scanf(" %[^\n]",email);                          // read the email string from user //
    int out=validate_phone_no(phone,addressBook);       // call the validation functions //
    int out1=validate_email_id(email,addressBook);
    //int out_email=validate_email(email,addressBook);
    if(out == 1 && out1 ==1)                // validation is correct save the contact //
    {
        strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
        strcpy(addressBook->contacts[addressBook->contactCount].name,name);
        strcpy(addressBook->contacts[addressBook->contactCount].email,email);
        addressBook->contactCount++;
        
        printf("Sucessfully saved......😊😊\n");
    }
    else if(out != 1)
    {
        printf("invalid phone number\n");       // validation is fail printf invalid and again function call to re-enter the data  
        printf(" \n");
        createContact(addressBook);
    }
    else if(out1 != 1)
    {
        printf("invalid email number\n");       // validation is fail printf invalid and again function call to re-enter the data
        printf(" \n");
        createContact(addressBook);
    }
  //  saveContactsToFile(addressBook);        // save enterd data in a file 
    
}

int searchContact(AddressBook *addressBook) 
{
    int size=addressBook->contactCount;    // read the contactcount
    /* Define the logic for search */
    int opti,i;
    char name[20];
    char phone[15];
    char email[25];
    printf("select the option:\n1.name\n2.phone\n3.email\n4.Exit\n");
    scanf("%d",&opti);
    switch(opti)                            // searching the contact details in a list based on the input enterd using switch case  
    {
        case 1:
            printf("enter the name to search from list: ");
            scanf(" %[^\n]",name);
            int flag=1;
            for(i=0;i<size;i++)
            {
                if(strcmp(addressBook->contacts[i].name,name)==0)
                {
                    printf("\n--------------->😊conntact found😊<---------------\n"); 
                    printf("  \n"); 
                    flag=0;                                                               // contact  found means display the contact details
                    printf("%s\t%s\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    printf("  \n");
                    printf("------------------------------------------------\n");
                    return i;
                    break;
                }
            }
            if(flag)                // if flag is 1 contact not found 
            {
                printf("Invalid Name...😞😞\n");
                printf("--------------->😞conntact not found😞<---------------\n");
                searchContact(addressBook);
                return 0;
                printf("  \n");
            }    
            break;
        case 2:
            printf("enter the phone number to search from list: ");
            scanf("%s",phone);
            flag=1;
            for(i=0;i<size;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,phone)==0)
                {
                    printf("\n--------------->😊conntact found😊<---------------\n"); 
                    printf("  \n"); 
                    flag=0;
                    printf("%s\t%s\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    printf("  \n");
                    printf("------------------------------------------------\n");
                    return i;
                    break;
                }
            }
            if(flag)
            {
                printf("Invalid phone number...😞😞\n");
                printf("--------------->😞conntact not found😞<---------------\n");
                searchContact(addressBook);
                return 0;
                printf("  \n");
            }    
            break;
        case 3:
            printf("enter the email to search from list: ");
            scanf("%s",email);
            flag=1;
            for(i=0;i<size;i++)
            {
                if(strcmp(addressBook->contacts[i].email,email)==0)
                {
                    printf("\n--------------->😊conntact found😊<---------------\n"); 
                    printf("  \n"); 
                    flag=0;
                    printf("%s\t%s\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    printf("  \n");
                    printf("------------------------------------------------\n");
                    return i;
                    break;
                }
            }
            if(flag)
            {
                printf("Invalid Email...😞😞\n");
                printf("--------------->😞conntact not found😞<---------------\n");
                searchContact(addressBook);
                return 0; 
                printf("  \n");
            }    
            break;
        case 4:
            printf("Exit\n");           // exit from the loop
            return 0;
            break;
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */    
    int output=searchContact(addressBook);   //first search the contact is present in or not 
    printf("------>%d\n",output);
    if(output)
    {
        int option;
        printf("Which your going to Edit: \n1.Name\n2.phone\n3.email\n");
        scanf("%d",&option);
        switch (option)             // based on user user choice edit the name or phone or email 
            {
                case 1:
                    printf("enter new name: ");
                    scanf(" %[^\n]",name);
                    strcpy(addressBook->contacts[output].name,name);      // enterd name replaced with present name
                    printf("Sucessfully Edited......😊😊\n");
                    break;
                case 2:
                    printf("Enter new phone number: ");
                    scanf(" %s",phone);
                    int out=validate_phone_no(phone,addressBook);
                    if(out ==   1 )
                    {
                        strcpy(addressBook->contacts[output].phone,phone);   //  replace the phone number
                        printf("Sucessfully Edited......😊😊\n");
                    }
                    else
                    {
                        printf("Invalid phone number.....\n");
                        editContact(addressBook);
                    }
                    break;
                case 3:
                    printf("Enter new Email id: ");
                    scanf(" %[^\n]",email);
                    int out1=validate_email_id(email,addressBook);
                    if(out1 == 1)
                    {
                        strcpy(addressBook->contacts[output].email,email);          // replace the email detail list
                        printf("Sucessfully Edited......😊😊\n");
                    }
                    else
                    {
                        printf("Invalid email.....\n");
                        editContact(addressBook);
                    }
                    break;
                default:
                    break;
            }
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int output=searchContact(addressBook);                  //search  the particular data is present or not //
    // printf("index--is-->%d\n",output);
    // printf("---->%d\n",addressBook->contactCount/2);
    // int counter=addressBook->contactCount;
    for(int i=output;i <= addressBook->contactCount;i++)           // swap the next in deleted index //
    {
        strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
        strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
        strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
    }
    addressBook->contactCount--;                    //  decrement the contactcount after deleting //
    printf("👍👍sucessfully deleted👍👍\n");
    printf(" \n");
}

