#include "addressbook.h"

int phone_validations(char phone_no[],struct AddressBook *addressbook){
    //checking whether the phone number length is of 10 or not.
    if(strlen(phone_no)!=10){
        printf("Phone number should be of length 10\n");
        return 0;
    }
    //checking whether the phone number consists of digits onlt or not.
    for(int i=0;i<10;i++){
        if(!isdigit(phone_no[i])){
            printf("Phone number should consists of digits only\n");
            return 0;
        }
    }
    //checking whether the starting digit is between 6 and 9.
    if(phone_no[0]<'6' || phone_no[0]>'9'){
        printf("Invalid phone number\n");
        return 0;     
    }
    //checking whether the phone number already exists or not.
    for(int i=0;i<addressbook->contactCount;i++){
        if(strcmp(addressbook->contacts[i].phone,phone_no)==0){
            printf("Duplicate phone number exusts.Enter unique number\n");
            return 0;
        }
    }
    return 1;
}
int email_validations(char email_id[],struct AddressBook *addressbook){
    //checking for the @ character is present or not.
    int attherate=0;
    for(int i=1;i<strlen(email_id);i++){
        if(email_id[i]=='@'){
            attherate++;
        }
    }
    //if @ is not present throw an error.
    if(attherate!=1){
        printf("Invalid email id.Enter mail id:\n");
        return 0;
    }
    //converting the email to lowercase.
    for(int i=0;email_id[i]!='\0';i++){
        email_id[i]=tolower(email_id[i]);
    }
    //checking whether the mail id already exists or not.
    for(int i=0;i<addressbook->contactCount;i++){
        if(strcmp(addressbook->contacts[i].email,email_id)==0){
            printf("Duplicate email id.Enter a unique mail id:\n");
            return 0;
        }
    }
    //checking whether .com is present or not in mail id.
    int len=(strlen(email_id));
    if(len<4 || strcmp(&email_id[len-4],".com")!=0){
        printf("Invalid email address.enter a new email id:");
        return 0;
    }
    return 1;
}
void add_contact(struct AddressBook *addressBook)
{   
    //input the name from the user.
    char name[50];
    printf("Enter name: ");
    scanf(" %[^\n]s", name);   
    
    //input the mobile number from the user.
    char phone[15];
    while(1) {
        printf("Enter phone number: ");
        scanf("%s", phone);
        if (phone_validations(phone, addressBook)) {
            break;
        }
        printf("Invalid phone number. Please try again.\n");
    }

    //input the mail id from the user.
    char email[50];
    while(1) {
        printf("Enter email address: ");
        scanf("%s", email);
        if (email_validations(email, addressBook)) {
            break; 
        }
        printf("Invalid email address. Please try again.\n");
    } 

    //storing the 3 details in addressbook.
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone); 
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    
    //increment the count on successful storing.
    addressBook->contactCount++;
    printf("Contact added successfully!\n");
}
void search_contact(struct AddressBook *addressBook)
{
    /* if( addressBook->ir_size == 0 )
	printf("Contact not found\n");
    else
    {
	// Print the searched contacts
    } */
    //checking whether any contact exists in addressbook or not.
    if (addressBook->contactCount==0){
        printf("\nNo contacts available to search.\n");
        return;
    }
    if (addressBook->contactCount==0) {
        printf("\nNo contacts available to search.\n");
        addressBook->ir_size=0;
        return;
    }

    //displaying a menu
    int choice;
    printf("\nDisplaying a menu:\n");
    printf("1. Search by name:\n");
    printf("2. Search by phone:\n");
    printf("3. Search by email id:\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    char s_name[50];
    char s_email[50];
    char s_phone[15];

    // Reset index record size before searching
    addressBook->ir_size = 0;

    switch (choice) {
        //searching through name.
        case 1: {
            printf("\nYou opted to search by name, please enter the name: ");
            scanf(" %[^\n]s", s_name);

            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].name, s_name) == 0) {
                    addressBook->index_record[addressBook->ir_size++] = i;
                }
            }
            break;
        }

        //searching through phone.
        case 2: {
            printf("\nYou opted to search by phone, please enter the phone: ");
            scanf("%s", s_phone);

            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, s_phone) == 0) {
                    addressBook->index_record[addressBook->ir_size++] = i;
                }
            }
            break;
        }

        //searching through email id.
        case 3: {
            printf("\nYou opted to search by email, please enter the email: ");
            scanf("%s", s_email);

            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, s_email) == 0) {
                    addressBook->index_record[addressBook->ir_size++] = i;
                }
            }
            break;
        }

        //default case for switch case.
        default:
            printf("Invalid Choice\n");
            return;
    }

    // Display formatted results from index_record
    if (addressBook->ir_size == 0) {
        printf("\nNot Found\n");
    } else {
        printf("\n%-6s %-20s %-15s %-30s\n", "S.No", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------\n");
        for (int i = 0; i < addressBook->ir_size; i++) {
            int idx = addressBook->index_record[i];
            printf("%-6d %-20s %-15s %-30s\n", 
                   i + 1, 
                   addressBook->contacts[idx].name, 
                   addressBook->contacts[idx].phone, 
                   addressBook->contacts[idx].email);
        }
        printf("--------------------------------------------------------------------------\n");
    }
}
void edit_contact(struct AddressBook *addressBook)
{
     if (addressBook->contactCount == 0) {
        printf("No contacts available to edit.\n");
        return;
    }
    //called the search contact function to edit details.
    search_contact(addressBook);

    int selected_sno;
    printf("\nPlease select Contact to edit (S.No) -> ");
    scanf("%d", &selected_sno);

    int index = selected_sno - 1;

    if (index < 0 || index >= addressBook->contactCount) {
        printf("Invalid selection!\n");
        return;
    }

    //displaying the selected contact details.
    printf("\nSelected Contact Details:\n");
    printf("Name : %s\n", addressBook->contacts[index].name);
    printf("Phone: %s\n", addressBook->contacts[index].phone);
    printf("Email: %s\n", addressBook->contacts[index].email);
    
    //asking for what modifications that user wants to do.
    int edit_option;
    printf("Select option to edit\n");
    printf("1.Name\n");
    printf("2.Phone\n");
    printf("3.Email\n");
    printf("4.Exit\n");
    scanf("%d", &edit_option);

    //bases on choice performing the operation.
    switch (edit_option) {
        case 1: {
            //searching through name.
            char new_name[50];
            printf("Enter new name: ");
            scanf(" %[^\n]s", new_name);
            strcpy(addressBook->contacts[index].name, new_name); 
            printf("Name updated successfully!\n");
            break;
        }
        case 2: {
            //searching through phone.
            char new_phone[15];
            while (1) {
                printf("Enter new phone number: ");
                scanf("%s", new_phone);
                if (phone_validations(new_phone, addressBook)) {
                    strcpy(addressBook->contacts[index].phone, new_phone); 
                    printf("Phone number updated successfully!\n");
                    break;
                }
                printf("Invalid! Please enter a valid number.\n"); 
            }
            break;
        }
        case 3: {
            //searching through email id.
            char new_email[50];
            while (1) {
                printf("Enter new email address: ");
                scanf("%s", new_email);
                if (email_validations(new_email, addressBook)) {
                    strcpy(addressBook->contacts[index].email, new_email); 
                    printf("Email address updated successfully!\n");
                    break;
                }
                printf("Invalid! Please enter a valid email id.\n"); 
            }
            break;
        }
        case 4:
            printf("Exiting edit menu.\n");
            break;

        default:
            printf("Invalid choice!\n");
            break;
    }
}
void delete_contact(struct AddressBook *addressBook)
{
    if (addressBook->contactCount == 0) {
        printf("No contacts available to delete.\n");
        return;
    }

    // Step 1: Call search_contact function
    search_contact(addressBook);

    if (addressBook->ir_size == 0) {
        return;
    }

    // Step 2: Select contact by S.No
    int select;
    printf("\nSelect one Contact to delete (S.No) -> ");
    scanf("%d", &select);

    if (select < 1 || select > addressBook->ir_size) {
        printf("Invalid selection.\n");
        return;
    }

    // Map S.No to actual array index via index_record
    int target_index = addressBook->index_record[select - 1];

    printf("\nSelected Contact Details:\n");
    printf("Name : %s\n", addressBook->contacts[target_index].name);
    printf("Phone: %s\n", addressBook->contacts[target_index].phone);
    printf("Email: %s\n", addressBook->contacts[target_index].email);

    char ch;
    printf("\nDo you want to delete (y/n)? ");
    scanf(" %c", &ch);

    //conformation.
    if (ch == 'y' || ch == 'Y') {
        for (int i = target_index; i < addressBook->contactCount - 1; i++) {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--;
        printf("Contact deleted successfully!\n");
    } else if (ch == 'n' || ch == 'N') {
        printf("Deletion cancelled.\n");
    } else {
        printf("Invalid character entered.\n");
    }
}
void list_contacts(struct AddressBook *addressBook)
{
    //Displaying the list of candidates.
    printf("---------------------------------------------------------------------------------------------------------------------\n");
    printf("%-10s %-20s %-20s %-20s\n","s_no","Name","Phone_no","email_id");
    printf("---------------------------------------------------------------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++){
        printf("%-10d %-20s %-20s %-20s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("---------------------------------------------------------------------------------------------------------------------\n");
}

