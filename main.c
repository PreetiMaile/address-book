/*----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
*Project Title : Addressbook
*Author : Preeti Maile
*Start Date :25/08/2026
*End Date : 30/08/2026
-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
*Description :
 Address Book is a lightweight, user-friendly contact management application designed to replicate the essential functionality of contacts app using C language.
 The primary goal of this project is to provied a digital addressbook to store, organise and manage the contacts easily.
 This application allows user to store the information of each contact,including their name, mobile numberand email address.
 It provides the additional features as add contact,search contact, edit contact, display contacts and save contacts respectively.
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
*Features :
1.Create Contacts :This feature adds all the details(name, mobile number and email address)of the contact to the structure.
                   After adding each contact, contact count is incremented by 1.
2.Search Contact : This function helps user to search any contact.
                   Searching can be done by the three ways either by the name of contact or mobile number or email address.
                   After finding the contact it is displayed to the screen.
3.Edit Conatct :   This function enables the user to edit any information of the present contact. To edit any contact first user need to search the contact and 
                   select the contact to be edited. User can edit name, mobile number ,email address of the present contact. Changes are made to the data of the structure.
4.Delete Contact:  This function provide the feature of deleting any contact. To delete the contact first user need to search the contact and 
                   select the contact to be deleted. This function deletes the particular contact from the structure.
5.Display Contact: This function displays all the contact details present in the structure.
6.Save contacts:   This is the key function of this project.
                   Once the program is terminated all the data stored in the sturcture is eliminated.
                   To prevent the data loss all the data present in the structure is "stored in the file using save contacts" function.
                   Hence, This function plays a major role.
7.Exit :           This function terminates the program.
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
*Sample Execution : 
1] After start of application addressbook menu is displayed:
Address book menu
1.Add contact
2.search contact
3.Edit contact
4.Delete contact
5.Display contact
6.Save contact
7.Exit
Enter the option :

2] if user enters the option 1:
Enter the option : 1
Enter name: Preeti Maile
Enter mobile number: 7666515303
Enter mail ID: preeti@email.com
Saving...
Contact saved Successfully!!

------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
*/





#include <stdio.h>
#include "contact.h"

int main() {


    int choice, flag;
    AddressBook A1;                 //variable declaration of structure
    A1.contactCount=0;
    initialize(&A1);               //function call to load the contact from file to  array of structure

    starting() ;                   // function call for starting animation
    do                             //Loop runs till user selct the exit till send  addressbook menu is printing continuously
    {
    printf("Addressbook Menu:\n"); 
    printf("1.Create Contact\n");
    printf("2.Search Contact\n");
    printf("3.Edit Contact\n");
    printf("4.Delete Contact\n");
    printf("5.List all Contact\n");
    printf("6.Save Contact\n");
    printf("7.Exit\n");
    printf("Enter your choice:\n");
    if (scanf("%d",&choice) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid choice\n");
        flag = 1;
        continue;
    }

    flag=0;
    if(choice>=1 && choice<=6)
        flag=1;

    //Using switch case so the operations should run on user's choice
    switch(choice)                 
    {
        case 1:
            createContact(&A1);
            break;
        case 2:
            searchContact(&A1);
            break;
        case 3:
            editContact(&A1);
            break;
        case 4:
            deleteContact(&A1);
            break;
        case 5:
            listContacts(&A1);
            break;
        case 6:
            saveAndExit(&A1);
            printf("Saved to File!\n");
            break;
        case 7:
            exiting();
            break;
        default:
            printf("Invalid choice\n");
    }
    }while(flag);
    return 0;
}
