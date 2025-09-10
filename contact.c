#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook)
{// Sort contacts based on the chosen criteria
  if(addressBook->contactCount==0)
  {
    printf("Atleast create one contact to list the Details\n");
    return;
  }
  int ch=0;//If the user gave other than menu options
  do{
  printf("\nChoose a criteria to list the Details\n");
  printf("1.Sort by name and list\n");
  printf("2.Sort by phone and list\n");
  printf("3.Sort by email Id and list\n");
  printf("4.List only without sorting(option applicable only if no previous sorting is done)\n");
  printf("5.<-Back\n");
 
  printf("Enter your choice : ");
  scanf("%d",&ch);
  //...
  if(ch==0)
  {
    printf("Invalid input\n");
    return;
  }
  //...
   
  switch(ch)
  {
    case 1: sort_name(addressBook);
              print_list(addressBook);
              break;
    case 2: sort_mob(addressBook);
              print_list(addressBook);
              break;
    case 3: sort_mail(addressBook);
              print_list(addressBook);
              break;
    case 4: print_list(addressBook);
              break;
    case 5:  return;
              break;
    default : printf("Enter a Valid option\n");
   }
 
  }while(ch!=5);

}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    char name[50],mob[11],mail[40];
    int ret,ret1;
    //...................Code for NAME VALIDATION
     ret=0;
     ret1=0;
    do{
      char ch;
      printf("%s",(ret==0 && ret1==0) ?"Enter name\n":"Re-enter name\n");
      scanf(" %[^\n]",name);
      ret1=uniq_name(name, addressBook);
      if(ret1==2)
      {
        printf("To prevent ambiguity for you in future with name\n");
        printf("Do you want to proceed with same name (y/n) : ");
        scanf(" %c",&ch);
        if(ch=='n'|| ch=='N')
        {
          ret1=1;
        }
        else
        {
          ret1=0;
        }
      } 
      //Unique is not compulsory
      ret=name_invalid(name);
      //checking for unique
    if(ret==1)
      printf("Enter a valid Name\n");  
 }
      
    while(ret||ret1);  //Note :Here unique is not compulsory so looping canges


    //...................Code for MOBILE NUMBER VALIDATION
    ret=0;
    ret1=0;
  do{
    printf("%s",(ret==0 && ret1==0)?"Enter Mobile number\n":"Re-enter Mobile number\n");
    scanf("%s",mob);
    ret=mob_invalid(mob);
    ret1=uniq_mob(mob, addressBook);
    
    if(ret==1)
     printf("Enter a Valid mobile number\n");
  }
  while(ret||ret1);

  //........................Code for EMAIL VALIDATION
    ret=0;
    ret1=0;
  do{
    printf("%s",(ret==0 && ret1 ==0 )?"Enter email id\n":"Re-enter email id\n");
    scanf("%s",mail);
    ret=mail_invalid(mail);
    //Checking for unique
    ret1=uniq_mail(mail, addressBook);
     
    if(ret==1)
     printf("Enter a valid mail id\n");
  }
  while(ret||ret1);

  //To store in the struct called address book
  strcpy(addressBook->contacts[addressBook->contactCount].name,name);
  strcpy(addressBook->contacts[addressBook->contactCount].phone,mob);
  strcpy(addressBook->contacts[addressBook->contactCount].email,mail);

  /* Only for printing--Remove------------after-- check------*/
  printf("------------------Stored Details are----------------------------\n");
  printf("%s\n",addressBook->contacts[addressBook->contactCount].name);
  printf("%s\n",addressBook->contacts[addressBook->contactCount].phone);
  printf("%s\n",addressBook->contacts[addressBook->contactCount].email);
  
   addressBook->contactCount++;
}


void searchContact(AddressBook *AddressBook)
{
  char ch;
  int inv=0,back=0;
  do{
  printf("%s", back==0 ? "Search By Using\n": "Keep Searching for....\n");
  printf("1.Name\n");
  printf("2.Mobile number\n");
  printf("3.Mail ID\n");
  printf("4.Back\n");
  printf("Enter a Choice to Search\n");
  scanf(" %c",&ch);
  switch(ch)
  {
    case '1': back=srch_name(AddressBook);
              break;
    case '2': back=srch_mob(AddressBook);
              break;
    case '3': back=srch_mail(AddressBook);
              break;
    case '4': return;
              break;
    default: printf("Enter a valid choice\n");
             inv=1;
             break;
  }
  }
  while(inv||back);
  //
    /* Define the logic for search */
}

void editContact(AddressBook *addressBook)
{ char ch;
  int inv=0,back=0;
  do{
  printf("%s", back==0 ? "Edit By Using\n": "Make edit by....\n");
  printf("1.Name\n");
  printf("2.Mobile number\n");
  printf("3.Mail ID\n");
  printf("4.Back\n");
  printf("Enter a Choice to Edit\n");
  scanf(" %c",&ch);
  switch(ch)
  {
    case '1': back=edit_name(addressBook);
              break;
    case '2': back=edit_mob(addressBook);
              break;
    case '3': back=edit_mail(addressBook);
              break;
    case '4': return;
              break;
    default: printf("Enter a valid choice");
             inv=1;
             break;
  }
  }
  while(inv||back);
    /* Defined the logic for Editcontact */
}

void deleteContact(AddressBook *addressBook)

{char ch;
  int inv=0,back=0;
  do{
  printf("%s", back==0 ? "Delete By Using\n": "Keep Deleting by using....\n");
  printf("1.Name\n");
  printf("2.Mobile number\n");
  printf("3.Mail ID\n");
  printf("4.Back\n");
  printf("Enter a Choice to Delete\n");
  scanf(" %c",&ch);
  switch(ch)
  {
    case '1': back=del_name(addressBook);
              break;
    case '2': back=del_mob(addressBook);
              break;
    case '3': back=del_mail(addressBook);
              break;
    case '4': return;
              break;
    default: printf("Enter a valid choice");
             inv=1;
             break;
  }
  }
  while(inv||back);
    /* Defined the logic for deletecontact */
}

//..............................Own Defined Functions for create contact.......................................................................//
//---------------Name Validation
int name_invalid(const char *name)
{
  int invalid=0;
  int len=strlen(name);
    for(int i=0;i<len;i++)
    {
        if(name[i]==' ')
        {
            continue;
        }
    if(!isalpha(name[i]))
    {
      invalid=1;
      break;
    }
 }
 return invalid;

}
//-------------------------Mobile Validation
int mob_invalid(const char *mob)
{
  int i;
    for(i=0;i<10;i++)
    {
      if(!isdigit(mob[i]))
      {
        return 1;//Invalid

      }
    }
    if(strlen(mob)!=10)
    {
      return 1;//Invalid
    }
    return 0;//Valid
}
//--------------------------------- MAIL Validation
int mail_invalid(const char * mail)
{
  int invalid=0;
  if(mail[0]=='@' || mail[strlen(mail)-1]=='.')
      invalid=1;
    else
     invalid=0;
    int atc=0,dtc=0,start1=0,start2=0;
    int j=0;
    while(mail[j]!='\0')
    {
      if(mail[j]=='@')
      {
      atc+=1;
      j++;
      continue;
      }
      if(mail[j]=='.')
      {
      dtc+=1;
      j++;
      continue;
      }
      if(mail[j]>='0' && mail[j]<='9')
      {
         j++;
        continue;
      }
      if(mail[j]>='A' && mail[j]<='Z')
      {
        invalid=1;
        break;
      }
      j++;
    }
    for(int i=0;mail[i]!='@';i++)
    {
      start1=i;
      if(mail[i]=='.')
      {
        continue;
      }
      if(!isalnum(mail[i]))
      {
        invalid=1;
        break;
      }
    }
    for(int i=start1+2;mail[i]!='.';i++)
    {
      start2=i;
      if(!isalpha(mail[i]))
      {
        invalid=1;
        break;
      }
    }
    for(int i=start2+2;i<strlen(mail);i++)
    {
      if(!isalpha(mail[i]))
      {
        invalid=1;
        break;
      }
    }
    if(atc>1 && dtc>3)
     invalid=1;
    return invalid;
}
//...................................Own Defined Functions for the Search Contact..............................................................//
//...............................Search by name
int srch_name(AddressBook * adbk)
{
  char ch, name_srch[30];
      int ret,found=0,ind;
    //Code for NAME VALIDATION in searching
     ret=0;
    do{
      printf("%s",ret==0 ?"Enter a name to search\n":"Re-enter a name to search\n");
      scanf(" %[^\n]",name_srch);
      ret=name_invalid(name_srch);
    if(ret)
      printf("You Entered an invalid Name\n");  
    } 
    while(ret);

  for(int i=0;i<adbk->contactCount;i++)
  {
    if(strcmp(name_srch,adbk->contacts[i].name)==0)
    {
    found=1;
    break;
    }
  }
  if(found)
  {
    printf("Name found\nDo you want to dispaly those details (y/n): ");
    scanf(" %c",&ch);
    if(ch=='y'||ch=='Y')
    {
    for(int i = 0; i < adbk->contactCount; i++)
      {
        if(strcmp(name_srch, adbk->contacts[i].name) == 0)
        {
          printf("Name  :%s\n", adbk->contacts[i].name);
          printf("Phone :%s\n", adbk->contacts[i].phone);
          printf("Email :%s\n", adbk->contacts[i].email);
          printf("-----------------------------\n");
        }
      }

    }
  }
  else
  {
    printf("Not found\n");
    return 1; //making return to get opt again and again
  }

}
//.........................................Search by Mobile
int srch_mob(AddressBook * adbk)
{
  char ch, mob_srch[20];
      int ret,found=0,ind;
    //Code for NAME VALIDATION in searching
     ret=0;
    do{
      printf("%s",ret==0 ?"Enter a Valid Mobile number to search\n":"Re-enter a Valid mobile number to search\n");
      scanf(" %[^\n]",mob_srch);
      ret=mob_invalid(mob_srch);
    if(ret)
      printf("You Entered an invalid mobile number\n");  
    } 
    while(ret);

  for(int i=0;i<adbk->contactCount;i++)
  {
    if(strcmp(mob_srch,adbk->contacts[i].phone)==0)
    {
    found=1;
    ind=i;
    }
  }
  if(found)
  {
    printf("Mobile number found\nDo you want to dispaly those details (y/n): ");
    scanf(" %c",&ch);
    if(ch=='y'||ch=='Y')
    {
      printf("%s\n",adbk->contacts[ind].name);
      printf("%s\n",adbk->contacts[ind].phone);
      printf("%s\n",adbk->contacts[ind].email);
    }
  }
  else
  {
    printf("Not found\n");
    return 1;
  }

}
// ................................Search by mail id
int srch_mail(AddressBook * adbk)
{
  char ch, mail_srch[30];
      int ret,found=0,ind;
    //Code for NAME VALIDATION in searching
     ret=0;
    do{
      printf("%s",ret==0 ?"Enter a Mail ID to search\n":"Re-enter a Mail ID to search\n");
      scanf(" %[^\n]",mail_srch);
      ret=mail_invalid(mail_srch);
    if(ret)
      printf("You Entered an invalid mail id\n");  
    } 
    while(ret);

  for(int i=0;i<adbk->contactCount;i++)
  {
    if(strcmp(mail_srch,adbk->contacts[i].email)==0)
    {
    found=1;
    ind=i;
    }
  }
  if(found)
  {
    printf("Mail Id found\nDo you want to dispaly those details (y/n): ");
    scanf(" %c",&ch);
    if(ch=='y'||ch=='Y')
    {
      printf("%s\n",adbk->contacts[ind].name);
      printf("%s\n",adbk->contacts[ind].phone);
      printf("%s\n",adbk->contacts[ind].email);

    }
  }
  else
  {
  printf("Not found\n");
  return 1;
  }
}
//...............................................Own Defined functions for Edit contact.............................................................//
//.................................Edit name
int edit_name(AddressBook *adbk){
  char name[40],newname[40],ch;
  int index=0,unq=0,ret=-1,count=0;
  if(adbk->contactCount>0)
  {
    printf("Enter a name to edit\n");
    scanf(" %[^\n]",name);
    for(int i=0;i<adbk->contactCount;i++)
    {
      if(strcmp(name,adbk->contacts[i].name)==0)
      {
        index=i;
        count++;
      }
    }
      if(count==0)
      {
        printf("There is no such name to edit\n");
        return 1;
      }  
      else if(count>1)
      {
        printf("There are %d %s's found so edit using either mobile/email id",count,name);
        return 0;
      }
  }
  else
  {
    printf("Atlest create one contact to edit\n");
    return 1;
  }
  do{
  printf("%s",(unq==0 && ret==-1) ? "Enter a new name\n":"Re enter valid name\n");
  scanf(" %[^\n]",newname);
  ret=name_invalid(newname);
  unq=uniq_name(newname,adbk);
  }
  while(unq==2||ret==1);
  strcpy(adbk->contacts[index].name,newname);
  printf("Do you want to see details after edit (y/n)\n");
  scanf(" %c",&ch);
  if(ch=='y'||ch=='Y')
  {
  printf("After edit details are\n");
  printf("Name     : %s\n",adbk->contacts[index].name);
  printf("Mobile   : %s\n",adbk->contacts[index].phone);
  printf("Email Id : %s\n",adbk->contacts[index].email);
  }
  else
  {
    return 1;
  }
  
}
//....................................Edit Mobile.
int edit_mob(AddressBook *adbk){
  char mob[40],newmob[40],ch;
  int index=-1,unq=0,ret=-1;
  if(adbk->contactCount>0)
  {
    printf("Enter a mobile number to edit\n");
    scanf(" %[^\n]",mob);
    for(int i=0;i<adbk->contactCount;i++)
    {
      if(strcmp(mob,adbk->contacts[i].phone)==0)
      {
        index=i;
        break;
      }
    }
      if(index==-1)
      {
        printf("There is no such mobile number to edit\n");
        return 1;
      }
  }
  else
  {
    printf("Atlest create one contact to edit\n");
    return 1;
  }
  do{
  printf("%s",(unq==0 && ret==-1)? "Enter a new number\n":"Re enter valid new number\n");
  scanf(" %[^\n]",newmob);
  ret=mob_invalid(newmob);
  unq=uniq_mob(newmob,adbk);
  }
  while(unq==2||ret==1);
  strcpy(adbk->contacts[index].phone,newmob);
  printf("Do you wnat to see details after edit (y/n)\n");
  scanf(" %c",&ch);
  if(ch=='y'||ch=='Y')
  {
  printf("After edit details are\n");
  printf("Name     : %s\n",adbk->contacts[index].name);
  printf("Mobile   : %s\n",adbk->contacts[index].phone);
  printf("Email Id : %s\n",adbk->contacts[index].email);
  }
  else
  {
    return 1;
  }

}
//....................................Edit mail.
int edit_mail(AddressBook *adbk){
  char mail[40],newmail[40],ch;
  int index=-1,unq=0,ret=-1;
  if(adbk->contactCount>0)
  {
    printf("Enter a Mail Id to edit\n");
    scanf(" %[^\n]",mail);
    for(int i=0;i<adbk->contactCount;i++)
    {
      if(strcmp(mail,adbk->contacts[i].email)==0)
      {
        index=i;
      }
    }
      if(index==-1)
      {
        printf("There is no such mail Id to edit\n");
        return 1;
      }
  }
  else
  {
    printf("Atlest create one contact to edit\n");
    return 1;
  }
  do{
  printf("%s",(unq==0 && ret==-1) ? "Enter a new mail\n":"Re-enter valid new mail\n");
  scanf(" %[^\n]",newmail);
  ret=mail_invalid(newmail);
  unq=uniq_mail(newmail,adbk);
  }
  while(unq==2||ret==1);

  strcpy(adbk->contacts[index].email,newmail);
  printf("Do you wnat to see details after edit (y/n)\n");
  scanf(" %c",&ch);
  if(ch=='y'||ch=='Y')
  {
  printf("After edit details are\n");
  printf("Name     : %s\n",adbk->contacts[index].name);
  printf("Mobile   : %s\n",adbk->contacts[index].phone);
  printf("Email Id : %s\n",adbk->contacts[index].email);
  }
  else
  {
    return 1;
  }

}
//................................................................our own Defined functions for Delete contact........................................

//...................................Delete name
int del_name(AddressBook *adbk)
{
  char name[40];
  int ret=-1,count=0,index;
  do{
  printf("%s",ret==-1 ? "Enter a name to delete\n":"Re enter valid name to delete\n");
  scanf(" %[^\n]",name);
  ret=name_invalid(name);
  }
  while(ret==1);
  for(int i=0;i<adbk->contactCount;i++)
  {
    if(strcmp(name,adbk->contacts[i].name)==0)
    {
      index=i;
      count++;
    }
  }
  if(count==0)
  {
   printf("There is no such name to Delete\n");
   return 1;
  }  
  else if(count>1)
  {
    printf("There are %d %s's found so delete using either mobile/email id\n",count,name);
    return 1;
  }
  for(int i=index;i<adbk->contactCount;i++)
  {
    strcpy(adbk->contacts[i].name,adbk->contacts[i+1].name);
    strcpy(adbk->contacts[i].phone,adbk->contacts[i+1].phone);
    strcpy(adbk->contacts[i].email,adbk->contacts[i+1].email);
  }
  adbk->contactCount--;
  printf("Contact Deleted Successfully\n");
  return 0;
}

//................................Delete Mobile
int del_mob(AddressBook *adbk)
{
  char mob[20];
  int ret=-1,count=0,index;
  do{
  printf("%s",ret==-1 ? "Enter a mobile number to delete\n":"Re enter valid mobile number to delete\n");
  scanf(" %[^\n]",mob);
  ret=mob_invalid(mob);
  }
  while(ret==1);

  for(int i=0;i<adbk->contactCount;i++)
  {
    if(strcmp(mob,adbk->contacts[i].phone)==0)
    {
      index=i;
      count++;
    }
  }
  if(count==0)
  {
   printf("There is no such mobile number to Delete\n");
   return 1;
  }  
  for(int i=index;i<adbk->contactCount;i++)
  {
    strcpy(adbk->contacts[i].name,adbk->contacts[i+1].name);
    strcpy(adbk->contacts[i].phone,adbk->contacts[i+1].phone);
    strcpy(adbk->contacts[i].email,adbk->contacts[i+1].email);
  }
  adbk->contactCount--;
  printf("Contact Deleted Successfully\n");
  return 0;
}
//.............................Delete Mail ID
int del_mail(AddressBook *adbk)
{
  char mail[20];
  int ret=-1,count=0,index;
  do{
  printf("%s",ret==-1 ? "Enter a Mail Id to delete\n":"Re enter a Valid mail Id to delete\n");
  scanf(" %[^\n]",mail);
  ret=mail_invalid(mail);
  }
  while(ret==1);

  for(int i=0;i<adbk->contactCount;i++)
  {
    if(strcmp(mail,adbk->contacts[i].email)==0)
    {
      index=i;
      count++;
    }
  }
  if(count==0)
  {
   printf("There is no such mail Id to Delete\n");
   return 1;
  }  
  for(int i=index;i<adbk->contactCount;i++)
  {
    strcpy(adbk->contacts[i].name,adbk->contacts[i+1].name);
    strcpy(adbk->contacts[i].phone,adbk->contacts[i+1].phone);
    strcpy(adbk->contacts[i].email,adbk->contacts[i+1].email);
  }
  adbk->contactCount--;
  printf("Contact Deleted Successfully\n");
  return 0;
}
//..........................................................Sorting technique
//--------------------------------Name Sort
void sort_name(AddressBook *adbk)
{
    Contact temp; 
    for(int i = 0; i < adbk->contactCount - 1; i++)
    {
      for(int j = 0; j < adbk->contactCount - 1 - i; j++)
      {
        if(strcasecmp(adbk->contacts[j].name, adbk->contacts[j+1].name) > 0)
        {
          temp = adbk->contacts[j];
          adbk->contacts[j] = adbk->contacts[j+1];
          adbk->contacts[j+1] = temp;
        }
      }
    }
}
//------------------------Phone Sort
void sort_mob(AddressBook *adbk)
{
    Contact temp; 
    for(int i = 0; i < adbk->contactCount - 1; i++)
    {
      for(int j = 0; j < adbk->contactCount - 1 - i; j++)
      {
        if(strcmp(adbk->contacts[j].phone, adbk->contacts[j+1].phone) > 0)
        {
          temp = adbk->contacts[j];
          adbk->contacts[j] = adbk->contacts[j+1];
          adbk->contacts[j+1] = temp;
        }
      }
    }
}
//------------------------------Email Sort
void sort_mail(AddressBook *adbk)
{
    Contact temp; 
    for(int i = 0; i < adbk->contactCount - 1; i++)
    {
      for(int j = 0; j < adbk->contactCount - 1 - i; j++)
      {
        if(strcmp(adbk->contacts[j].email, adbk->contacts[j+1].email) > 0)
        {
          temp = adbk->contacts[j];
          adbk->contacts[j] = adbk->contacts[j+1];
          adbk->contacts[j+1] = temp;
        }
      }
    }
}

//Own Defined functions for checking Uniqueness APPENDIX-I
int uniq_name(const char *name,AddressBook *adbk){
  int ret=0;
  if(adbk->contactCount>0)
      {
        for(int i=0;i<=adbk->contactCount;i++)
        {
          if(strcmp(adbk->contacts[i].name,name)==0)
          {
           printf("Name is already there...\nEnter Unique name...\n");
           ret=2;
          }
        }
      }
    return ret;

}
int uniq_mob(const char *mob,AddressBook *adbk)
{
  int ret=0;
  //START for uniqueness checking of mob 
      if(adbk->contactCount>0)
      {
        for(int i=0;i<=adbk->contactCount;i++)
        {
          if(strcmp(adbk->contacts[i].phone,mob)==0)
          {
           printf("Mobile number is already there...\nEnter Unique Mobile Number\n");
           ret=2;//Initializing a random number for looping
          }
        }
      }
      return ret;
    //END for uniqueness checking of mob

}
int uniq_mail(const char *mail,AddressBook *adbk){

    int ret=0;
   if(adbk->contactCount>0)
      {
        for(int i=0;i<=adbk->contactCount;i++)
        {
          if(strcmp(adbk->contacts[i].email,mail)==0)
          {
           printf("EMail is already there...\nEnter a Unique Mail ID\n");
           ret=2;//Initializing a random number for looping
          }
        }
      }
      return ret;
}
//____________________APPENDIX -II to print the list
void print_list(AddressBook *adbk)
{
  if(adbk->contactCount==0)
    printf("There is no contact Details to Display\n");
  for(int i=0;i<adbk->contactCount;i++)
  {
  printf("--------------------------------------------------------\n");
  printf("S. No %d\n",i+1);
  printf("--------------------------------------------------------\n");
  printf("Name         : %s\n",adbk->contacts[i].name);
  printf("Phone Number :%s\n",adbk->contacts[i].phone);
  printf("Email id     : %s\n",adbk->contacts[i].email);
  }

}