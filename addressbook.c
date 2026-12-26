#include"addressbook.h"
int s_no,search_flag=0;
void pull_file_data(struct AddressBook *addressBook,char *file){
	FILE *fp = fopen(file,"r");
	if(fp==NULL){
		printf("File not found\n");
		return;
	}
	while(fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email)==3){

		addressBook->contactCount++;
	}
	fclose(fp);
	}


void add_contact(struct AddressBook *addressBook){
		char temp_name[50];
		char mobile[20];
		char Gmail[50];
		label3:	printf("Enter the name: ");
		scanf(" %[^\n]",temp_name);
		if(name_verify(temp_name)==0){
			printf("Name should contain atleast 4 characters.\n");
			goto label3;
		}
		if(name_verify(temp_name)==-1){
			printf("Name should contain alphabets.\n");
			goto label3;
		}
		
	
		label1: printf("Enter the Mobile.no: ");
		scanf(" %s",mobile);
		int ret = mobile_verify(addressBook,mobile);
		if(ret==0){
	         	goto label1;
		}
		
		label2:printf("Enter the Gmail: ");
		scanf("%s",Gmail);
		//gmail_verify(addressBook,Gmail);
		if(gmail_verify(addressBook,Gmail)==0){
				goto label2;
		}
		if(name_verify(temp_name) && mobile_verify(addressBook,mobile) && gmail_verify(addressBook,Gmail)){
			strcpy(addressBook->contacts[addressBook->contactCount].name,temp_name);
			strcpy(addressBook->contacts[addressBook->contactCount].phone,mobile);
			strcpy(addressBook->contacts[addressBook->contactCount].email,Gmail);
			addressBook->contactCount++;
		}
		
	
}

int name_verify(char name[]){
	
	if(strlen(name)<4)
		return 0;

	for(int i=0;name[i]!='\0';i++){
		if((name[i]<'A' || name[i]>'Z') && (name[i]<'a' || name[i]>'z')){
			return -1;
		}
	}

	return 1;

}


int mobile_verify(struct AddressBook *ptr,char mobile[]){
	int i;
	for (i=0;mobile[i]!='\0';i++){
		if(mobile[i]<'0' || mobile[i]>'9'){
			printf("Onlt digits are allowed.\n");
			return 0;
		}
	}
	if(i!=10){
		printf("Mobile number should contain exactly 10 digits.\n");
		return 0;
	}
	if(mobile[0]<'6' || mobile[0]>'9'){
		printf("The first digit should be between 6 and 9.\n");
		return 0;
	}
	for(int j=0;j<ptr->contactCount;j++){
		if(strcmp(ptr->contacts[j].phone,mobile)==0){
			printf("Mobile already Exist.\n");
			return 0;
		}
	}

	return 1;
}

int gmail_verify(struct AddressBook *ptr,char gmail[]){
	int count=0,at_pos = -1,dot_pos=-1;
	int l = strlen(gmail);
	if(gmail[0]=='@'){
		printf("Invalid gmail.\n");
		return 0;
	}
	for(int i=0;i<(ptr->contactCount);i++){
		if(strcmp(gmail,ptr->contacts[i].email)==0){
			printf("Gmail already exixts.\n");
			return 0;
		}
	}
	if(strcmp(gmail+l-4,".com")!=0){
		printf("Invalid Gmail: Extra Characters after domain name.\n");
		return 0;
	}
	for(int i=0;i<l;i++){
		if (gmail[i]=='@'){
			count++;
			at_pos=i;
		}
	}
	if(count==0){
		printf("Invalid Gmail: '@' is missing.\n");
		return 0;
	}
	if(count>1){
		printf("Invalid Gmail: Multiple '@' are not allowed.\n");
		return 0;
	}
	for(int j=at_pos+1;j<l;j++){
		if(gmail[j]=='.'){
			dot_pos=j;
			break;
		}
	}
	if(dot_pos==-1){
		printf("Invalid gmail:Domain is Missing.\n");
		return 0;
	}
	if(dot_pos == at_pos+1){
		printf("Invalid Gmail: at least one chracter is required btw '@' and '.'.\n");
		return 0;
	}
	for(int i = 0; i < at_pos; i++)
	{
  	  if(gmail[i] == '.')
    	{
       		 printf("Invalid Gmail: '.' is not allowed before '@'.\n");
       		 return 0;
  	 }
	}
	for(int i=0;i<at_pos;i++){
		if(!((gmail[i]>='a' && gmail[i]<='z') || (gmail[i]>='A' && gmail[i]<='Z') || (gmail[i]>'0' && gmail[i]<'9') || gmail[i]=='.')){
		printf("Invalid Gmail: Invalid symbol before @.\n");
		return 0;
		}
	}
	if(gmail[at_pos+1]=='.'){
		printf("Invalid Gmail: domain is missing brfoe '.' .\n");
		return 0;
	}
	for(int i=dot_pos+1;i<l;i++){
		if(!((gmail[i]>='a' && gmail[i]<='z') || (gmail[i]>='A' && gmail[i]<='Z') || (gmail[i]>='0' && gmail[i]<='9'))){
		printf("Invalid Gmail: Invalid symbol after '.'.\n");
		return 0;
		}
	}

	

	



		
	return 1;
}


void list_contacts(struct AddressBook *addressBook){
	if(addressBook->contactCount==0){
		printf("No data Found!\nPlease Enter Data first.\n");
	}
	else{
		for(int i=0;i<(addressBook->contactCount);i++){
		printf("%s, ",addressBook->contacts[i].name);
		printf("%s, ",addressBook->contacts[i].phone);
		printf("%s\n",addressBook->contacts[i].email);
	}
	}
}

void search_contact(struct AddressBook *addressBook){
	if(addressBook->contactCount==0){
		printf("No data Found!\nPlease Enter Data first.\n");
	}
	else{ 
		int choice;

	printf("Search By below Options:\n");
	printf("1.Search by Name\n");
	printf("2.Search by Mobile\n");
	printf("3.Search by E-mail\n");
	printf("4.Exit.\n");
	printf("Choose the option:");
	scanf("%d",&choice);
	switch(choice){
		case 1:
			char Name[50];
			printf("Enter the name to search: ");
			scanf(" %[^\n]",Name);
			search_by_name(addressBook,Name);
			break;

		case 2:
			char Mobile[20];
			printf("Enter the Mobile.no to search:");
			scanf("%s",Mobile);
			search_by_phone(addressBook,Mobile);
			break;
			
		case 3:
			char Gmail[50];
			printf("Enter the Gmail to search:");
			scanf("%s",Gmail);
			search_by_gmail(addressBook,Gmail);
			break;

		case 4: printf("Exiting...\n");
			break;

		default:
			printf("Invalid Option\n");
	}
	
	}

}

void search_by_name(struct AddressBook *addressBook,char Name[]){
		 s_no = 1;
	for(int i=0;i<(addressBook->contactCount);i++){
		if(strcmp(addressBook->contacts[i].name,Name)==0){
			printf("%d.",s_no);
			printf("%s, ",addressBook->contacts[i].name);
			printf("%s, ",addressBook->contacts[i].phone);
			printf("%s\n",addressBook->contacts[i].email);
			s_no++;
			addressBook->index_record[i]=1;
		}
	}
	if(s_no==1){
		printf("Contact Not Found\n");
	}
	if(search_flag==0){
		for(int i=0;i<100;i++){
			addressBook->index_record[i] = 0;
		}
	}
}

void search_by_phone(struct AddressBook *addressBook,char Mobile[]){
		 s_no = 1;
	for(int i=0;i<(addressBook->contactCount);i++){
		if(strcmp(addressBook->contacts[i].phone,Mobile)==0){
			printf("%d.",s_no);
			printf("%s, ",addressBook->contacts[i].name);
			printf("%s, ",addressBook->contacts[i].phone);
			printf("%s\n",addressBook->contacts[i].email);
			s_no++;
			addressBook->index_record[i]=1;
		}
	}
	if(s_no==1){
		printf("Contact Not Found\n");
	}
	if(search_flag==0){
		for(int i=0;i<100;i++){
			addressBook->index_record[i] = 0;
		}
	}
}


void search_by_gmail(struct AddressBook *addressBook,char Gmail[]){
		 s_no = 1;
	for(int i=0;i<(addressBook->contactCount);i++){
		if(strcmp(addressBook->contacts[i].email,Gmail)==0){
			printf("%d.",s_no);
			printf("%s, ",addressBook->contacts[i].name);
			printf("%s, ",addressBook->contacts[i].phone);
			printf("%s\n",addressBook->contacts[i].email);
			s_no++;
			addressBook->index_record[i]=1;
		}
	}
	if(s_no==1){
		printf("Contact Not Found\n");
	}
	if(search_flag==0){
		for(int i=0;i<100;i++){
			addressBook->index_record[i] = 0;
		}
	}
}

void delete_contact(struct AddressBook *addressBook){
	if(addressBook->contactCount==0){
		printf("No data Found!\nPlease Enter Data first.\n");
		return;
	}

	int option;
	printf("Delete contact by:\n");
	printf("1. Name\n");
	printf("2. Phone number\n");
	printf("3. Email ID\n");
	printf("4. Exit\n");
	printf("Choose the option: ");
	scanf("%d",&option);

	search_flag = 1;
	switch(option){
		case 1: {
			char name[50];
			printf("Enter the name to delete: ");
			scanf(" %[^\n]",name);
			search_by_name(addressBook,name);
			break;
		}
		case 2: {
			char phone[20];
			printf("Enter the phone number to delete: ");
			scanf(" %s",phone);
			search_by_phone(addressBook,phone);

			break;
		}
		case 3: {
			char email[50];
			printf("Enter the email ID to delete: ");
			scanf(" %s",email);
			search_by_gmail(addressBook,email);
			break;
		}
		case 4:
			search_flag = 0;
			return;
		default:
			printf("Invalid option!\n");
			search_flag = 0;
			return;
	}

	if(s_no == 1){
		search_flag = 0;
		for(int i=0;i<100;i++){
			addressBook->index_record[i] = 0;
		}
		return;
	}

	int choice;
	printf("Enter the S.no of contact to delete: ");
	scanf("%d",&choice);
	if(choice < 1 || choice >= s_no){
		printf("Invalid option!\n");
		search_flag = 0;
		for(int i=0;i<100;i++){
			addressBook->index_record[i] = 0;
		}
		return;
	}

	int count = 0;
	int delete_index = -1;
	for(int i=0;i<addressBook->contactCount;i++){
		if(addressBook->index_record[i]==1 && ++count==choice){
			delete_index = i;
			break;
		}
	}

	char opt;
	printf("Are you sure you want to delete this contact? (y/n): ");
	scanf(" %c",&opt);
	if((opt=='y' || opt=='Y') && delete_index != -1){
		for(int i=delete_index;i<addressBook->contactCount-1;i++){
			addressBook->contacts[i]=addressBook->contacts[i+1];
		}
		addressBook->contactCount--;
		printf("Contact deleted successfully.\n");
	}

	search_flag=0;
	for(int i=0;i<100;i++){
		addressBook->index_record[i] = 0;
	}
}

void edit_contact(struct AddressBook *addressBook){

	if(addressBook->contactCount==0){
		printf("No data found\nPlease enter data first.\n");
	}
	search_flag = 1;
	int option;
	char name[50],temp_name[50];
	char mobile[11],temp_mobile[11];
	char email[50],temp_email[50];
		printf("Editing Options:\n");
		printf("1.Edit the name\n");
		printf("2.Edit the Mobile\n");
		printf("3.Edit the Gmail\n");
		printf("4.Exit\n");
		printf("Enter the option: ");
		scanf(" %d",&option);
		int choice;
	switch(option){
		case 1: {
			char name[50];
			printf("Enter the name to edit: ");
			scanf(" %[^\n]",name);
			search_by_name(addressBook,name);
			printf("Enter the S.no of contact to delete: ");
			scanf("%d",&choice);
			if(choice < 1 || choice >= s_no){
				printf("Invalid option!\n");
				search_flag = 0;
				for(int i=0;i<100;i++){
					addressBook->index_record[i] = 0;
				}
				return;
				}

			int count = 0;
				int edit_index = -1;
				for(int i=0;i<addressBook->contactCount;i++){
					if(addressBook->index_record[i]==1 && ++count==choice){
						edit_index = i;
						break;
							}
	}
			printf("Enter the name to edit: ");
			scanf(" %[^\n]",temp_name);
			for(int i=0;i<addressBook->contactCount;i++){
				strcpy(addressBook->contacts[edit_index].name,temp_name);
				}

			break;
		}
		case 2: {
			char phone[20];
			printf("Enter the phone number to edit: ");
			scanf(" %s",phone);
			search_by_phone(addressBook,phone);
			printf("Enter the S.no of contact to delete: ");
			scanf("%d",&choice);
			if(choice < 1 || choice >= s_no){
				printf("Invalid option!\n");
				search_flag = 0;
				for(int i=0;i<100;i++){
					addressBook->index_record[i] = 0;
				}
				return;
				}

			int count = 0;
				int edit_index = -1;
				for(int i=0;i<addressBook->contactCount;i++){
					if(addressBook->index_record[i]==1 && ++count==choice){
						edit_index = i;
						break;
							}
	}
			printf("Enter the mobile no to edit: ");
			scanf(" %s",temp_mobile);
			for(int i=0;i<addressBook->contactCount;i++){
				strcpy(addressBook->contacts[edit_index].name,temp_mobile);
				}


			break;
		}
		case 3: {
			char email[50];
			printf("Enter the email ID to edit: ");
			scanf(" %s",email);
			search_by_gmail(addressBook,email);

			printf("Enter the S.no of contact to delete: ");
			scanf("%d",&choice);
			if(choice < 1 || choice >= s_no){
				printf("Invalid option!\n");
				search_flag = 0;
				for(int i=0;i<100;i++){
					addressBook->index_record[i] = 0;
				}
				return;
				}

			int count = 0;
				int edit_index = -1;
				for(int i=0;i<addressBook->contactCount;i++){
					if(addressBook->index_record[i]==1 && ++count==choice){
						edit_index = i;
						break;
							}
	}
			printf("Enter the email to edit: ");
			scanf(" %s",temp_email);
			for(int i=0;i<addressBook->contactCount;i++){
				strcpy(addressBook->contacts[edit_index].name,temp_email);
				}

			break;
		}
		case 4:
			search_flag = 0;
			return;

		default:
			printf("Invalid option!\n");
			search_flag = 0;
			return;
			
	}

	if(s_no==1){
		search_flag=0;
		for(int i=0;i<100;i++){
			addressBook->index_record[i]=0;
		}
		return;
	}
	
	search_flag=0;
	for(int i=0;i<100;i++){
		addressBook->index_record[i]=0;
	}

}

void push_data_to_file(struct AddressBook *addressBook,char *f){
	FILE *fp  = fopen(f,"w");
	for(int i=0;i<addressBook->contactCount;i++){
		fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
	}
	fclose(fp);
}
