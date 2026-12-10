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

// Employee structure
struct Employee
{
    int emp_id;
    char name[50];
    int dept_id;
    char address[100];
    int age;
    char phonenumber[16];
    char email[256];
};

// ==========================================
// SELECT DEPARTMENT ID FROM MENU
// ==========================================

int selectDepartmentID()
{
    MYSQL_RES *result;
    MYSQL_ROW row;
    int deptID;
    int found;

    if (mysql_query(conn,
                    "SELECT dept_id, dept_name FROM Department ORDER BY dept_id"))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        return -1;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve departments!\n");
        return -1;
    }

    if (mysql_num_rows(result) == 0)
    {
        printf("No Departments Available!\n");
        mysql_free_result(result);
        return -1;
    }

    printf("\n========== AVAILABLE DEPARTMENTS ==========\n");

    while ((row = mysql_fetch_row(result)))
    {
        printf("%s. %s\n",
               row[0] ? row[0] : "?",
               row[1] ? row[1] : "Unknown");
    }

    printf("===========================================\n");

    while (1)
    {
        printf("Enter Department ID (0 to Cancel): ");

        if (scanf("%d", &deptID) != 1)
        {
            printf("Invalid Input!\n");
            clearInput();
            continue;
        }

        clearInput();

        if (deptID == 0)
        {
            mysql_free_result(result);
            return 0;
        }

        mysql_data_seek(result, 0);
        found = 0;

        while ((row = mysql_fetch_row(result)))
        {
            if (row[0] != NULL && atoi(row[0]) == deptID)
            {
                found = 1;
                break;
            }
        }

        if (found)
        {
            mysql_free_result(result);
            return deptID;
        }

        printf("Invalid Department ID! Please choose from the list above.\n");
    }
}

// ==========================================
// ADD EMPLOYEE
// ==========================================

void addEmployee()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[6];

    struct Employee emp;

    printf("\n========== ADD EMPLOYEE ==========\n");

    printf("Name: ");
    readLine(emp.name, sizeof(emp.name));

    printf("Department ID: ");
    if (scanf("%d", &emp.dept_id) != 1)
    {
        printf("Invalid Department ID!\n");
        clearInput();
        return;
    }
    clearInput();

    printf("Address: ");
    readLine(emp.address, sizeof(emp.address));

    printf("Age: ");
    if (scanf("%d", &emp.age) != 1)
    {
        printf("Invalid Age!\n");
        clearInput();
        return;
    }
    clearInput();

    printf("Phone Number: ");
    readLine(emp.phonenumber, sizeof(emp.phonenumber));

    printf("Email: ");
    readLine(emp.email, sizeof(emp.email));

    if (strlen(emp.name) == 0 || strlen(emp.name) > 50 ||
        strlen(emp.address) > 100 ||
        strlen(emp.phonenumber) > 15 ||
        strlen(emp.email) > 256 ||
        emp.age <= 0)
    {
        printf("\nInvalid Employee Details!\n");
        return;
    }

    emp.dept_id = selectDepartmentID();

    if (emp.dept_id == 0)
    {
        printf("Employee Addition Cancelled.\n");
        return;
    }
    else if (emp.dept_id < 0)
    {
        return;
    }

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        printf("Statement Initialization Failed!\n");
        return;
    }

    const char *query =
        "INSERT INTO Employee "
        "(name, dept_id, address, age, phonenumber, email) "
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
    param[0].buffer = emp.name;
    param[0].buffer_length = strlen(emp.name);

    // Department ID
    param[1].buffer_type = MYSQL_TYPE_LONG;
    param[1].buffer = &emp.dept_id;

    // Address
    param[2].buffer_type = MYSQL_TYPE_STRING;
    param[2].buffer = emp.address;
    param[2].buffer_length = strlen(emp.address);

    // Age
    param[3].buffer_type = MYSQL_TYPE_LONG;
    param[3].buffer = &emp.age;

    // Phone Number
    param[4].buffer_type = MYSQL_TYPE_STRING;
    param[4].buffer = emp.phonenumber;
    param[4].buffer_length = strlen(emp.phonenumber);

    // Email
    param[5].buffer_type = MYSQL_TYPE_STRING;
    param[5].buffer = emp.email;
    param[5].buffer_length = strlen(emp.email);

    if (mysql_stmt_bind_param(stmt, param))
    {
        printf("Binding Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt))
    {
        printf("Employee Insertion Failed: %s\n",
               mysql_stmt_error(stmt));
    }
    else
    {
        printf("\nEmployee Added Successfully!\n");
        printf("Generated Employee ID: %lu\n",
               (unsigned long)mysql_stmt_insert_id(stmt));

        writeLog("New Employee Added Successfully!");
    }

    mysql_stmt_close(stmt);
}

// ==========================================
// DISPLAY SINGLE EMPLOYEE
// ==========================================

void displayEmployee(MYSQL_ROW row)
{
    printf("\n========== EMPLOYEE DETAILS ==========\n");

    printf("Employee ID: %s\n", row[0] ? row[0] : "NULL");
    printf("Name: %s\n", row[1] ? row[1] : "NULL");
    printf("Department Name: %s\n", row[2] ? row[2] : "NULL");
    printf("Department ID: %s\n", row[2] ? row[2] : "NULL");
    printf("Address: %s\n", row[3] ? row[3] : "NULL");
    printf("Age: %s\n", row[4] ? row[4] : "NULL");
    printf("Phone Number: %s\n", row[5] ? row[5] : "NULL");
    printf("Email: %s\n", row[6] ? row[6] : "NULL");

    printf("=======================================\n");
}

// ==========================================
// DISPLAY ALL EMPLOYEES
// ==========================================

void displayAllEmployees()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\n========== ALL EMPLOYEES ==========\n");

    if (mysql_query(conn,
                    "SELECT e.emp_id, e.name, d.dept_name, e.address, e.age, "
                    "e.phonenumber, e.email "
                    "FROM Employee e "
                    "LEFT JOIN Department d ON e.dept_id = d.dept_id"))
                    "SELECT emp_id, name, dept_id, address, age, "
                    "phonenumber, email FROM Employee"))

                    {
                        printf("Database Error: %s\n", mysql_error(conn));
                        return;
                    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve employee records!\n");
        return;
    }

    if (mysql_num_rows(result) == 0)
    {
        printf("No Employees Found!\n");
        mysql_free_result(result);
        return;
    }

    while ((row = mysql_fetch_row(result)))
    {
        displayEmployee(row);
    }

    mysql_free_result(result);
}

// ==========================================
// SEARCH EMPLOYEE BY ID
// ==========================================

void searchEmployeeByID()
{
    MYSQL_STMT *stmt;
    MYSQL_RES *result;
    MYSQL_ROW row;
    MYSQL_BIND param[1];

    int id;

    printf("\n========== SEARCH EMPLOYEE ==========\n");

    printf("Enter Employee ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Employee ID!\n");
        clearInput();
        return;
    }
    clearInput();

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
        return;

    const char *query =
        "SELECT emp_id, name, dept_id, address, age, "
        "phonenumber, email FROM Employee WHERE emp_id = ?";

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
        printf("Execution Error: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    result = mysql_stmt_result_metadata(stmt);

    if (result == NULL)
    {
        printf("Unable to retrieve employee details!\n");
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_store_result(stmt))
    {
        printf("Result Error: %s\n", mysql_stmt_error(stmt));
        mysql_free_result(result);
        mysql_stmt_close(stmt);
        return;
    }

    // Fetch the employee using the statement result
    if (mysql_stmt_fetch(stmt) == 0)
    {
        // Read the same record through a regular SELECT result
        mysql_free_result(result);
        mysql_stmt_close(stmt);

        char queryString[256];

        snprintf(queryString, sizeof(queryString),
                 "SELECT e.emp_id, e.name, d.dept_name, e.address, e.age, "
                 "e.phonenumber, e.email "
                 "FROM Employee e "
                 "LEFT JOIN Department d ON e.dept_id = d.dept_id "
                 "WHERE e.emp_id = %d",
        char queryString[150];

        snprintf(queryString, sizeof(queryString),
                 "SELECT emp_id, name, dept_id, address, age, "
                 "phonenumber, email FROM Employee WHERE emp_id = %d",
                 id);

        if (mysql_query(conn, queryString))
        {
            printf("Database Error: %s\n", mysql_error(conn));
            return;
        }

        MYSQL_RES *searchResult = mysql_store_result(conn);

        if (searchResult != NULL)
        {
            row = mysql_fetch_row(searchResult);

            if (row != NULL)
                displayEmployee(row);

            mysql_free_result(searchResult);
        }
    }
    else
    {
        printf("\nEmployee Not Found!\n");
        mysql_free_result(result);
        mysql_stmt_close(stmt);
    }
}

// ==========================================
// DELETE EMPLOYEE BY ID
// ==========================================

void deleteEmployeeByID()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[1];

    int id;

    printf("\n========== DELETE EMPLOYEE ==========\n");

    printf("Enter Employee ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Employee ID!\n");
        clearInput();
        return;
    }
    clearInput();

    stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
        return;

    const char *query =
        "DELETE FROM Employee WHERE emp_id = ?";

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
        printf("\nEmployee Deleted Successfully!\n");
        writeLog("Employee Deleted Successfully!");
    }
    else
    {
        printf("\nEmployee Not Found!\n");
    }

    mysql_stmt_close(stmt);
}

// ==========================================
// UPDATE EMPLOYEE BY ID
// ==========================================

void updateEmployeeByID()
{
    MYSQL_STMT *stmt;
    MYSQL_BIND param[2];

    int id, choice;
    int intValue;

    char stringValue[256];

    printf("\n========== UPDATE EMPLOYEE ==========\n");

    printf("Enter Employee ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid Employee ID!\n");
        clearInput();
        return;
    }
    clearInput();

    do
    {
        printf("\n========== UPDATE OPTIONS ==========\n");

        printf("1. Name\n");
        printf("2. Department ID\n");
        printf("3. Address\n");
        printf("4. Age\n");
        printf("5. Phone Number\n");
        printf("6. Email\n");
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
            printf("\nReturning to Employee Menu...\n");
            break;
        }

        system("cls");

        const char *query = NULL;

        switch (choice)
        {
        case 1:
            printf("Enter New Name: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) == 0 || strlen(stringValue) > 49)
            {
                printf("Invalid Name!\n");
                continue;
            }

            query = "UPDATE Employee SET name = ? WHERE emp_id = ?";
            break;

        case 2:
            intValue = selectDepartmentID();

            if (intValue <= 0)
            {
                continue;
            }
            printf("Enter New Department ID: ");

            if (scanf("%d", &intValue) != 1 || intValue <= 0)
            {
                printf("Invalid Department ID!\n");
                clearInput();
                continue;
            }
            clearInput();

            query = "UPDATE Employee SET dept_id = ? WHERE emp_id = ?";
            break;

        case 3:
            printf("Enter New Address: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 99)
            {
                printf("Address Too Long!\n");
                continue;
            }

            query = "UPDATE Employee SET address = ? WHERE emp_id = ?";
            break;

        case 4:
            printf("Enter New Age: ");

            if (scanf("%d", &intValue) != 1 || intValue <= 0)
            {
                printf("Invalid Age!\n");
                clearInput();
                continue;
            }
            clearInput();

            query = "UPDATE Employee SET age = ? WHERE emp_id = ?";
            break;

        case 5:
            printf("Enter New Phone Number: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 15)
            {
                printf("Phone Number Too Long!\n");
                continue;
            }

            query = "UPDATE Employee SET phonenumber = ? WHERE emp_id = ?";
            break;

        case 6:
            printf("Enter New Email: ");
            readLine(stringValue, sizeof(stringValue));

            if (strlen(stringValue) > 255)
            {
                printf("Email Too Long!\n");
                continue;
            }

            query = "UPDATE Employee SET email = ? WHERE emp_id = ?";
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

        if (choice == 2 || choice == 4)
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
            printf("\nEmployee Updated Successfully!\n");
            writeLog("Employee Details Updated Successfully!");
        }
        else
        {
            printf("\nNo Employee Found or No Changes Made!\n");
        }

        mysql_stmt_close(stmt);

    } while (choice != 0);
}

// ==========================================
// EMPLOYEE MENU
// ==========================================

void employeeMenu()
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
        printf("       EMPLOYEE MANAGEMENT      \n");
        printf("================================\n");

        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee By ID\n");
        printf("4. Delete Employee By ID\n");
        printf("5. Update Employee By ID\n");
        printf("0. Exit\n");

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
            addEmployee();
            break;

        case 2:
            displayAllEmployees();
            break;

        case 3:
            searchEmployeeByID();
            break;

        case 4:
            deleteEmployeeByID();
            break;

        case 5:
            updateEmployeeByID();
            break;

        case 0:
            printf("\nExiting Employee Management...\n");
            break;

        default:
            printf("\nInvalid Choice!\n");
            break;
        }

    } while (choice != 0);
}
