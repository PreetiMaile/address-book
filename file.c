#include <stdio.h>
#include "file.h"

//This function stores all the data present in structure to the file name 'contact.txt'

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fptr;                                         //file pointer declaration
    fptr=fopen("contacts.txt","w+");                    //opens file in write and read mode
    if (!fptr)
    {
        printf("Error opening file for saving\n");
        return;
    }

    //printing data to file using fprintf

    fprintf(fptr,"Contact count = %d\n",addressBook->contactCount);         
    for(int i=0;i<addressBook->contactCount;i++)
        fprintf(fptr, "%d\t%s, %s, %s\n",i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email );

    fclose(fptr);                                      //closes the file
}

//This function loads data present of file to the structure

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr = fopen("contacts.txt","r");         //declaraing and opening file in read mode
    
    //it file not found prints error and terminate function
    if (!fptr)                                      
    {
        printf("Error opening file\n");
        return;
    }
    

    // loading data from file to structure using fscanf
    int expectedCount = 0;
    if (fscanf(fptr,"Contact count = %d\n",&expectedCount) != 1 || expectedCount < 0)
    {
        addressBook->contactCount = 0;
        fclose(fptr);
        return;
    }
    if (expectedCount > MAX_CONTACTS)
    {
        expectedCount = MAX_CONTACTS;
    }

    int dummyIndex;
    int loaded = 0;
    for(int i=0;i<expectedCount;i++)
    {
        if (fscanf(fptr, "%d\t%49[^,], %19[^,], %49[^\r\n]\n", &dummyIndex, addressBook->contacts[loaded].name, addressBook->contacts[loaded].phone, addressBook->contacts[loaded].email ) != 4)
        {
            break;
        }
        loaded++;
    }
    addressBook->contactCount = loaded;
    fclose(fptr);                           //closing file

}
