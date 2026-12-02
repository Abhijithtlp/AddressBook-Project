#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
for(int i=0;i<addressBook->contactCount-1;i++){
    for(int j=i+1;j< addressBook->contactCount;j++){
        int swap = 0;
        if(sortCriteria==1&& strcasecmp(addressBook->contacts[i].name,addressBook->contacts[j].name)>0){
            swap =1;
        } // if one choose 1 compare name with name case sensitive
         // strcmp >0 means i come alpahabeticaly after j so wrong ordr swap
         // == means equl ;<0 means first is less than second;>0 first is greater than second
        if(sortCriteria==2&& strcasecmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone)>0){
            swap =1;
        }
        if(sortCriteria==3&& strcasecmp(addressBook->contacts[i].email,addressBook->contacts[j].email)>0){
            swap =1;
        }
        if(swap){
            Contact temp = addressBook->contacts[i];
            addressBook->contacts[i] = addressBook->contacts[j];
            addressBook->contacts[j] = temp;
        }

    }
}

printf("\n<-------All contacts (%d) sorted------>\n",addressBook->contactCount);
for(int i=0;i<addressBook->contactCount;i++){
    printf("\n%d.Name : %s\n Phone: %s\n Email: %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
}

    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char str1[100];
    int res1 = 1;
do{
    printf("Enter the Name : ");
    scanf(" %[^\n]",str1);
     res1= validate_name(str1);
}while(res1!=0);

 char str2[100];
 int res2 = 1;
    do{
    printf("Enter Phone Number : ");
    scanf(" %[^\n]",str2);
    int duplicate1=0;
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(str2,addressBook->contacts[i].phone)==0)
        {
         printf("Duplicate Phone Number Found: \n");
         duplicate1 = 1;
         break;
        }

        }
        if(duplicate1==0){
            res2 = validate_phone(str2);
    }else{
        res2 = 1; // force duplicate again if  duplicate ask again
   }
    
}while(res2!=0);

char str3[100];
int res3 = 1;
do{
printf("Enter mail id: ");
scanf(" %[^\n]",str3);
int duplicate2 = 0;
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(str3,addressBook->contacts[i].email)==0)
        {
         printf("Duplicate email Found:\n");
         duplicate2 = 1;
         break;
        }
        
    }
    if(duplicate2==0){
            res3 = validate_email(str3);
        }
        else{
        res3 = 1; // force duplicate again if  duplicate ask again
   }
}while(res3!=0);
if(res1 == 0 && res2 == 0 && res3 == 0){
    strcpy(addressBook->contacts[addressBook->contactCount].name,str1);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,str2);
    strcpy(addressBook->contacts[addressBook->contactCount].email,str3);
     addressBook->contactCount++;
     printf("Contact saved succesfully!\n");
}

}


void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    char key[100];
    int choice,found=0;
    printf("\nSearch by:\n1. Name\n2. Phone\n3. Email\nEnter Choice: ");
    scanf("%d",&choice);
     printf("Enter search key: ");
     scanf(" %[^\n]",key);

     for(int i=0;i<addressBook->contactCount;i++){
        int match = 0;
        if(choice==1 && strstr(addressBook->contacts[i].name,key)!=NULL){
            match = 1;
        }if(choice==2 && strcasecmp(addressBook->contacts[i].phone,key)==0){
            match =  1;
        }if(choice==3 && strcasecmp(addressBook->contacts[i].email,key)==0){
            match =  1;
        }
        if(match){
            printf("\nFound at - %d\n",i+1);
            printf("Name: %s\n",addressBook->contacts[i].name);
            printf("Phone: %s\n",addressBook->contacts[i].phone);
            printf("Email: %s\n",addressBook->contacts[i].email);
            found=1;
        }
     }
     if(!found){
        printf("Contact not found!\n");
     }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    if(addressBook->contactCount==0){
        printf("Adress book is empty :\n");
        return;
    }

    // calling the search
    //int found1 = searchContact(addressBook);
    //if(found1 == 0){
    //    return;
    searchContact(addressBook);
    

    //edit
    int editpos;
    printf("\nIf contact was not found enter 0 to go back");
    printf("\nEnter the 'found at' number you want to edit(0 to cancel): ");
    scanf("%d",&editpos);
    if(editpos==0){
        printf("Edit cancelled\n");
        return;
    }
    int index = editpos-1;
    if(index<0 || index >=addressBook->contactCount){
        printf("Invalid position\n");
        return;
    }
    printf("\nEditing: %s\n",addressBook->contacts[index].name);
    printf("What to edit?\n1.Name\n2.Phone\n3.Email\nEnter choice: ");
    int editchoice;
    scanf("%d",&editchoice);
    char newvalue[100];
    int res4;
    if(editchoice==1){
        do{
            printf("Enter new name: ");
            scanf(" %[^\n]",newvalue);
            res4 = validate_name(newvalue);
            if(res4!=0){
                printf("Invalid name Try again\n");
            }
         } while(res4!=0);
            strcpy(addressBook->contacts[index].name,newvalue);
        }
        else if(editchoice ==2){
            do{
    
            printf("Enter new phone: ");
            scanf(" %[^\n]",newvalue);
            res4 = validate_phone(newvalue);
            if(res4!=0){
                printf("Invalid phone Try again\n");
            }
         } while(res4!=0);
            strcpy(addressBook->contacts[index].phone,newvalue);
        }

        else if(editchoice ==3){
            do{
    
            printf("Enter new email: ");
            scanf(" %[^\n]",newvalue);
            res4 = validate_email(newvalue);
            if(res4!=0){
                printf("Invalid phone Try again\n");
            }
         } while(res4!=0);
            strcpy(addressBook->contacts[index].email,newvalue);
        }else{
            printf("Invalid choice\n");
            return;
        }
        printf("Contact updated succesfully!\n");
            }

        
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    if(addressBook->contactCount==0){
        printf("Adress book is empty :\n");
        return;
    }

    searchContact(addressBook);

    int editpos;
    printf("\nIf contact was not found enter 0 to go back");
    printf("\nEnter the 'found at' number you want to delete(0 to cancel): ");
    scanf("%d",&editpos);
    if(editpos==0){
        printf("Delete cancelled\n");
        return;
    }
    int index = editpos-1;
    if(index<0 || index >=addressBook->contactCount){
        printf("Invalid position\n");
        return;
    }
    // shifting left for delete
    for(int i=index;i<addressBook->contactCount-1;i++){
        addressBook->contacts[i] = addressBook->contacts[i+1];
    }
    addressBook->contactCount--;
    
    printf("Contact deleted succesfully\n");
}

                 // user made function


int validate_name(char *str1){
    for(int i=0;i<str1[i]!='\0';i++){
        if(!((str1[i] >= 'A' && str1[i] <= 'Z' || str1[i] >= 'a' && str1[i] <= 'z' || str1[i] == ' ' || str1[i] =='.'))){
            printf("Invalid input\n");
            return 1;
        }
    }
    return 0;
}
int validate_phone(char *str2){
 if(strlen(str2)!=10){
    printf("Invalid input\n");
    return 1;
 }
    for(int i=0;str2[i]!='\0';i++){
        if(str2[i]>='0' && str2[i]<='9'){
            continue;
        }else{
            printf("Invalid input\n");
            return 1; // 1 invalid
        }
    }
    return 0; // 0 valid

 }
 
int validate_email(char *str3){
int at_count = 0; // how many @ are there should be only 1
int at_pos = -1; // position of @ -1 = not found yet
int dot_pos = -1; // position of . 
int lenstr3 = strlen(str3);  // len of str3
if(lenstr3 ==0 ){
    return 0;
}
for(int i=0;str3[i]!='\0';i++){
    if(str3[i] == '@'){
        at_count++;
        at_pos = i;
    }
    if(str3[i] == '.'){
        dot_pos = i;
    }
    // no space allowed
    if(str3[i] == ' '){
        printf("Invalid input. \n");
        return 1; // invalid 1;
    }
}
// must have atlest one @,@cant be first,must have atleast one dot,dot must be atleast 2 chars after @,dot cant be last
if(at_count!=1 || at_pos==0 || dot_pos == -1 || dot_pos<at_pos+2 || dot_pos == lenstr3-1){
    printf("Invalid input\n");
    return 1;
}
return 0;// valid 0


}

