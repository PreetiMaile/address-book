//Including all the require header files

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "contact.h"
#include "file.h"
#include "populate.h"

static void sleep_ms(unsigned int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000U);
#endif
}

static const char *case_insensitive_strstr(const char *haystack, const char *needle)
{
    if (*needle == '\0')
        return haystack;

    for (; *haystack != '\0'; haystack++)
    {
        const char *h = haystack;
        const char *n = needle;
        while (*h != '\0' && *n != '\0' &&
               tolower((unsigned char)*h) == tolower((unsigned char)*n))
        {
            h++;
            n++;
        }
        if (*n == '\0')
            return haystack;
    }
    return NULL;
}

static void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void print_contact_row(int serial, const Contact *contact)
{
    printf("%d\t%s\t%s\t%s\n", serial, contact->name, contact->phone, contact->email);
}

//This function prints conatact details from structure to screen
void listContacts(AddressBook *addressBook) 
{
    if(addressBook->contactCount == 0)              //checks if there are nay contact present in structure or not
        printf("No Contact is Present!\n");
    else
    {
    printf("Contact List...\n");

    for(int i = 0; i < 80; i++)   
        printf("-");
    printf("\n");

    printf("%-5s\t%-20s\t%-15s\t%-30s\n", "Sr.No", "Name", "Mobile No.", "Mail_ID");

    for(int i = 0; i < 80; i++)   
        printf("-");
    printf("\n");

    //printing details one by one using loop
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d\t",i+1);
        printf("%-20s\t",addressBook->contacts[i].name);
        printf("%-15s\t",addressBook->contacts[i].phone);
        printf("%-30s\n",addressBook->contacts[i].email);
    }
    }

}

//This function loads contacts from file to structure using function
void initialize(AddressBook *addressBook) 
{
     loadContactsFromFile(addressBook);             //function call
}


//This function print the details from strcture to file 
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook);               //function call
}


//Add new conatct to addressbook structure
void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full (max %d contacts).\n", MAX_CONTACTS);
        return;
    }

    char phone[20], email[50];                                                    // string to store mobile no and email
    printf("Enter name: ");                                                      // promting user to enter name
    scanf(" %49[^\n]",addressBook->contacts[addressBook->contactCount].name);    // storing user input to structure
    
    valid_phone(addressBook, phone);                                             //function call to validate mobile number
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);       //storing mobile no. to structure
    valid_email(addressBook, email);                                             //function call to validate email
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);       //storing email to structure

    addressBook->contactCount++;                                                 //after adding each conatct incrementing count of contact

    saving();                                                                    //function call for save animation
}


//This function search a contact from structure and prints it
void searchContact(AddressBook *addressBook) 
{
    //printing search menu
    printf("Search Menu:\n");
    printf("1. Search by Name:\n");
    printf("2. Search by Mobile_No.:\n");
    printf("3. Search by Mail ID:\n");
    int choice;                                                             //declaring variable to store user's choice
    printf("Enter your choice: ");                                          //prompting user to enter choice
    if (scanf("%d",&choice) != 1)
    {
        clear_input_buffer();
        printf("Enter valid choice\n");
        return;
    }

    char query[50];
    switch(choice)
    {
        case 1:
            printf("Enter the name to be searched: ");
            scanf(" %49[^\n]", query);
            break;
        case 2:
            printf("Enter the mobile number to be searched: ");
            scanf(" %19s", query);
            break;
        case 3:
            printf("Enter the email to be searched: ");
            scanf(" %49s", query);
            break;
        default:
            printf("Enter valid choice\n");
            return;
    }

    int count = 0;
    for(int i=0;i<addressBook->contactCount;i++)
    {
        const char *field = (choice == 1) ? addressBook->contacts[i].name
                          : (choice == 2) ? addressBook->contacts[i].phone
                                          : addressBook->contacts[i].email;
        if(case_insensitive_strstr(field, query) != NULL)
        {
            print_contact_row(i+1, &addressBook->contacts[i]);
            count++;
        }
    }
    if(!count)
        printf("Contact not Found\n");
}

//This function edites the present conatct according to user's need
void editContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("No Contact is Present!\n");
        return;
    }

    searchContact(addressBook);                                 //Before editing we need to search the conatct soo function call of search function
    int index, choice;      

    printf("Select the index of contact to be edited:");                     //prompting user to select the index of conatct to be edited
    if (scanf("%d",&index) != 1 || index < 1 || index > addressBook->contactCount)
    {
        clear_input_buffer();
        printf("Invalid contact index\n");
        return;
    }

    //Displaying edit menu
    printf("Edit Menu..\n");
    printf("1. Edit Name\n");
    printf("2. Edit Mobile No.\n");
    printf("3. Edit Email\n");
    
    printf("Enter your choice: ");
    if (scanf("%d",&choice) != 1)
    {
        clear_input_buffer();
        printf("Enter valid input\n");
        return;
    }

    switch(choice)
    {
        case 1:
        {
            char name[50];                                              //string to store user input
            printf("Enter new name: ");
            scanf(" %49[^\n]",name);                                    //return user input
            strcpy(addressBook->contacts[index-1].name, name);         //copying new name by replacing old name with new
            break;
        }
        case 2:
        {
            char phone[20];
            valid_phone(addressBook, phone);                            //valid function call to validdate whether user has enter valid mobile number or not
            strcpy(addressBook->contacts[index-1].phone, phone);        //storing new mobile no.
            break;
        }
        case 3:
        {
            char email[50];
            valid_email(addressBook, email);                            //function call to validate email id
            strcpy(addressBook->contacts[index-1].email, email);        //storing new mail id 
            break;
        }
        default:
            printf("Enter valid input\n");
            return;
    }  
    editing();
}

void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("No Contact is Present!\n");
        return;
    }

    searchContact(addressBook);                             //search function call
    int index;                                      //variables to store index of contact to be deleted and user's choice

    printf("Select the index of contact to be Deleted: ");
    if (scanf("%d",&index) != 1 || index < 1 || index > addressBook->contactCount)
    {
        clear_input_buffer();
        printf("Invalid contact index\n");
        return;
    }
    
    //shifting details to the index of cobatct to be deleted 
    for(int i = index-1;i<addressBook->contactCount-1;i++)             //loop runs till no of conatct present in addressbook
        addressBook->contacts[i]=addressBook->contacts[i+1];
    addressBook->contactCount--;                                       //after shifting decrementing value of contactcount
    deleting();
}

void valid_phone(AddressBook *addressBook, char *phone)
{   
    mobile_no :                                                            //label for goto to jump here
    printf("Enter Mobile No.: ");                                            //prompting user to enter mobile number
    scanf("%19s",phone);                                                       //stores user input
    
    for(size_t i=0;i<strlen(phone);i++)
    {
    if(!isdigit((unsigned char)phone[i]))                                     //checks if all char are digits or not 
    {
        printf("Mobile number should contain only digits\n");
        goto mobile_no;                                                     // if any character is not digit complier jumps to label mobile_no
    }
    }

    if(strlen(phone) != 10)                                               //checks if input has exactly 10 digits
    {
        printf("Mobile number should contain 10 Digits only\n");
        goto mobile_no;                                                 //if lenght of input is not 10 , it jumps to label and prompt user to re enter mobile number
    }

    //checks if user have enter unique mobile number 
    for(int i=0;i<addressBook->contactCount;i++)                    //it compare user input to every mobile no present in addressbook
    {
        if(!strcmp(addressBook->contacts[i].phone, phone))           
        {
            printf("This mobile number already exists in your contact list. Please enter a unique number\n");
            goto mobile_no;                                        //if same number is found it jumps to label
        }
    }
    
       
}

void valid_email(AddressBook *addressBook, char* email)
{
    char ch='@';
    char *index = NULL;                             //char pointer to store address
    int count=0;                                    //store the occurence of '@' in email

    email :                                         //label for goto to jump here
    printf("Enter Email_ID: ");                     //prompting user to enter emil
    scanf("%49s",email);                            //storing user input
    
    count=0;
    index=NULL;
    for(size_t i=0;i<strlen(email);i++)             //loop run upto len of string
    {
        if(email[i] == ch)                          //checks for '@'
        {
            index=email+i;                          //if found address of '@' store in pointer index
            count++;                                //incrementing count value
        }
    }
    if(count != 1 || index == email)                                       
    {
        printf("Mail_ID should contain '@' once with a username before '@'\n");
        goto email;                                 //if count value is not 1 jumps to label email and ask user to enter valid email
    }

    char*res=strstr(email,".com");                  //searching for ".com" in entered email using strstr function
    if(res == NULL)
    {
        printf("Mail_ID should contain '.com'\n");
        goto email;                                 // if not found prompt user to enter valid email and jumps to label 'email'
    }

    if(strcmp(res, ".com"))                         //
    {
        printf("Please enter valid Mail_ID\n");
        goto email;
    }

    if(res == (index+1))                               //checks for the domain by address of '@' and ".com"
    {
        printf("Please enter doamain name (i.e @abc.com)\n");
        goto email;                                    // if no name is found between '@' and ".com"  goto label
    }

    for(int i=0;email[i] != '@';i++)                            //checks if email has only lowercase characters before '@'
    {
    if(!islower((unsigned char)email[i]))
    {
        printf("Maild_ID should contain only lowercase alphabets\n");//prompting user to enter only lowercase characters
        goto email;                                              // if other char is found it jumps to label and aks user to enter valid email
    }
    }

    for(int i=0;i<addressBook->contactCount;i++)                //checks whether entered email is unique 
    {
        if(!strcmp(addressBook->contacts[i].email, email))
        {
            printf("This Mail_ID already exists in your contact list. Please enter a unique Mail_ID\n");//prompting user to enter unique email
            goto email;                                         // if duplicate is found go to label and ask user to re-enter email
        }
    }
}

static void animate_progress(const char *label, int start, int end, int step, const char *done_msg)
{
    for (int i = start; (step > 0) ? (i <= end) : (i >= end); i += step) {
        printf("%s ---- %d%%\r", label, i);
        fflush(stdout);
        sleep_ms(50);
    }
    sleep_ms(1000);
    printf("%s\n", done_msg);
    sleep_ms(1000);
}

static void animate_action(const char *verb, const char *done_msg)
{
    for (int i = 0; i < 8; i++)
    {
        printf("%s", verb);
        for (int j = 0; j < (i % 4) + 1; j++)
        {
            printf(".");
        }
        printf("\r");
        fflush(stdout);
        sleep_ms(150);
    }
    printf("%s\n", done_msg);
}

void starting() 
{
    animate_progress("Starting", 0, 100, 1, "Application started!!");
}

void saving() 
{
    animate_action("Saving", "Contact Saved Successfully!!");
}

void editing() 
{
    animate_action("Editing", "Contact Edited Successfully!!");
}

void deleting() 
{
    animate_action("Deleting", "Contact Deleted Successfully!!");
}

void exiting() 
{
    animate_progress("Exiting", 100, 0, -1, "Application Exited!!");
}
 

