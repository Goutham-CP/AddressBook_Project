/*

Name : Goutham C P
Date : 28 / 4 / 2026 
Batch Id : 26001_059


Address Book Project : 

This project was designed to save N number of contacts and to perform the certain operations. 


It has Home Page Menu with following options :
  
1.Creating the Contacts that stores name,phone number, Email ID of a person.
2.Searching particular contact using
     ->Name
     ->Phone number
     ->Email ID
3.Editing the contact (Name,Phone number, Email at a time )
4.Deleting particular contact by searching and finding particular contact
5.List the available contacts
6.save those contacts in file(csv) and exits the process.

->By pressing any options from 1 to 6, we can perform desired operations....


Special Features : 


1.Includes array of structures which stores the contact details of person with structure members:
    ->Name
    ->Phone number
    ->Email ID

2.Validation of name ,Phone number and Email ID included.
     If name is validated then it will allow to enter phone number
     If phone number is validated, then it will allow to enter email
     If email validated, then it will save the contact in the array of structures.
     (CASCADED SERIAL WAY AND NOT PARALLEL)

     ->Users have three chances(re-attempts) to re‑enter Name, Phone, or Email if invalid. On success, the program moves forward
     ->If the user fails to provide a valid Name, Phone Number, or Email ID within three re-attempts, the system will automatically return to the home page.
     -> If a valid entry is made during those re-attempts, the process continues as normal.
   
    For Phone number and email, it will not allow to enter the duplicate (already exist).Every phone number and email will be unique.
    ->In edit option also, when we are editing phone number or email it will not accept when user enter the email/phone number which already exists in someother contact details.



3.If contact not found during search, it will direct to home page


4.We can edit and delete contact whenever we want.
   ->We can edit name,Phone number and email at a time and we can do until we exit.


4.File Concept was used for following (Save the contact and Load the contacts) :
  
      ->When program execution completed, the details created in array of structures will be lost. 
      ->To overcome the above issue , When we press choice as 6, it will save those contacts in the file and exits.
      ->When we execute the program,first it will read the data from the file and save those contacts in the array of structures.

5.Even if we press accidentally to choice we can come back using exit option


CODE WORKING STRUCTURE :

->When Program starts , it automatically loads the contacts from file.
->Menu will be displayed and user can enter their choice( options ) to perform.
->Any changes made(add,delete,edit ) will be saved in the memory(array of structures) until saved.
->By choosing save option, data is written permanantly to the file


*/







#include <stdio.h>
#include<stdlib.h>
#include<stdio_ext.h>
#include "contact.h"

int main() 
{
    int choice;
    char str[50];
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		

        printf("Enter your choice: ");
        scanf(" %[^\n]",str);

        choice=atoi(str);

        //scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                //s1
                //aveAndExit(&addressBook);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
              //  __fpurge(stdin);
        }
    } while (choice != 6);
    
    return 0;
}
