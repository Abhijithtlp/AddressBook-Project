#include <stdio.h>
#include "file.h"
#include<string.h>

void saveContactsToFile(AddressBook *addressBook) {

    FILE *fp = fopen("contacts.txt","w"); // in write mode
    if(fp==NULL){ // cannot open
        printf("Failed to open file\n");
        return;
    }
    for(int i=0;i<addressBook->contactCount;i++){
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
  fclose(fp);
  printf("Contacts saved to file (%d contacts)\n",addressBook->contactCount);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt","r"); // in read mode
    if(fp==NULL){ // cannot open
        return;
    }
    char line[200]; // buffer
    addressBook->contactCount=0; //start as fresh
    // should read until file ends
    while(fgets(line,sizeof(line),fp)!=NULL){
        char *name = strtok(line,","); //cut at first coma
        char *phone = strtok(NULL,",");//cut at next coma
        char *email = strtok(NULL,"\n");
        if(name && phone && email){
            strcpy(addressBook->contacts[addressBook->contactCount].name,name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
            strcpy(addressBook->contacts[addressBook->contactCount].email,email);
            addressBook->contactCount++;
        }

    }

fclose(fp);
}
