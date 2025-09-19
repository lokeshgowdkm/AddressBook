/************************************DOCUMENTATION*************************************************************
Author: K.M.LOKESH
Date: 29/05/2025
Project : ADDRESS BOOK
**************************************************************************************************************
*/
#include "contact.h"         
int main()
{
    AddressBook info;       // Delcalre the variable of type addressbook to store contact information
    initialize(&info);      // Intialization the addressbook
    char option;            // hold user's menu input    
    while(1)
    {
        printf("\033[1;35m" "Select the below option:" "\033[0m");      // user menu 
        printf("\n\033[1;31m""1.Create contact" "\033[0m");
        printf("\n\033[1;34m" "2.search contact" "\033[0m");
        printf("\n\033[1;32m" "3.Edit contact" "\033[0m");
        printf("\n\033[1;33m" "4.Delete contact" "\033[0m");
        printf("\n\033[1;36m" "5.List Contact" "\033[0m");
        printf("\n\033[1;30m" "6.Save and Exit" "\033[0m");
        printf("\n");
        scanf(" %c",&option);                                       //Read the choice from the user
       
        switch (option)
        {
            case '1':
                printf("----------------------------------------------\n");
                printf("\t      Create contact\n");
                printf("----------------------------------------------\n");
                createContact(&info);                                         // calling createcontact function to create new contact
                break;
            case '2':
                printf("----------------------------------------------\n");
                printf("\t      Search contact\n");
                printf("----------------------------------------------\n");
                searchContact(&info);                       //calling search function to search a particular contact details in a file
                break;
            case '3':
                printf("----------------------------------------------\n");
                printf("\t      Edit contact\n");
                printf("----------------------------------------------\n");
                editContact(&info);                         //calling editcontact function to edit the particular contact details
                break;
            case '4':
                printf("----------------------------------------------\n");
                printf("\t      Delete contact\n");
                printf("----------------------------------------------\n");
                deleteContact(&info);                      //calling  delete funtion to delete the contact data
                break;
            case '5':
                printf("----------------------------------------------\n");
                printf("\t     List contact\n");
                printf("----------------------------------------------\n");
                // populateAddressBook(&info);
                listContacts(&info);               // function call to display the contacts in a file
                break;
            case '6':
                printf("Save and Exit\n");
                saveContactsToFile(&info);      // funtion call to save the data in a file and exit
                return 0;
            default :
                printf("Inavlid option\n");        
                
            }
    }
}
