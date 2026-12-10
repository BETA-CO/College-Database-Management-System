#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <mysql.h>

// Existing database connection from main.c
extern MYSQL *conn;

// Existing utility functions from main.c
extern void clearInput();
extern void readLine(char str[], int size);
extern void writeLog(char message[]);

// Student structure
struct Student
{
    int student_id;
    char name[51];
    char gender[11];
    char address[101];
    char phonenumber[16];
    char email[257];
    int course_id;
};


// ==========================================
// ADD STUDENT
// ==========================================

void addStudent()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[6];

    struct Student stud;

    printf("\n========== ADD STUDENT ==========\n");

    printf("Name: ");
    readLine(stud.name, sizeof(stud.name));

    printf("Gender: ");
    readLine(stud.gender, sizeof(stud.gender));

    printf("Address: ");
    readLine(stud.address, sizeof(stud.address));

    printf("Phone Number: ");
    readLine(stud.phonenumber, sizeof(stud.phonenumber));

    printf("Email: ");
    readLine(stud.email, sizeof(stud.email));

    printf("Course ID: ");

    if (scanf("%d", &stud.course_id) != 1 || stud.course_id <= 0)
    {
        printf("Invalid Course ID!\n");
        clearInput();
        return;
    }

    clearInput();

    if (strlen(stud.name) == 0 ||
        strlen(stud.name) > 50 ||
        strlen(stud.gender) > 10 ||
        strlen(stud.address) > 100 ||
        strlen(stud.phonenumber) > 15 ||
        strlen(stud.email) > 256)
    {
        printf("\nInvalid Student Details!\n");
        return;
    }

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        printf("Statement Initialization Failed!\n");
        return;
    }

    const char *query =
        "INSERT INTO Student "
        "(name, gender, address, phonenumber, email, course_id) "
        "VALUES (?, ?, ?, ?, ?, ?)";

    if (mysql_stmt_prepare(stmt, query, strlen(query)))
    {
        printf("Query Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(param, 0, sizeof(param));

    // Name
    param[0].buffer_type = MYSQL_TYPE_STRING;
    param[0].buffer = stud.name;
    param[0].buffer_length = strlen(stud.name);

    // Gender
    param[1].buffer_type = MYSQL_TYPE_STRING;
    param[1].buffer = stud.gender;
    param[1].buffer_length = strlen(stud.gender);

    // Address
    param[2].buffer_type = MYSQL_TYPE_STRING;
    param[2].buffer = stud.address;
    param[2].buffer_length = strlen(stud.address);

    // Phone Number
    param[3].buffer_type = MYSQL_TYPE_STRING;
    param[3].buffer = stud.phonenumber;
    param[3].buffer_length = strlen(stud.phonenumber);

    // Email
    param[4].buffer_type = MYSQL_TYPE_STRING;
    param[4].buffer = stud.email;
    param[4].buffer_length = strlen(stud.email);

    // Course ID
    param[5].buffer_type = MYSQL_TYPE_LONG;
    param[5].buffer = &stud.course_id;

    if (mysql_stmt_bind_param(stmt, param))
    {
        printf("Binding Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt))
    {
        printf("Student Insertion Failed: %s\n",
               mysql_stmt_error(stmt));
    }
    else
    {
        printf("\nStudent Added Successfully!\n");

        printf("Generated Student ID: %lu\n",
               (unsigned long)mysql_stmt_insert_id(stmt));

        writeLog("New Student Added Successfully!");
    }

    mysql_stmt_close(stmt);
}


// ==========================================
// DISPLAY SINGLE STUDENT
// ==========================================

void displayStudent(MYSQL_ROW row)
{
    printf("\n========== STUDENT DETAILS ==========\n");

    printf("Student ID: %s\n", row[0] ? row[0] : "NULL");
    printf("Name: %s\n", row[1] ? row[1] : "NULL");
    printf("Gender: %s\n", row[2] ? row[2] : "NULL");
    printf("Address: %s\n", row[3] ? row[3] : "NULL");
    printf("Phone Number: %s\n", row[4] ? row[4] : "NULL");
    printf("Email: %s\n", row[5] ? row[5] : "NULL");
    printf("Course ID: %s\n", row[6] ? row[6] : "NULL");

    printf("======================================\n");
}


// ==========================================
// DISPLAY ALL STUDENTS
// ==========================================

void displayAllStudents()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\n========== ALL STUDENTS ==========\n");

    if (mysql_query(conn,
        "SELECT student_id, name, gender, address, "
        "phonenumber, email, course_id FROM Student"))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve student records!\n");
        return;
    }

    if (mysql_num_rows(result) == 0)
    {
        printf("No Students Found!\n");
        mysql_free_result(result);
        return;
    }

    while ((row = mysql_fetch_row(result)))
    {
        displayStudent(row);
    }

    mysql_free_result(result);
}


// ==========================================
// SEARCH STUDENT BY ID
// ==========================================

void searchStudentByID()
{
    int id;
    char query[200];

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\n========== SEARCH STUDENT ==========\n");

    printf("Enter Student ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Student ID!\n");
        clearInput();
        return;
    }

    clearInput();

    snprintf(query, sizeof(query),
        "SELECT student_id, name, gender, address, "
        "phonenumber, email, course_id "
        "FROM Student WHERE student_id = %d", id);

    if (mysql_query(conn, query))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve student details!\n");
        return;
    }

    row = mysql_fetch_row(result);

    if (row != NULL)
    {
        displayStudent(row);
    }
    else
    {
        printf("\nStudent Not Found!\n");
    }

    mysql_free_result(result);
}


// ==========================================
// DELETE STUDENT BY ID
// ==========================================

void deleteStudentByID()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[1];

    int id;

    printf("\n========== DELETE STUDENT ==========\n");

    printf("Enter Student ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Student ID!\n");
        clearInput();
        return;
    }

    clearInput();

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        printf("Statement Initialization Failed!\n");
        return;
    }

    const char *query =
        "DELETE FROM Student WHERE student_id = ?";

    if (mysql_stmt_prepare(stmt, query, strlen(query)))
    {
        printf("Query Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(param, 0, sizeof(param));

    param[0].buffer_type = MYSQL_TYPE_LONG;
    param[0].buffer = &id;

    if (mysql_stmt_bind_param(stmt, param) ||
        mysql_stmt_execute(stmt))
    {
        printf("Deletion Error: %s\n", mysql_stmt_error(stmt));
    }
    else if (mysql_stmt_affected_rows(stmt) > 0)
    {
        printf("\nStudent Deleted Successfully!\n");
        writeLog("Student Deleted Successfully!");
    }
    else
    {
        printf("\nStudent Not Found!\n");
    }

    mysql_stmt_close(stmt);
}


// ==========================================
// UPDATE STUDENT BY ID
// ==========================================

void updateStudentByID()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[2];

    int id, choice;
    int intValue;

    char stringValue[257];

    printf("\n========== UPDATE STUDENT ==========\n");

    printf("Enter Student ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Student ID!\n");
        clearInput();
        return;
    }

    clearInput();

    do
    {
        printf("\n========== UPDATE OPTIONS ==========\n");

        printf("1. Name\n");
        printf("2. Gender\n");
        printf("3. Address\n");
        printf("4. Phone Number\n");
        printf("5. Email\n");
        printf("6. Course ID\n");
        printf("0. Exit Update\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid Choice!\n");
            clearInput();
            continue;
        }

        clearInput();

        if (choice == 0)
        {
            printf("\nReturning to Student Menu...\n");
            break;
        }

        system("cls");

        const char *query = NULL;

        switch (choice)
        {
            case 1:
                printf("Enter New Name: ");
                readLine(stringValue, sizeof(stringValue));

                if (strlen(stringValue) == 0 ||
                    strlen(stringValue) > 50)
                {
                    printf("Invalid Name!\n");
                    continue;
                }

                query = "UPDATE Student SET name = ? WHERE student_id = ?";
                break;

            case 2:
                printf("Enter New Gender: ");
                readLine(stringValue, sizeof(stringValue));

                if (strlen(stringValue) > 10)
                {
                    printf("Invalid Gender!\n");
                    continue;
                }

                query = "UPDATE Student SET gender = ? WHERE student_id = ?";
                break;

            case 3:
                printf("Enter New Address: ");
                readLine(stringValue, sizeof(stringValue));

                if (strlen(stringValue) > 100)
                {
                    printf("Address Too Long!\n");
                    continue;
                }

                query = "UPDATE Student SET address = ? WHERE student_id = ?";
                break;

            case 4:
                printf("Enter New Phone Number: ");
                readLine(stringValue, sizeof(stringValue));

                if (strlen(stringValue) > 15)
                {
                    printf("Phone Number Too Long!\n");
                    continue;
                }

                query = "UPDATE Student SET phonenumber = ? WHERE student_id = ?";
                break;

            case 5:
                printf("Enter New Email: ");
                readLine(stringValue, sizeof(stringValue));

                if (strlen(stringValue) > 256)
                {
                    printf("Email Too Long!\n");
                    continue;
                }

                query = "UPDATE Student SET email = ? WHERE student_id = ?";
                break;

            case 6:
                printf("Enter New Course ID: ");

                if (scanf("%d", &intValue) != 1 ||
                    intValue <= 0)
                {
                    printf("Invalid Course ID!\n");
                    clearInput();
                    continue;
                }

                clearInput();

                query = "UPDATE Student SET course_id = ? WHERE student_id = ?";
                break;

            default:
                printf("Invalid Choice!\n");
                continue;
        }

        stmt = mysql_stmt_init(conn);

        if (stmt == NULL)
        {
            printf("Statement Initialization Failed!\n");
            continue;
        }

        if (mysql_stmt_prepare(stmt, query, strlen(query)))
        {
            printf("Query Error: %s\n", mysql_stmt_error(stmt));
            mysql_stmt_close(stmt);
            continue;
        }

        memset(param, 0, sizeof(param));

        if (choice == 6)
        {
            param[0].buffer_type = MYSQL_TYPE_LONG;
            param[0].buffer = &intValue;
        }
        else
        {
            param[0].buffer_type = MYSQL_TYPE_STRING;
            param[0].buffer = stringValue;
            param[0].buffer_length = strlen(stringValue);
        }

        param[1].buffer_type = MYSQL_TYPE_LONG;
        param[1].buffer = &id;

        if (mysql_stmt_bind_param(stmt, param) ||
            mysql_stmt_execute(stmt))
        {
            printf("Update Error: %s\n", mysql_stmt_error(stmt));
        }
        else if (mysql_stmt_affected_rows(stmt) > 0)
        {
            printf("\nStudent Updated Successfully!\n");
            writeLog("Student Details Updated Successfully!");
        }
        else
        {
            printf("\nNo Student Found or No Changes Made!\n");
        }

        mysql_stmt_close(stmt);

    } while (choice != 0);
}


// ==========================================
// STUDENT MENU
// ==========================================

void studentMenu()
{
    int choice;

    if (conn == NULL)
    {
        printf("Database is not connected!\n");
        return;
    }

    do
    {
        printf("\n================================\n");
        printf("        STUDENT MANAGEMENT      \n");
        printf("================================\n");

        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student By ID\n");
        printf("4. Delete Student By ID\n");
        printf("5. Update Student By ID\n");
        printf("0. Back to Main Menu\n");

        printf("================================\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid Input!\n");
            clearInput();
            continue;
        }

        clearInput();
        system("cls");

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayAllStudents();
                break;

            case 3:
                searchStudentByID();
                break;

            case 4:
                deleteStudentByID();
                break;

            case 5:
                updateStudentByID();
                break;

            case 0:
                printf("\nReturning to Main Management System...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
                break;
        }

    } while (choice != 0);
}