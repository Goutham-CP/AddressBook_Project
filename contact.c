#include <stdio.h>
#include<stdio_ext.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"
int searchoption=0;// option helps while searching phone no/mail uniqueness issue
int SearchEditArray[100];
int searchTrack=0;
int indexTrack=0;
int searchFlag=0;
int EditFlag=0;
int DeleteFlag=0;
int recordIndex;
void listContacts(AddressBook *addressBook) // Display the available contacts
{   
    printf("\n number of contacts is %d\n",addressBook->contactCount);

    if(addressBook->contactCount==0){
        printf("\nNo contacts exists... ");
    }else if(addressBook->contactCount>0){

    
     printf("\nName\t\t\tPhonenumber\t\temailid\n");
     
     for(int i=0;i<addressBook->contactCount;i++){
        
     printf("\n%-23s %-23s %-23s\n",addressBook->contact[i].name,addressBook->contact[i].phone,addressBook->contact[i].email);



    }// Sort contacts based on the chosen criteria
  }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    //FILE *fp=fopen("Contacts.txt",)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 


    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)  // Add / creating the contact details
{  

       int attemptcount=0;
       int exit=1;
       char namestr[30];
       char phonestr[20];
       char mailstr[30];
       int res2;
       int verification;
       char verificationstring[50];
       printf("\nEnter whether you typed by mistake? If yes, type 1 if No, type 2 ... ");
       scanf(" %[^\n]",verificationstring);
       verification=atoi(verificationstring);

       if(verification!=1 && verification!=2){
             while(!(verification==1 && verification==2)){
                    printf("\nEnter verification whether you typed by mistake? If yes, type 1 if No, type 2 ... ");
                    scanf(" %[^\n]",verificationstring);
                    verification=atoi(verificationstring);

                    if(verification==1 || verification==2){
                      break;
                    }


             }


       }

       if(verification==1){
          printf("\nExiting create contact function ... ");
          return ;

       }


       printf("\nEnter the details...");
    
       addressBook->contactCount=addressBook->contactCount+1;
       int i= addressBook->contactCount;

       printf("\n enter name... ");
        scanf(" %[^\n]",namestr);
 
        int res=Validatename(namestr);
 
     if(res==1){                     /// If name is valid, ask phone number
        printf("\nenter phone ... ");
        scanf(" %[^\n]",phonestr);
 
        int res1=ValidatePhone(phonestr,addressBook);  // Check phone number is valid
 
        if(res1==0){
           attemptcount=0;  //re attempt of 3 for phone number
           printf("\n3 re attempts left ... \n");
            while(res1==0){
             printf("Enter phone number again .. ");
               scanf(" %[^\n]",phonestr);
               attemptcount=attemptcount+1;
               res1=ValidatePhone(phonestr,addressBook);
               if(res1){   /// If valid number is entered in re attempts, break loop
 
                  break;
              }else if(res1==0 && attemptcount==3){
                    printf("\nAll attempts were over.. Directing to Home page\n");
                      exit=0;
                    addressBook->contactCount=addressBook->contactCount-1;
                     return;
                      break;
 
             }
 
        }
 
 
       }
 
      if(res1==1){   /// Ask Email id when phone number is valid
        printf("\nenter email.. ");
        scanf(" %[^\n]",mailstr);
        res2=ValidateEmail(mailstr,addressBook);

        if(res2==1){  /// Save contact is email is valid

        
        strcpy(addressBook->contact[i-1].name, namestr);
        strcpy(addressBook->contact[i-1].phone, phonestr);
        strcpy(addressBook->contact[i-1].email, mailstr);
        printf("\nContact saved successfully ... ");
        printf("\n");
        

        }else if(res2==0){  //If email is invalid, re attempt 3 times
            attemptcount=0;
             printf("\n3 re attempts left ... \n"); 

             while(res2==0){
                printf("Enter the email id ... ");
                scanf(" %[^\n]",mailstr);
                attemptcount=attemptcount+1;
                res2=ValidateEmail(mailstr,addressBook);
                if(res2){
                              // Break loop when valid mail entered in re attempts
                   break;
               }else if(res2==0 && attemptcount==3){
                      printf("All 3 attempts were over\n");
                       exit=0;
                       addressBook->contactCount=addressBook->contactCount-1;
                       return;
                       break;

              }

         }




      if(res2==1){ // Save contact if email is valid

         strcpy(addressBook->contact[i-1].name, namestr);
         strcpy(addressBook->contact[i-1].phone, phonestr);
         strcpy(addressBook->contact[i-1].email, mailstr);
         printf("\nContact was saved successfully ... ");
         printf("\n");

        }

        }
       }
     }else if(res==0){  // if first time entering name is invalid
           while(res==0){
             printf("Enter name again .. ");
             scanf(" %[^\n]",namestr);
             attemptcount=attemptcount+1;
             res=Validatename(namestr);
             if(res){  // in reattempts if name is valid
                break;
           }else if(res==0 && attemptcount==3){
                  printf("\nAll attempts were over.. Directing to Home page\n");
                   exit=0;
                   addressBook->contactCount=addressBook->contactCount-1;
                   return;
                   break;

          }

     }
       if(res==1){  // if valid name entered during reattempts 

        printf("\nenter phone... ");
         scanf(" %[^\n]",phonestr);



        int res1=ValidatePhone(phonestr,addressBook);

        if(res1==1){
            printf("\nenter email.. ");
         scanf(" %[^\n]",mailstr);
         res2=ValidateEmail(mailstr,addressBook);

        if(res2==1){
                           // save to contact is email is valid
        
        strcpy(addressBook->contact[i-1].name, namestr);
        strcpy(addressBook->contact[i-1].phone, phonestr);
        strcpy(addressBook->contact[i-1].email, mailstr);
        printf("\nContact was saved successfully ... ");
        printf("\n");

        }else if(res2==0){   // 3 re attempt for mail
            attemptcount=0;
             printf("\n3 re attempts left ... \n");

             while(res2==0){
                printf("Enter the mail id ... ");
                scanf(" %[^\n]",mailstr);
                attemptcount=attemptcount+1;
                res2=ValidateEmail(mailstr,addressBook);
                if(res2){
                             // if mail is valid in reattempts 
                   break;
               }else if(res2==0 && attemptcount==3){
                      printf("All 3 attempts were over\n");
                       exit=0;
                       addressBook->contactCount=addressBook->contactCount-1;
                       return;
                       break;

              }

         }




      if(res2==1){  // if email is valid, save contacts

         strcpy(addressBook->contact[i-1].name, namestr);
         strcpy(addressBook->contact[i-1].phone, phonestr);
         strcpy(addressBook->contact[i-1].email, mailstr);
         printf("\nContact was saved successfully ... ");
         printf("\n");

           }

         }                     
        }




         if(res1==0){   //  if phone number is not valid...
            attemptcount=0;
             printf("\n3 re attempts left ... \n");

             while(res1==0){
                printf("Enter the mobile number again ... ");
                scanf(" %[^\n]",phonestr);
                attemptcount=attemptcount+1;
                res1=ValidatePhone(phonestr,addressBook);
                if(res1){
                   break;
               }else if(res1==0 && attemptcount==3){
                       exit=0;
                       addressBook->contactCount=addressBook->contactCount-1;
                       return;
                       break;

              }

         }


      if(res1==1){  // if phone number is valid ... 

         printf("\nenter email.. ");
         scanf(" %[^\n]",mailstr);
         res2=ValidateEmail(mailstr,addressBook);

        if(res2==1){  // save contact if email is valid

        
        strcpy(addressBook->contact[i-1].name, namestr);
        strcpy(addressBook->contact[i-1].phone, phonestr);
        strcpy(addressBook->contact[i-1].email, mailstr);
        printf("\nContact was saved successfully ... ");
        printf("\n");

        }else if(res2==0){    //if email is invalid, 3 attempt process carried on
            attemptcount=0;
             printf("\n3 re attempts left ... \n");

             while(res2==0){
                printf("Enter the mail id again ... ");
                scanf(" %[^\n]",mailstr);
                attemptcount=attemptcount+1;
                res2=ValidateEmail(mailstr,addressBook);
                if(res2){

                   break;
               }else if(res2==0 && attemptcount==3){
                      printf("All 3 attempts were over\n");
                       exit=0;
                       addressBook->contactCount=addressBook->contactCount-1;
                       return;
                       break;

              }

         }




      if(res2==1){  // save contact if email is valid

         strcpy(addressBook->contact[i-1].name, namestr);
         strcpy(addressBook->contact[i-1].phone, phonestr);
         strcpy(addressBook->contact[i-1].email, mailstr);
         printf("\nContact was saved successfully ... ");
         printf("\n");

           }

         }


        }
     } 


    }
    
 }
    
}

void searchContact(AddressBook *addressBook) // Search the contact details of person 
{     int option=0;
      searchTrack=0; // track variable for numbe rof element found in search
      indexTrack=0;
      searchFlag=0;   // indicates whether contact found during search

      
      char searchString[30];
      char Searchoption[30];
      printf("\n------Welcome to Search -------\n");
      printf("Enter option to search  ... 1-Name  2-Phone number 3-Email 4-Exit... ");
      scanf(" %[^\n]",Searchoption);
      option=atoi(Searchoption);

      if(!(option>=1 && option <=4)){  // making sure only valid search options entered
        printf("\nInvalid input ... and beginning of 3 re attempts ...  \n");
        int attempt=0;
        while(!(option>=1 && option <=4)){  
           
             printf("Enter option to search  ... 1-Name  2-Phone number 3-Email 4-Exit... ");
             scanf(" %[^\n]",Searchoption);
             attempt+=1;
             option=atoi(Searchoption);
             if((option>=1 && option <=4)){
                   break;

             }
             if(attempt==3 && !(option>=1 && option <=4)){
                   printf("3 Re Attempts over ... Returning home ... \n");
                   return;
             }


        }



        
      }


      

    if(EditFlag==0 && DeleteFlag==0) { // id no edit or delete called search then use while loop until you exit
   
        if(option==4){
         printf("\nExiting from search Function ... \n");
         return;

      }


      while(option!=4){  // keep on continue until

          if(option==1){   // Search by name
             printf("\nEnter the name to search... ");
             scanf(" %[^\n]",searchString);

             int validname=Validatename(searchString);

             if(validname==1){
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].name,searchString)==0){
                  SearchEditArray[indexTrack]=i;
                  searchTrack=searchTrack+1;
                  searchFlag=1;
                   indexTrack=indexTrack+1;
                     }

                    }

                    if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                      printf("\nContact does not exists ... \n");
                    }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){ // print contact details
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");

                }
            
             printf("\n");    

             }else if(validname==0){
                 int attemptcount=0;
                  printf("\n3 re attempts left ... \n");

                 while(validname==0){
            printf("Enter the name ... ");
             scanf(" %[^\n]",searchString);
             attemptcount=attemptcount+1;
             validname=Validatename(searchString);
             if(validname){
                break;
           }else if(validname==0 && attemptcount==3){
                   printf("All 3 attempts were over\n");
                   return;
                   break;

          }

     }
       if(validname==1){  
                 for(int i=0;i<addressBook->contactCount;i++){ // if name is valid , search from addressbook name exists
                   if(strcmp(addressBook->contact[i].name,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                  printf("\nContact does not exists... \n");
                }
                                
                if(EditFlag==0 && DeleteFlag==0  && searchFlag==1){ // print the found contacts
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
 
             }

          }

        }



        if(option==2){  // Search by Phone number
             printf("\nEnter the Phone number to search... ");
             scanf(" %[^\n]",searchString);
             searchoption=1;
             int validnumber=ValidatePhone(searchString,addressBook);

             if(validnumber==1){ // if phone number is valid, search from the addressbook
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].phone,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                   printf("\nContact does not exists\n ");

                } 

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0;

             }else if(validnumber==0){ // validation for invalid numbers 
                 int attemptcount=0;
                  printf("\n3 re attempts left ... \n");

                 while(validnumber==0){
             printf("Enter the phone number ... ");
             scanf(" %[^\n]",searchString);
             attemptcount=attemptcount+1;
             validnumber=ValidatePhone(searchString,addressBook);
             if(validnumber){
                break;
           }else if(validnumber==0 && attemptcount==3){
                 printf("All 3 attempts were over\n");
                   searchoption=0;
                   return;
                   break;

          }

     }
       if(validnumber==1){ // if number is valid, search based on mobile number
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].phone,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                     printf("\nContact does not exists\n");

                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0; 
 
             }

          }

        }





        if(option==3){    // Search by Email ID
             printf("\nEnter the Email ID to search... ");
             scanf(" %[^\n]",searchString);
             searchoption=1;
             int validmail=ValidateEmail(searchString,addressBook);

             if(validmail==1){ // if mail id is valid, search based on name in addressbook
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].email,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                   printf("\nContact does not exists\n");

                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0;

             }else if(validmail==0){ // if mail id invalid validation steps
                 int attemptcount=0;
                  printf("\n3 re attempts left ... \n");

                 while(validmail==0){
             printf("Enter the mail id ... ");
             scanf(" %[^\n]",searchString);
             attemptcount=attemptcount+1;
             validmail=ValidateEmail(searchString,addressBook);
             if(validmail){
                break;
           }else if(validmail==0 && attemptcount==3){
                   printf("All 3 attempts were over\n");
                   searchoption=0;
                  return;
                   break;

          }

     }
       if(validmail==1){ //if mail id valid search based on mail id
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].email,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                  printf("\ncontact does not exists\n");

                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){ // display contact details
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0; 
 
             }

          }

        }
     //loop keep on continue until we press 4 to exit
     printf("Enter option to search  ... 1-Name  2-Phone number 3-Email 4-Exit ... ");
     searchFlag=0;
     searchTrack=0;
      scanf(" %[^\n]",Searchoption);
      option=atoi(Searchoption);

      if(!(option>=0 && option<=4)){

        printf("Invalid Input ... ");
      
      }

      if(option==4){
        printf("\nExiting the Search process ... \n");
        return;
      }



    }

  }


   if(EditFlag==1 || DeleteFlag==1){// this is same search functionality as above with difference is, it is used for edit and delete operations...
   //Therefore search and return to edit/delete and no while loop required... 
    if(option==4){
         printf("\nExiting from search Function ... \n");
         return;

      } // this is to exit whenever we want  sometimes accidentally pressed or feels to exit this will support

     if(option>=1 && option <=3){
          if(option==1){   // Search by name
             printf("\nEnter the name to search... ");
             scanf(" %[^\n]",searchString);

             int validname=Validatename(searchString);

             if(validname==1){ // check name is valid, then search from addressbook
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].name,searchString)==0){
                  SearchEditArray[indexTrack]=i;
                  searchTrack=searchTrack+1;
                  searchFlag=1;
                   indexTrack=indexTrack+1;
                     }

                    }

                    if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                      printf("\nContact does not exists ... \n");
                    }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");

                }
            
             printf("\n");    

             }else if(validname==0){ // If name is invalid, then validate with re attempts
                 int attemptcount=0;
                  printf("\n3 re attempts left ... \n");

                 while(validname==0){
            printf("Enter the name ... ");
             scanf(" %[^\n]",searchString);
             attemptcount=attemptcount+1;
             validname=Validatename(searchString);
             if(validname){
                break;
           }else if(validname==0 && attemptcount==3){
                   printf("All 3 attempts were over\n");
                   return;
                   break;

          }

     }
       if(validname==1){ // if name is valid during reattempts, then proceed to search name from addressbook
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].name,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                  printf("\nContact does not exists... \n");
                }
                                
                if(EditFlag==0 && DeleteFlag==0  && searchFlag==1){ // display the contact details
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
 
             }

          }

        }



        if(option==2){  // Search by Phone number
             printf("\nEnter the Phone number to search... ");
             scanf(" %[^\n]",searchString);
             searchoption=1;
             int validnumber=ValidatePhone(searchString,addressBook);

             if(validnumber==1){ // if phone number is valid then search based on number
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].phone,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                   printf("\nContact does not exists\n ");

                } 

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){  // display contact details
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0;

             }else if(validnumber==0){  // if number invalid, then validate by reattempt
                 int attemptcount=0;
                  printf("\n3 re attempts left ... \n");

                 while(validnumber==0){  
             printf("Enter the phone number ... ");
             scanf(" %[^\n]",searchString);
             attemptcount=attemptcount+1;
             validnumber=ValidatePhone(searchString,addressBook);
             if(validnumber){
                break;
           }else if(validnumber==0 && attemptcount==3){
                 printf("All 3 attempts were over\n");
                   searchoption=0;
                   return;
                   break;

          }

     }
       if(validnumber==1){ // if valid number entered using reattempts, search it
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].phone,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                     printf("\nContact does not exists\n");

                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0; 
 
             }

          }

        }





        if(option==3){    // Search by Email ID
             printf("\nEnter the Email ID to search... ");
             scanf(" %[^\n]",searchString);
             searchoption=1;
             int validmail=ValidateEmail(searchString,addressBook);

             if(validmail==1){ // if mail id is valid search using number in addressbook
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].email,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                   printf("\nContact does not exists\n");

                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){  // display the number
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0;

             }else if(validmail==0){ // if mail id invalid, validate 3 re attempts
                 int attemptcount=0;
                  printf("\n3 re attempts left ... \n");

                 while(validmail==0){
             printf("Enter the mail id ... ");
             scanf(" %[^\n]",searchString);
             attemptcount=attemptcount+1;
             validmail=ValidateEmail(searchString,addressBook);
             if(validmail){
                break;
           }else if(validmail==0 && attemptcount==3){
                   printf("All 3 attempts were over\n");
                   searchoption=0;
                  return;
                   break;

          }

     }
       if(validmail==1){ // during reattempts if valid mail entered , search using mail id in addressbook
                 for(int i=0;i<addressBook->contactCount;i++){
                   if(strcmp(addressBook->contact[i].email,searchString)==0){
                    SearchEditArray[indexTrack]=i;
                    searchTrack=searchTrack+1;
                    indexTrack=indexTrack+1;
                    searchFlag=1;
                     }
                }

                if(EditFlag==0 && DeleteFlag==0 && searchFlag==0){
                  printf("\ncontact does not exists\n");

                }
                if(EditFlag==0 && DeleteFlag==0 && searchFlag==1){ // display contact details
                 printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
                for(int i=0;i<searchTrack;i++){
        
                     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

                 }
                 printf("\n");
                }
                searchoption=0; 
 
             }

          }

        }


    }

  }
      

      
    
  
}

void editContact(AddressBook *addressBook)    //Editing the contact details of person
{ EditFlag=1;
  int attemptcount; 
  int editoption;
  int Serialindex; // serial number
  char editString[30];
	searchContact(addressBook);

  

  if(searchFlag==1){ // display available contacts based on searchFlag(global variable)
    printf("\n available contacts were...\n");
    printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\temailid\n");
  for(int i=0;i<searchTrack;i++){
        
     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);



    }
    char Serialindexstr[50];
    printf("\n enter the  serial number to be edited from the available list with max serial number %d... ",searchTrack);
    scanf(" %[^\n]",Serialindexstr);
    Serialindex=atoi(Serialindexstr);
// until you enter proper option within limit, it will keep on asking... 

    if(!(Serialindex>=1 && Serialindex<=searchTrack)){
         printf("\nInvalid input .. \n");
         
         while(!(Serialindex>=1 && Serialindex<=searchTrack)){
               printf("\n enter the  serial number to be edited from the available list with max serial number %d... ",searchTrack);
               scanf(" %[^\n]",Serialindexstr);
               Serialindex=atoi(Serialindexstr);               

               if((Serialindex>=1 && Serialindex<=searchTrack)){
                break;
               }

         }
       

        
    }

    char editst[50];

    printf("\n enter the option to edit... 1-Name  2-Phone number  3-Email 4-Exit... ");
    scanf(" %[^\n]",editst);

    editoption=atoi(editst);    
      
    if((!(editoption>=1 && editoption<=4))){ 
      printf("\nInvalid input... 3 re attempt starts\n");
      int attempt=0;
      while(!(editoption>=1 && editoption<=4)){
          printf("\n enter the option to edit... 1-Name  2-Phone number  3-Email ... ");
         scanf(" %[^\n]",editst);
         editoption=atoi(editst);
         attempt=attempt+1;
         if(attempt==3 && !(editoption>=1 && editoption<=4)){
            printf("\nAll 3 re attempts over . Returning to home page \n");
            return;
         }
         if((editoption>=1 && editoption<=4)){
        
                break;
         }

      }

      
    }

    if(editoption==4){
       printf("\nExiting from Edit Function ... \n");
       return;

    }
    

    /*if(!(Serialindex>=1 && Serialindex<=searchTrack)){
         printf("\nInvalid input .. \n");

       

         return ;
    }*/
    Serialindex=Serialindex-1;

    while(editoption!=4){

    if(editoption==1){

         printf("\nEnter the new name... ");
         scanf(" %[^\n]",editString);
         int validname=Validatename(editString);
         if(validname==1){ // if entered new name is valid, then edit in name section of particular contact
            strcpy(addressBook->contact[SearchEditArray[Serialindex]].name,editString);
            printf("\nName was edited successfully\n");
         }else if(validname==0){ // if name is invalid validate using 3 re attempts
           attemptcount=0;
            printf("\n3 re attempts left ... \n");

           while(validname==0){
            printf("Enter the name ... ");
             scanf(" %[^\n]",editString);
             attemptcount=attemptcount+1;
             validname=Validatename(editString);
             if(validname){
                break;
           }else if(validname==0 && attemptcount==3){
                   printf("All 3 Attempts were over\n");
                   EditFlag=0;
                   return;
                   break;

          }

     }
       if(validname==1){ // if new entered name is valid, edit in name of particular contacts
 
              strcpy(addressBook->contact[SearchEditArray[Serialindex]].name,editString);
              printf("\nName was edited successfully\n");
            
       }



    }

  }


   if(editoption==2){   // Editing the phone number of a person

         printf("\nEnter the new phone number ");
         scanf(" %[^\n]",editString);
         searchoption=1;
         int validnumber=ValidatePhone(editString,addressBook);
         searchoption=0;
         if(validnumber==1){
            recordIndex=SearchEditArray[Serialindex];
            int collect=DuplicateCheckBeforeEdit(addressBook,editString);

            if(collect==1){ // check if your entered numbers was not duplicate( exists in number of someother contact)
                strcpy(addressBook->contact[SearchEditArray[Serialindex]].phone,editString);
                printf("\nPhone number was edited successfully\n");
    
            }else if(collect==0){ // if number is duplicate , re enter unique number not exits in contacts book
                attemptcount=0;
                 printf("\n3 re attempts left ... \n");

                while(collect==0){
                  printf("Enter the phone number ... ");
                  scanf(" %[^\n]",editString);
                  attemptcount=attemptcount+1;
                  int val=ValidatePhone(editString,addressBook);
                  if(val==1){
                  collect=DuplicateCheckBeforeEdit(addressBook,editString);
                  }else if(val==0){
                    collect=0;
                  }
                  if(collect){
                    break;
                  }else if(collect==0 && attemptcount==3){
                        printf("All 3 attempts were over\n");
                        EditFlag=0;
                        return;
                        break; 
                  }
                }
                if(collect==1){ // if unique number and valid, then edit it...
                     strcpy(addressBook->contact[SearchEditArray[Serialindex]].phone,editString);
                     printf("\nPhone number was edited successfully\n");
                 
                }


            }


            
         }else if(validnumber==0){ // if number is not valid, then validate using 3 re attempts
           attemptcount=0;
            printf("\n3 re attempts left ... \n");

           while(validnumber==0){
             printf("Enter the phone number ... "); 
             scanf(" %[^\n]",editString);
             attemptcount=attemptcount+1;
             searchoption=1;
             validnumber=ValidatePhone(editString,addressBook);
             searchoption=0;
             if(validnumber){
                break;
           }else if(validnumber==0 && attemptcount==3){
                  printf("All 3 attempts were over\n");
                   EditFlag=0;
                   return;
                   break;

          }

     }
       if(validnumber==1){ // in reattempt is number is valid, check duplicate or not.
 
              recordIndex=SearchEditArray[Serialindex];
            int collect=DuplicateCheckBeforeEdit(addressBook,editString);

            if(collect==1){ // if no duplicate , then edit it ...
                strcpy(addressBook->contact[SearchEditArray[Serialindex]].phone,editString);
                printf("\nPhone number was edited successfully\n");

            }else if(collect==0){ // if number is duplicate, validate using 3 re attempts
                attemptcount=0;
                while(collect==0){
                  printf("Enter the phone number ... ");
                  scanf(" %[^\n]",editString);
                  attemptcount=attemptcount+1;
                  int val=ValidatePhone(editString,addressBook);
                  if(val==1){
                  collect=DuplicateCheckBeforeEdit(addressBook,editString);
                  }else if(val==0){
                    collect=0;
                  }
                  if(collect){
                    break;
                  }else if(collect==0 && attemptcount==3){
                        printf("All 3 attempts were over\n");
                        EditFlag=0;
                        return;
                        break; 
                  }
                }
                if(collect==1){
                     strcpy(addressBook->contact[SearchEditArray[Serialindex]].phone,editString);
                     printf("\nPhone number was edited successfully\n");

                }


            }


            
       }



    }


    }




    if(editoption==3){   // Editing the email id of person

         printf("\nEnter the new mailID ");
         scanf(" %[^\n]",editString);
         searchoption=1;
         int validmail=ValidateEmail(editString,addressBook);
         searchoption=0;
         if(validmail==1){  // if mail is valid, check whether it is unique
            recordIndex=SearchEditArray[Serialindex];
            int collect=DuplicateCheckMailBeforeEdit(addressBook,editString);

            if(collect==1){ // if not unique,validate using 3 reattempts if unique, then edit it...
              printf("\nEmail was edited successfully\n");
              strcpy(addressBook->contact[SearchEditArray[Serialindex]].email,editString);
             
            }else if(collect==0){
              attemptcount=0;
               printf("\n3 re attempts left ... \n");

              while(collect==0){
                printf("Enter the email Id ... ");
                scanf(" %[^\n]",editString);
                attemptcount=attemptcount+1;
                int val=ValidateEmail(editString,addressBook);
                if(val==1){
                  collect=DuplicateCheckMailBeforeEdit(addressBook,editString);
                }else if(val==0){
                  collect=0;
                }
                if(collect){
                  break;
                }else if(collect==0 && attemptcount==3){
                  printf("All 3 attempts were over\n");
                  EditFlag=0;
                  return;
                  break;
                }
              }
              if(collect==1){ // if valid mail and unique , then edit it... 
                  strcpy(addressBook->contact[SearchEditArray[Serialindex]].email,editString);
                  printf("\nEmail was edited successfully\n");
                
              }
            }
         }else if(validmail==0){ // if email invalid, validate with 3 re attempts
           attemptcount=0;
            printf("\n3 re attempts left ... \n");

           while(validmail==0){
            printf("Enter the email ... ");
             scanf(" %[^\n]",editString);
             attemptcount=attemptcount+1;
             searchoption=1;
             validmail=ValidateEmail(editString,addressBook);
             searchoption=0;
             if(validmail){
                break;
           }else if(validmail==0 && attemptcount==3){
                  printf("All 3 attempts were over\n");
                   EditFlag=0;
                   return;
                   break;

          }

     }
       if(validmail==1){ // if valid, check duplicate and then if unique , edit else validate using 3 re attempts
 
            recordIndex=SearchEditArray[Serialindex];
            int collect=DuplicateCheckMailBeforeEdit(addressBook,editString);

            if(collect==1){
              printf("\nEmail was edited successfully\n");
              strcpy(addressBook->contact[SearchEditArray[Serialindex]].email,editString);
              EditFlag=0;

            }else if(collect==0){
              attemptcount=0;
              while(collect==0){
                printf("Enter the email Id ... ");
                scanf(" %[^\n]",editString);
                attemptcount=attemptcount+1;
                int val=ValidateEmail(editString,addressBook);
                if(val==1){
                  collect=DuplicateCheckMailBeforeEdit(addressBook,editString);
                }else if(val==0){
                  collect=0;
                }
                if(collect){
                  break;
                }else if(collect==0 && attemptcount==3){
                  printf("All 3 attempts were over\n");
                  EditFlag=0;
                  return;
                  break;
                }
              }
              if(collect==1){
                  strcpy(addressBook->contact[SearchEditArray[Serialindex]].email,editString);
                  printf("\nEmail was edited successfully\n");
               
              }
            }
       }



    }


    }

// once edit is complete, until you press option 4, loop will keep on running....
    printf("\n enter the option to edit... 1-Name  2-Phone number  3-Email 4-Exit... ");
    scanf(" %[^\n]",editst);
    editoption=atoi(editst);

    if(editoption==4){
 // when exiting, display the edited contact using Serial number .... 
    printf("\n...........Updated Contact................\n");

    printf("\nName\t\t\tPhonenumber\t\temailid\n");
    printf("\n%-23s %-23s %-23s\n",addressBook->contact[SearchEditArray[Serialindex]].name,addressBook->contact[SearchEditArray[Serialindex]].phone,addressBook->contact[SearchEditArray[Serialindex]].email);



      printf("\n Editing Functionality over exiting ....\n");
      EditFlag=0;
      return;
    }else if(!(editoption>=1 && editoption<=4)){
      //     printf("editoption ... %d",editoption);
      

    }



  }



  }else if(searchFlag==0){ // if contact not found during search, exit return to main menu.... 
    printf("\nContact not exists\n");
    EditFlag=0;
    return;
  }
  
    
}


void deleteContact(AddressBook *addressBook) // Deleting the contact details of particular person
{ int i;
  int deleteoption;
  DeleteFlag=1;
  int deleteopt;
  int res=1;
  static int functioncount=0;
  static int returncount;
  functioncount=functioncount+1;
	searchContact(addressBook);


  //printf("\nreturncount at beginning of function  %d\n",returncount);
  //printf("\nfunctionncount at beginning of function is %d\n",functioncount);
  // Here i am deleting N number of times until exit is pressed,function keep on running(recursion)
    

  if(searchFlag==1){

   

    printf("\nTotal number of available contacts were...%d\n",searchTrack);// display number of contact details based on searchtrack(number of contacts found.....)
  printf("\nS.No\t\t\tName\t\t\tPhonenumber\t\t\temailid\n");
  for(int i=0;i<searchTrack;i++){
        
     printf("\n%d\t\t\t%-23s %-23s %-23s\n",i+1,addressBook->contact[SearchEditArray[i]].name,addressBook->contact[SearchEditArray[i]].phone,addressBook->contact[SearchEditArray[i]].email);

    }
   
    char deleteoptionstr[50];
    printf("\nEnter the S no to delete from the available list with maximum of %d  .. ",searchTrack);
    scanf(" %[^\n]",deleteoptionstr);
    deleteoption=atoi(deleteoptionstr);  //Enter serial number until u enter within limits(searchTrack).. reattempting happens....

    if(!(deleteoption>=1 && deleteoption<=searchTrack)){
      printf("\nInvalid input ..\n");
      while(!(deleteoption>=1 && deleteoption<=searchTrack)){
            printf("\nEnter the S no to delete from the available list with maximum of %d .. ",searchTrack);
            scanf(" %[^\n]",deleteoptionstr);
            deleteoption=atoi(deleteoptionstr);

            if((deleteoption>=1 && deleteoption<=searchTrack)){

                  break;

            }

      }

      
    }
// If proper Serial number entered, then it will delete particular contact detail by shifting .... 

    for( i=SearchEditArray[deleteoption-1];i<addressBook->contactCount-1;i++){

         strcpy(addressBook->contact[i].name,addressBook->contact[i+1].name);
         strcpy(addressBook->contact[i].phone,addressBook->contact[i+1].phone);
         strcpy(addressBook->contact[i].email,addressBook->contact[i+1].email);
    }
    i=i-1;
    addressBook->contactCount=addressBook->contactCount-1;
    printf("\nContact was deleted successfully... \n");
    DeleteFlag=0;
    //functioncount=functioncount+1;
    //printf("\nFunction count is %d\n",functioncount);
   do{
    char inputdelete[50];

     //printf("\nFunction count in loop %d\n",functioncount);

     if(returncount!=0){
      
    //  printf("\nreturncount is %d\n",returncount);
      //printf("\nfunctionncount is %d\n",functioncount);

      returncount=returncount-1;
      functioncount=functioncount-1;

      //printf("\nreturncount after dec is %d\n",returncount);
      //printf("\nfunctionncount after dec is %d\n",functioncount);

      if(returncount==1 && functioncount==1){  // Key concept for exiting and returning to main menu.... 
       // printf("\nhere... \n");
        returncount=returncount-1;
        functioncount=functioncount-1;
        //return;
      }
      return;
     }
    
    printf("Enter the input to delete ... 1-continue 2-Exit ...  ");  // apart from 1 and 2 if you enter something, it will keep on asking until you enter those....
    scanf(" %[^\n]",inputdelete);
     deleteopt=atoi(inputdelete);

    if(!(deleteopt>=1 && deleteopt<=2)){
        printf("\nInvalid input ... ");
       // deleteContact(addressBook);

    }
    if(deleteopt==1){
      deleteContact(addressBook);
    }

    if(deleteopt==2){
       printf("\nExiting Delete Function ... \n");     
       DeleteFlag=0;
       returncount=functioncount;
       if(returncount==1 && functioncount==1){
        returncount=returncount-1;
        functioncount=functioncount-1;
       }
       return;
       

    }


  }while(deleteopt!=2); // until option 2 pressed, loop will keep on running

   
}else if(searchFlag==0){ // if contact not found, return to main menu
       printf("\nContact not exists\n");
       DeleteFlag=0;
       returncount=functioncount;
       if(functioncount==1){
        returncount=returncount-1;
        functioncount=functioncount-1;
       }
      
       return;

}

}

int Validatename(char *namestr){  // Validation of name 
 

       int l=strlen(namestr);
    
       if(l<4){ // min 4 characters should be there in name .... 

            printf("\nERROR : Name should have atleast 4 characters ... \n");
            return 0;
       }



   int flag=1;
     for(int j=0;j<l;j++){ // unwanted characters not allowed .... 
          if((!(namestr[j]>='a' && namestr[j]<='z' ) && (!(namestr[j]>='A' && namestr[j]<='Z' ))&& (!(namestr[j]==' '))) ){
                printf("\nERROR : Invalid name ...\n ");
                 flag=flag&&0;
                 return flag;
    }

   }
   return flag;

 }




  int ValidatePhone(char *phonestr,AddressBook *addressBook){   // Validate phone number
    int lengthcheck=1;
    int charcheck=1;
    int lphone=strlen(phonestr);

    if(lphone!=10){          // length of phone number should be 10
      printf("\nERROR : Insufficient characters ... \n");
       return 0;
    }else if(lphone==10){

          if(!(phonestr[0]>='6' && phonestr[0]<='9')){  //phone number should begin from 6 to 9
                  printf("\nERROR: Phone number should start from 6 to 9\n");
                  return 0;

         }else if((phonestr[0]>='6' && phonestr[0]<='9')){

               for(int j=1;j<lphone;j++){

              if(!(phonestr[j]>='0' && phonestr[j]<='9')){  // Except digits nothing character should be there
                     printf("\nERROR : Unwanted character found ... \n");
                      return 0;
              }

          }
         if(searchoption==0 && EditFlag==0){
         for(int j=0;j<addressBook->contactCount;j++){ // Duplicate phone numbers not allowed

           if(strcmp(addressBook->contact[j].phone,phonestr)==0){
             printf("\nERROR: Phone number already exists ... \n");
             return 0;

       }else if((strcmp(addressBook->contact[j].phone,phonestr)!=0)){


        }

     }

    }

    }


 }
 return 1;

 }



 int ValidateEmail(char *mailstr,AddressBook *addressBook){  // Validate email

   int len=strlen(mailstr);
   int atcount=0;
   int dotcount=0;
   int atindex;
   int dotindex;
   int diff;
   const char *target=".com";
   int mindifference=5;
   int lengthTarget=strlen(target);

   if(len<=lengthTarget){ // mail string length should be min. 4
      printf("\nERROR: ");
      return 0;
   }

   if(!(mailstr[0]>='a' && mailstr[0]<='z')){  // mail start with lower case
      printf("\nERROR : mail id not begins with lower case ... \n");
      return 0;


   }else if((mailstr[0]>='a' && mailstr[0]<='z')){
           for(int i=1;i<len;i++){

              if((mailstr[i]>='A' && mailstr[i]<='Z')){  // upper case characters not allowed
                  printf("\nERROR: Upper case characters not allowed ... \n");
                   return 0;

              }

              if(((!(mailstr[i]>='a' && mailstr[i]<='z')) &&(!( mailstr[i]=='@')) &&(!( mailstr[i]=='.')) && (!(mailstr[i]>='0' && mailstr[i]<='9') ))){
                 printf("\nERROR: unwanted special characters are not allowed ... \n");                
                 return 0;
              } // unwanted special characters not allowed

           }

           for(int i=0;i<len;i++){
                if(mailstr[i]=='@'){
                  atcount=atcount+1;
                }

                if(mailstr[i]=='.'){
                  dotcount=dotcount+1;
                }

           }

           if(atcount!=1 || dotcount!=1){ // @ and . should be used one time 
            printf("\nERROR :  @ and . characters not used properly ... \n");
             return 0;
           }else if(atcount==1 && dotcount==1){
                    
            for(int i=0;i<len;i++){
                if(mailstr[i]=='@'){
                   atindex=i;     
                }

                if(mailstr[i]=='.'){
                  dotindex=i;
                }

           }
           diff=dotindex-atindex;

           if(diff<5){  // Between @ and . domain name should be atleast min 5 characters
             printf("\nERROR : Domain name should have minimum 5 characters ... ");
             return 0;

           }else if(diff>=5){ // unwanted characters not allowed in domain name
              
              for(int i=atindex+1;i<dotindex;i++){
                      if(!(mailstr[i]>='a' && mailstr[i]<='z')){
                                
                                printf("\nERROR : Unwanted character not allowed in domain name ...\n ");
                                return 0;

                      }

              }   


           }


            if(strcmp(mailstr+(len-lengthTarget),target)!=0){  // checks last 4 chars of mail id string is .com
                        printf("\nERROR: .com does not exists properly ...\n ");
                        return 0;
                      }



           }
        


   }
   if(searchoption==0 && EditFlag==0){   // Duplicate email ID are not allowed
   for(int j=0;j<addressBook->contactCount;j++){

           if(strcmp(addressBook->contact[j].email,mailstr)==0){
             printf("\nERROR: Mail ID already exists ... \n");
             return 0;

       }else if((strcmp(addressBook->contact[j].email,mailstr)!=0)){


        }

      }

   }

     return 1;
 }



 int DuplicateCheckBeforeEdit(AddressBook *addressBook,char *editString){
// This function to check duplicate Phonenumber in other contacts apart from specific contact to be edited
       for(int i=0;i<addressBook->contactCount;i++){
          if(i==recordIndex){
            continue;
          }

           if(strcmp(addressBook->contact[i].phone,editString)==0){
             printf("\nERROR: Phone number already exixts ... \n");
             return 0;

       }else if((strcmp(addressBook->contact[i].phone,editString)!=0)){


        }

      }
  return 1;

 }



 int DuplicateCheckMailBeforeEdit(AddressBook *addressBook,char *editString){
// This function to check duplicate Email ID in other contacts apart from specific contact to be edited
       for(int i=0;i<addressBook->contactCount;i++){
          if(i==recordIndex){
            continue;
          }

           if(strcmp(addressBook->contact[i].email,editString)==0){
             printf("\nERROR: Email Id already exixts ... \n ");
             return 0;


       }else if((strcmp(addressBook->contact[i].email,editString)!=0)){


        }

      }
  return 1;

 }


 