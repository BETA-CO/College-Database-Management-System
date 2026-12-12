// Built in Libraries
#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>
// Userdefined Libraries
#include "main/mainmanagement.c"
#include "main/employee.c"
#include "main/course.c"
#include "main/student.c"

int main()
{
    int choice;
    char message[150];

    if (logincheck() == 0)
    {
        do
        {
            printf("1. Employee services\n2. Course services\n3. Student services\n0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            clearInput();

            system("cls");

            switch (choice)
            {
            case 1:
                employeeMenu();
                break;
            case 2:
                courseMenu();
                break;
            case 3:
                studentMenu();
                break;
            case 0:
                mysql_close(conn);
                printf("Exiting the Panel\n");
                sprintf(message, "User '%s' logged out!", currentUser);
                writeLog(message);
                break;
            default:
                printf("Invalid choice\n");
            }
        } while (choice != 0);
    }
    return 0;
}