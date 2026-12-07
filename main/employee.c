
#include <stdio.h>
#include <stdlib.h>


struct Employee {
    int emp_id;
    char name[50];
    int dept_id;
    char address[100];
    int age;
    int phonenumber;
    char email[256];

};

void clearinput() {
    int c= getchar();
    while(c != '\n' && c != '\0') 
        c = getchar();
     }

  void readline(char str[], int size){
        fgets(str, size, stdin);
        int i = 0;
        while(str[i] != '\0' && str[i] != '\n')
i++;
if(str[i] == '\n')
str[i] = '\0';
else
clearinput();
}

void addemployee(struct Employee *e) {
     printf("EMP ID: ");
    scanf("%d", &e->emp_id);
    clearinput();

    printf("Name: ");
    readline(e->name, sizeof(e->name));

    printf("Department ID: ");
    scanf("%d", &e->dept_id);
    clearinput();


    printf("Address: ");
    readline(e->address, sizeof(e->address));
 
    printf("Age: ");
    scanf("%d", &e->age);
    clearinput();

    printf("Phone Number: ");
    scanf("%d", &e->phonenumber);
    clearinput();

    printf("Email: ");
    readline(e->email, sizeof(e->email));   
    
}
void displayemployee(struct Employee *e) {
    printf("EMP ID: %d\n", e->emp_id);
    printf("Name: %s\n", e->name);
    printf("Department ID: %d\n", e->dept_id);
    printf("Address: %s\n", e->address);
    printf("Age: %d\n", e->age);
    printf("Phone Number: %d\n", e->phonenumber);
    printf("Email: %s\n", e->email);
}
void displayall(struct Employee *e, int count) {
    if(count == 0) {
        printf("No employees to display.\n");
        return;
    }
    for(int i = 0; i < count; i++) {
        printf("EMP_ID: %d | Name: %s | Dept: %d | Address: %s | Age: %d | Phone: %d | Email: %s|\n", e[i].emp_id, e[i].name, e[i].dept_id, e[i].address, e[i].age, e[i].phonenumber, e[i].email);
    }
}
int searchbyid(struct Employee *e, int count, int id) {
    for(int i = 0; i < count; i++) {
        if(e[i].emp_id == id) {
            return i;
        }
    }
    return -1;
}
void deleteEmployee(struct Employee emp[], int *count, int id) {
    int pos = searchbyid(emp, *count, id);
    if (pos == -1) {
        printf("Employee with ID %d not found\n", id);
        return;
    }

    for (int i = pos; i < *count - 1; i++) {
        emp[i] = emp[i + 1];
    }
    (*count)--;
    printf("Employee deleted successfully\n");
}

int main() {
    struct Employee employees[100];
    int count = 0, choice, id, pos;

    do{
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. delete Employee by ID\n");
        printf("5. update Employee by ID\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearinput();

        switch(choice) {
            case 1:
                if(count < 100) {
                    addemployee(&employees[count]);
                    count++;
                } else {
                    printf("Employee limit reached.\n");
                }
                break;
            case 2:
                displayall(employees, count);
                break;
            case 3:
                printf("Enter Employee ID to search: ");
                scanf("%d", &id);
                clearinput();
                pos = searchbyid(employees, count, id);
                if(pos != -1) {
                    displayemployee(&employees[pos]);
                } else {
                    printf("Employee not found.\n");
                }
                break;
            case 4:
                printf("Enter Employee ID to delete: ");
                scanf("%d", &id);
                clearinput();
                deleteEmployee(employees, &count, id);
                break;
            case 5:
                printf("Enter Employee ID to update: ");
                scanf("%d", &id);
                clearinput();
                pos = searchbyid(employees, count, id);
                if(pos == -1) {
                    printf("Employee not found.\n");
                } else {
                   printf("\nPlease enter what you want to update: \n");
                   printf("1. Name\n"); 
                     printf("2. Department ID\n");
                        printf("3. Address\n");
                        printf("4. Age\n");
                        printf("5. Phone Number\n");
                        printf("6. Email\n");
                        int updateChoice;
                        scanf("%d", &updateChoice);
                        clearinput();
                        switch(updateChoice) {
                            case 1:
                                printf("Enter new name: ");
                                readline(employees[pos].name, sizeof(employees[pos].name));
                                break;
                            case 2:
                                printf("Enter new department ID: ");
                                scanf("%d", &employees[pos].dept_id);
                                clearinput();
                                break;
                            case 3:
                                printf("Enter new address: ");
                                readline(employees[pos].address, sizeof(employees[pos].address));
                                printf("Employee updated successfully.\n");
                                break;
                            case 4:
                                printf("Enter new age: ");
                                scanf("%d", &employees[pos].age);
                                clearinput();
                                break;
                            case 5:
                                printf("Enter new phone number: ");
                                scanf("%d", &employees[pos].phonenumber);
                                clearinput();
                                break;
                            case 6:
                                printf("Enter new email: ");
                                readline(employees[pos].email, sizeof(employees[pos].email));
                                printf("Employee updated successfully.\n");
                                break;
                            default:
                printf("Invalid choice.\n");
                break;
                        }
                    }
                    break;
                    case 6:
                    printf("...Exiting program...\n");
                    break;

                    default:
                    printf("Invalid choice.\n");
                    break;

    }
    } while(choice != 6);
            return 0;
}
