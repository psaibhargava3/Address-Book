#include"addressbook.h"
int main()
{
	int option;
	struct AddressBook addressBook;
	for(int i=0;i<100;i++){
		addressBook.index_record[i]=0;	
	}
	addressBook.contactCount=0;
	pull_file_data(&addressBook,"Database.csv");//To Transfer the all avaliable data from the File("DataBase.csv") to Array of Structures.
	do{
		printf("\n");
		printf("Address Book:\n");
		printf("1.Add/Create contact\n");
		printf("2.Search contact\n");
		printf("3.Edit contact\n");
		printf("4.Delete contact\n");
		printf("5.List all contacts\n");
		printf("6.Exit\n");

		printf("Select the option: ");
		scanf("%d",&option);
		switch(option){
			
			case 1 :
				add_contact(&addressBook);//To add a new contact details of the user into the Array of Structures..
				break;

			case 2:
				search_contact(&addressBook);//To search the contact in the Array of Structures.
				break;

			case 3:
				edit_contact(&addressBook);//To edit the selected contact in the Array of Structures.
				break;

			case 4:
				delete_contact(&addressBook);//To delete a contact from the Array of Structures.
				break;

			case 5:
				list_contacts(&addressBook);//To print all the avaliable contacts in the Array of Structures on the screen.
				break;

			case 6:
				push_data_to_file(&addressBook,"Database.csv");//To transfer the all avaliable data in the Array of Structures into the File("DataBase.csv").
				break;

			default:
				printf("INvalid Option\n");
		}
	
	}while(option!=6);
	return 0;
}
