#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <mysql.h>

extern MYSQL *conn;

extern void clearInput();
extern void readLine(char str[], int size);
extern void writeLog(char message[]);

struct Course
{
    int course_id;
    char course_name[100];
    char department[100];
    int dept_id;
    int credits;
    char course_type[50];
};


void addCourse()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[5];

    struct Course course;

    printf("\n========== ADD NEW COURSE ==========\n");

    printf("Course Name: ");
    readLine(course.course_name, sizeof(course.course_name));

    printf("Department: ");
    readLine(course.department, sizeof(course.department));

    printf("Department ID: ");
    if (scanf("%d", &course.dept_id) != 1)
    {
        printf("Invalid Department ID!\n");
        clearInput();
        return;
    }
    clearInput();

    printf("Credits: ");
    if (scanf("%d", &course.credits) != 1)
    {
        printf("Invalid Credits!\n");
        clearInput();
        return;
    }
    clearInput();

    printf("Course Type: ");
    readLine(course.course_type, sizeof(course.course_type));

    if (strlen(course.course_name) == 0 || strlen(course.course_name) > 99 ||
        strlen(course.department) > 99 ||
        strlen(course.course_type) > 49 ||
        course.dept_id <= 0 || course.credits <= 0)
    {
        printf("\nInvalid Course Details!\n");
        return;
    }

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        printf("Statement Initialization Failed!\n");
        return;
    }

    const char *query =
        "INSERT INTO Course "
        "(course_name, department, dept_id, credits, course_type) "
        "VALUES (?, ?, ?, ?, ?)";

    if (mysql_stmt_prepare(stmt, query, strlen(query)))
    {
        printf("Query Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(param, 0, sizeof(param));

    param[0].buffer_type = MYSQL_TYPE_STRING;
    param[0].buffer = course.course_name;
    param[0].buffer_length = strlen(course.course_name);

    param[1].buffer_type = MYSQL_TYPE_STRING;
    param[1].buffer = course.department;
    param[1].buffer_length = strlen(course.department);

    param[2].buffer_type = MYSQL_TYPE_LONG;
    param[2].buffer = &course.dept_id;

    param[3].buffer_type = MYSQL_TYPE_LONG;
    param[3].buffer = &course.credits;

    param[4].buffer_type = MYSQL_TYPE_STRING;
    param[4].buffer = course.course_type;
    param[4].buffer_length = strlen(course.course_type);

    if (mysql_stmt_bind_param(stmt, param))
    {
        printf("Binding Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt))
    {
        printf("Course Insertion Failed: %s\n",
               mysql_stmt_error(stmt));
    }
    else
    {
        printf("\nCourse Added Successfully!\n");
        printf("Generated Course ID: %lu\n",
               (unsigned long)mysql_stmt_insert_id(stmt));

        writeLog("New Course Added Successfully!");
    }

    mysql_stmt_close(stmt);
}


void displayCourse(MYSQL_ROW row)
{
    printf("\n========== COURSE DETAILS ==========\n");

    printf("Course ID: %s\n", row[0] ? row[0] : "NULL");
    printf("Course Name: %s\n", row[1] ? row[1] : "NULL");
    printf("Department: %s\n", row[2] ? row[2] : "NULL");
    printf("Department ID: %s\n", row[3] ? row[3] : "NULL");
    printf("Credits: %s\n", row[4] ? row[4] : "NULL");
    printf("Course Type: %s\n", row[5] ? row[5] : "NULL");

    printf("====================================\n");
}


void viewAllCourses()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\n========== ALL COURSES ==========\n");

    if (mysql_query(conn,
                    "SELECT course_id, course_name, department, dept_id, "
                    "credits, course_type FROM Course"))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve course records!\n");
        return;
    }

    if (mysql_num_rows(result) == 0)
    {
        printf("No Courses Found!\n");
        mysql_free_result(result);
        return;
    }

    while ((row = mysql_fetch_row(result)))
    {
        displayCourse(row);
    }

    mysql_free_result(result);
}


void updateCourseByID()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[2];

    int id, choice;
    int intValue;
    char stringValue[128];

    printf("\n========== UPDATE COURSE ==========\n");

    printf("Enter Course ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Course ID!\n");
        clearInput();
        return;
    }
    clearInput();

    do
    {
        printf("\n========== UPDATE OPTIONS ==========\n");

        printf("1. Course Name\n");
        printf("2. Department\n");
        printf("3. Department ID\n");
        printf("4. Credits\n");
        printf("5. Course Type\n");
        printf("0. Back to Course Menu\n");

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
            printf("\nReturning to Course Menu...\n");
            break;
        }

        system("cls");

        const char *query = NULL;

        switch (choice)
        {
        case 1:
            printf("Enter New Course Name: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) == 0 || strlen(stringValue) > 99)
            {
                printf("Invalid Course Name!\n");
                continue;
            }

            query = "UPDATE Course SET course_name = ? WHERE course_id = ?";
            break;

        case 2:
            printf("Enter New Department: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 99)
            {
                printf("Department Name Too Long!\n");
                continue;
            }

            query = "UPDATE Course SET department = ? WHERE course_id = ?";
            break;

        case 3:
            printf("Enter New Department ID: ");

            if (scanf("%d", &intValue) != 1 || intValue <= 0)
            {
                printf("Invalid Department ID!\n");
                clearInput();
                continue;
            }
            clearInput();

            query = "UPDATE Course SET dept_id = ? WHERE course_id = ?";
            break;

        case 4:
            printf("Enter New Credits: ");

            if (scanf("%d", &intValue) != 1 || intValue <= 0)
            {
                printf("Invalid Credits!\n");
                clearInput();
                continue;
            }
            clearInput();

            query = "UPDATE Course SET credits = ? WHERE course_id = ?";
            break;

        case 5:
            printf("Enter New Course Type: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 49)
            {
                printf("Course Type Too Long!\n");
                continue;
            }

            query = "UPDATE Course SET course_type = ? WHERE course_id = ?";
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

        if (choice == 3 || choice == 4)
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
            printf("\nCourse Updated Successfully!\n");
            writeLog("Course Details Updated Successfully!");
        }
        else
        {
            printf("\nNo Course Found or No Changes Made!\n");
        }

        mysql_stmt_close(stmt);

    } while (choice != 0);
}


void deleteCourseByID()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[1];

    int id;

    printf("\n========== DELETE COURSE ==========\n");

    printf("Enter Course ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Course ID!\n");
        clearInput();
        return;
    }
    clearInput();

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
        return;

    const char *query =
        "DELETE FROM Course WHERE course_id = ?";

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
        printf("\nCourse Deleted Successfully!\n");
        writeLog("Course Deleted Successfully!");
    }
    else
    {
        printf("\nCourse Not Found!\n");
    }

    mysql_stmt_close(stmt);
}


void courseMenu()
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
        printf("        COURSE MANAGEMENT       \n");
        printf("================================\n");

        printf("1. Add New Course\n");
        printf("2. View All Courses\n");
        printf("3. Update Course by ID\n");
        printf("4. Delete Course by ID\n");
        printf("5. Back to Main Menu\n");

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
            addCourse();
            break;

        case 2:
            viewAllCourses();
            break;

        case 3:
            updateCourseByID();
            break;

        case 4:
            deleteCourseByID();
            break;

        case 5:
            printf("\nReturning to Main Menu...\n");
            break;

        default:
            printf("\nInvalid Choice!\n");
            break;
        }

    } while (choice != 5);
}