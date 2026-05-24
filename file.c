#include <stdio.h>
#include <errno.h>
#include<string.h>
#include "file.h"
#include<stdlib.h>

void saveContactsToFile(AddressBook *addressBook){


    int verification;
  char verificationstr[50];
   printf("\nDo you want to save contacts  ? If yes , type 2 . If no. type 1 ... ");
   scanf(" %[^\n]",verificationstr);
   verification=atoi(verificationstr);
  
   if(verification!=1 && verification!=2){

       while(1){
             printf("\nDo you want to save contacts  ? If yes , type 2 . If no. type 1 ... ");
            scanf(" %[^\n]",verificationstr);
            verification=atoi(verificationstr);          
            if(verification==1 || verification==2){
                break;

            }

       }



   }


   if(verification==1){
       printf("\nOk. Exiting the Save and Exit Function ... \n");
       return;

   }

     FILE *fp = fopen("Contacts.txt","w");

     if(fp==NULL){
           printf("Error opening file: %s\n", strerror(errno));
     }
    else if(fp!=NULL){
    
     fprintf(fp,"#%d\n",addressBook->contactCount);

     for(int i=0;i<addressBook->contactCount;i++){
      fprintf(fp,"%s,%s,%s\n",addressBook->contact[i].name,addressBook->contact[i].phone,addressBook->contact[i].email);
     }
    fclose(fp);
    
    }
  
  }


 void loadContactsFromFile(AddressBook *addressBook){

    FILE *fp=fopen("Contacts.txt","r");


    if(fp!=NULL){
    fscanf(fp,"#%d\n",&(addressBook->contactCount));
    for(int i=0;i<addressBook->contactCount;i++){
      fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contact[i].name,addressBook->contact[i].phone,addressBook->contact[i].email);
    }

   fclose(fp);
  }

 }