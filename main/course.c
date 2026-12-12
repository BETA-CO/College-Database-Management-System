#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

extern MYSQL *conn;
char message[150];
extern void clearInput();
extern void readLine(char str[], int size);
extern void writeLog(char message[]);

struct Course
{
    int course_id;
    char course_name[101];
    char course_code[21];
    char department[101];
    char duration[31];
    char course_type[51];
    double course_fees;
    char description[256];
};

void addCourse()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[7];

    struct Course course;

    printf("\n========== ADD NEW COURSE ==========\n");

    printf("Course Name: ");
    readLine(course.course_name, sizeof(course.course_name));

    printf("Course Code: ");
    readLine(course.course_code, sizeof(course.course_code));

    printf("Department: ");
    readLine(course.department, sizeof(course.department));

    printf("Duration: ");
    readLine(course.duration, sizeof(course.duration));

    printf("Course Type: ");
    readLine(course.course_type, sizeof(course.course_type));

    printf("Course Fees: ");
    if (scanf("%lf", &course.course_fees) != 1)
    {
        printf("Invalid Course Fees!\n");
        clearInput();
        return;
    }
    clearInput();

    printf("Description: ");
    readLine(course.description, sizeof(course.description));

    if (strlen(course.course_name) == 0 || strlen(course.course_name) > 100 ||
        strlen(course.course_code) == 0 || strlen(course.course_code) > 20 ||
        strlen(course.department) > 100 ||
        strlen(course.duration) > 30 ||
        strlen(course.course_type) > 50 ||
        course.course_fees < 0 ||
        strlen(course.description) > 255)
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
        "(course_name, course_code, department, duration, course_type, course_fees, description) "
        "VALUES (?, ?, ?, ?, ?, ?, ?)";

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
    param[1].buffer = course.course_code;
    param[1].buffer_length = strlen(course.course_code);

    param[2].buffer_type = MYSQL_TYPE_STRING;
    param[2].buffer = course.department;
    param[2].buffer_length = strlen(course.department);

    param[3].buffer_type = MYSQL_TYPE_STRING;
    param[3].buffer = course.duration;
    param[3].buffer_length = strlen(course.duration);

    param[4].buffer_type = MYSQL_TYPE_STRING;
    param[4].buffer = course.course_type;
    param[4].buffer_length = strlen(course.course_type);

    param[5].buffer_type = MYSQL_TYPE_DOUBLE;
    param[5].buffer = &course.course_fees;

    param[6].buffer_type = MYSQL_TYPE_STRING;
    param[6].buffer = course.description;
    param[6].buffer_length = strlen(course.description);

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
        sprintf(message, "New Course Added Successfully By User %s", currentUser);
        writeLog(message);
    }

    mysql_stmt_close(stmt);
}

void displayCourse(MYSQL_ROW row)
{
    printf("\n========== COURSE DETAILS ==========\n");

    printf("Course ID: %s\n", row[0] ? row[0] : "NULL");
    printf("Course Name: %s\n", row[1] ? row[1] : "NULL");
    printf("Course Code: %s\n", row[2] ? row[2] : "NULL");
    printf("Department: %s\n", row[3] ? row[3] : "NULL");
    printf("Duration: %s\n", row[4] ? row[4] : "NULL");
    printf("Course Type: %s\n", row[5] ? row[5] : "NULL");
    printf("Course Fees: %s\n", row[6] ? row[6] : "NULL");
    printf("Description: %s\n", row[7] ? row[7] : "NULL");

    printf("====================================\n");
}

void viewAllCourses()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\n========== ALL COURSES ==========\n");

    if (mysql_query(conn,
                    "SELECT course_id, course_name, course_code, department, "
                    "duration, course_type, course_fees, description FROM Course"))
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
    double doubleValue;
    char stringValue[256];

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
        printf("2. Course Code\n");
        printf("3. Department\n");
        printf("4. Duration\n");
        printf("5. Course Type\n");
        printf("6. Course Fees\n");
        printf("7. Description\n");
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

            if (strlen(stringValue) == 0 || strlen(stringValue) > 100)
            {
                printf("Invalid Course Name!\n");
                continue;
            }

            query = "UPDATE Course SET course_name = ? WHERE course_id = ?";
            break;

        case 2:
            printf("Enter New Course Code: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) == 0 || strlen(stringValue) > 20)
            {
                printf("Invalid Course Code!\n");
                continue;
            }

            query = "UPDATE Course SET course_code = ? WHERE course_id = ?";
            break;

        case 3:
            printf("Enter New Department: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 100)
            {
                printf("Department Name Too Long!\n");
                continue;
            }

            query = "UPDATE Course SET department = ? WHERE course_id = ?";
            break;

        case 4:
            printf("Enter New Duration: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 30)
            {
                printf("Duration Too Long!\n");
                continue;
            }

            query = "UPDATE Course SET duration = ? WHERE course_id = ?";
            break;

        case 5:
            printf("Enter New Course Type: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 50)
            {
                printf("Course Type Too Long!\n");
                continue;
            }

            query = "UPDATE Course SET course_type = ? WHERE course_id = ?";
            break;

        case 6:
            printf("Enter New Course Fees: ");

            if (scanf("%lf", &doubleValue) != 1 || doubleValue < 0)
            {
                printf("Invalid Course Fees!\n");
                clearInput();
                continue;
            }
            clearInput();

            query = "UPDATE Course SET course_fees = ? WHERE course_id = ?";
            break;

        case 7:
            printf("Enter New Description: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 255)
            {
                printf("Description Too Long!\n");
                continue;
            }

            query = "UPDATE Course SET description = ? WHERE course_id = ?";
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
            param[0].buffer_type = MYSQL_TYPE_DOUBLE;
            param[0].buffer = &doubleValue;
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
            sprintf(message, "Course Details Update Successfully By User %s", currentUser);
            writeLog(message);
        }
        else
        {
            printf("\nNo Course Found or No Changes Made!\n");
        }

        mysql_stmt_close(stmt);

    } while (choice != 0);
}

static int executeCourseIdStmt(const char *query, int id, unsigned int *errCode,
                               unsigned long long *affectedRows, int suppressFkMsg)
{
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    MYSQL_BIND param[1];

    if (stmt == NULL)
    {
        printf("Statement Initialization Failed!\n");
        return 0;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)))
    {
        printf("Query Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    memset(param, 0, sizeof(param));
    param[0].buffer_type = MYSQL_TYPE_LONG;
    param[0].buffer = &id;

    if (mysql_stmt_bind_param(stmt, param) || mysql_stmt_execute(stmt))
    {
        unsigned int err = mysql_stmt_errno(stmt);
        if (errCode)
            *errCode = err;

        if (!suppressFkMsg || (err != 1451 && err != 1217))
            printf("Database Error: %s\n", mysql_stmt_error(stmt));

        mysql_stmt_close(stmt);
        return 0;
    }

    if (affectedRows)
        *affectedRows = (unsigned long long)mysql_stmt_affected_rows(stmt);

    mysql_stmt_close(stmt);
    return 1;
}

void deleteCourseByID()
{
    int id;
    unsigned int errCode = 0;
    unsigned long long affectedRows = 0;

    printf("\n========== DELETE COURSE ==========\n");

    printf("Enter Course ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Course ID!\n");
        clearInput();
        return;
    }
    clearInput();

    const char *deleteQuery = "DELETE FROM Course WHERE course_id = ?";

    if (!executeCourseIdStmt(deleteQuery, id, &errCode, &affectedRows, 1))
    {
        if (errCode != 1451 && errCode != 1217)
            return;

        int confirm = 0;
        printf("\nCannot delete course: one or more students are enrolled in this course.\n");
        printf("Unassign those students (set course_id = NULL) and delete anyway? (1 = Yes, 0 = Cancel): ");

        if (scanf("%d", &confirm) != 1)
        {
            clearInput();
            printf("\nCourse deletion cancelled.\n");
            return;
        }
        clearInput();

        if (confirm != 1)
        {
            printf("\nCourse deletion cancelled.\n");
            return;
        }

        if (!executeCourseIdStmt("UPDATE Student SET course_id = NULL WHERE course_id = ?",
                                 id, NULL, NULL, 0))
            return;

        if (!executeCourseIdStmt(deleteQuery, id, NULL, &affectedRows, 0))
            return;
    }

    if (affectedRows > 0)
    {
        printf("\nCourse Deleted Successfully!\n");
        sprintf(message, "Course Deleted Successfully By User %s", currentUser);
        writeLog(message);
    }
    else
    {
        printf("\nCourse Not Found!\n");
    }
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

        case 0:
            printf("\nReturning to Main Menu...\n");
            break;

        default:
            printf("\nInvalid Choice!\n");
            break;
        }

    } while (choice != 0);
}