#include "addressbook.h"

int main() 
{
    int choice;

    struct AddressBook addressBook;
    addressBook.contactCount = 0;
    addressBook.ir_size = 0;
	load_contacts_from_file(&addressBook);

    do 
    {
	printf("\nAddress Book Menu:\n");
	printf("1. Add/Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Exit\n");
	printf("Enter your choice: ");

	scanf("%d", &choice);

	switch (choice) 
	{
	    case 1:
		add_contact(&addressBook);
		break;
	    case 2:
		search_contact(&addressBook);
		break;
	    case 3:
		edit_contact(&addressBook);
		break;
	    case 4:
		delete_contact(&addressBook);
		break;
	    case 5:
		list_contacts(&addressBook);
		break;
	    case 6:
		printf("Saving and Exiting...\n");
		save_contacts_to_file(&addressBook);
		break;
	    default:
		printf("Invalid choice. Please try again.\n");
	}
    } while (choice != 6);
  return 0;
}
//function to save contacts to file.
void save_contacts_to_file(struct AddressBook *addressBook) {
    FILE *ptr = fopen("database.csv", "w");
    if (ptr == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(ptr, "%s,%s,%s\n", 
                addressBook->contacts[i].name, 
                addressBook->contacts[i].phone, 
                addressBook->contacts[i].email);
    }
    fclose(ptr);
    printf("Contacts saved to database.csv successfully!\n");
}

//function to load contacts from file.
void load_contacts_from_file(struct AddressBook *addressBook) {
    FILE *ptr = fopen("database.csv", "r");
    if (ptr == NULL) {
        return;
    }

    while (fscanf(ptr, "%[^,],%[^,],%[^\n]\n", 
                  addressBook->contacts[addressBook->contactCount].name, 
                  addressBook->contacts[addressBook->contactCount].phone, 
                  addressBook->contacts[addressBook->contactCount].email) == 3) {
        addressBook->contactCount++;
    }
    fclose(ptr);
}