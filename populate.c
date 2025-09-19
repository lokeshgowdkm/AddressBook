#include "contact.h"
// Dummy contact data
static Contact dummyContacts[] = {
    {"Carol White", "4445556666", "carol@company.com"},
    {"David Brown", "7778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}
};

void populateAddressBook(AddressBook* addressBook)
{
   int size = sizeof(dummyContacts) / sizeof(dummyContacts[0]);      // find the dummy contact size
   // printf("size--->%d\n",size);
   addressBook->contactCount=size;
   for(int i = 0; i < addressBook->contactCount;i++)                 // copy the dumy contact  into the structure
   {
      addressBook->contacts[i]=dummyContacts[i];
   }
   // listContacts( addressBook);   //changes//
  
}