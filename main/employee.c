#include <stdio.h>
#include <stdlib.h>
#include <string.h>
<<<<<<< HEAD
#include <mysql.h>
=======
>>>>>>> 4ca925396e71162ca5df19ab07e15ec06d428f8d

// Existing database connection from main.c
extern MYSQL *conn;

<<<<<<< HEAD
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
=======
// Function declarations
void clearinput();
void readline(char str[], int size);
void addemployee();
void displayall();
void searchbyid();
void deleteEmployee();
void updateEmployee();
void employeeMenu();

// Clear input buffer
void clearinput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Read string input
void readline(char str[], int size) {
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }

    size_t len = strlen(str);

    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    } else {
        clearinput();
    }
}

// 1. ADD EMPLOYEE
void addemployee() {
    int dept_id, age;
    char name[51], address[101];
    char phonenumber[16], email[257];

    printf("\nEnter Employee Name: ");
    readline(name, sizeof(name));

    printf("Enter Department ID: ");
    if (scanf("%d", &dept_id) != 1) {
        clearinput();
        printf("Invalid Department ID.\n");
        return;
    }
    clearinput();

    printf("Enter Address: ");
    readline(address, sizeof(address));

    printf("Enter Age: ");
    if (scanf("%d", &age) != 1) {
        clearinput();
        printf("Invalid age.\n");
        return;
    }
    clearinput();

    printf("Enter Phone Number: ");
    readline(phonenumber, sizeof(phonenumber));

    printf("Enter Email: ");
    readline(email, sizeof(email));

    if (strlen(name) == 0 || strlen(name) > 50 ||
        strlen(address) > 100 ||
        strlen(phonenumber) > 15 ||
        strlen(email) > 256) {
        printf("Invalid input length. Please check the field limits.\n");
        return;
    }

    const char *sql =
        "INSERT INTO Employee "
        "(name, dept_id, address, age, phonenumber, email) "
        "VALUES (?, ?, ?, ?, ?, ?)";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);

    if (stmt == NULL) {
        printf("Statement initialization failed: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        printf("Prepare failed: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND bind[6] = {0};

    unsigned long name_len = strlen(name);
    unsigned long address_len = strlen(address);
    unsigned long phone_len = strlen(phonenumber);
    unsigned long email_len = strlen(email);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = name;
    bind[0].buffer_length = sizeof(name);
    bind[0].length = &name_len;

    bind[1].buffer_type = MYSQL_TYPE_LONG;
    bind[1].buffer = &dept_id;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = address;
    bind[2].buffer_length = sizeof(address);
    bind[2].length = &address_len;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = &age;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = phonenumber;
    bind[4].buffer_length = sizeof(phonenumber);
    bind[4].length = &phone_len;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = email;
    bind[5].buffer_length = sizeof(email);
    bind[5].length = &email_len;

    if (mysql_stmt_bind_param(stmt, bind) != 0) {
        printf("Binding failed: %s\n", mysql_stmt_error(stmt));
    } else if (mysql_stmt_execute(stmt) == 0) {
        printf("\nEmployee added successfully!\n");
        printf("Generated Employee ID: %llu\n",
               (unsigned long long)mysql_insert_id(conn));
    } else {
        printf("Error adding employee: %s\n", mysql_stmt_error(stmt));
    }

    mysql_stmt_close(stmt);
}

// 2. DISPLAY ALL EMPLOYEES
void displayall() {
    const char *sql =
        "SELECT emp_id, name, dept_id, address, age, phonenumber, email "
        "FROM Employee ORDER BY emp_id";

    if (mysql_query(conn, sql) != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_ROW row;

    if (mysql_num_rows(result) == 0) {
        printf("\nNo employees found.\n");
        mysql_free_result(result);
        return;
    }

    printf("\n========== EMPLOYEE RECORDS ==========\n");

    while ((row = mysql_fetch_row(result)) != NULL) {
        printf("\nEmployee ID: %s", row[0] ? row[0] : "NULL");
        printf("\nName: %s", row[1] ? row[1] : "NULL");
        printf("\nDepartment ID: %s", row[2] ? row[2] : "NULL");
        printf("\nAddress: %s", row[3] ? row[3] : "NULL");
        printf("\nAge: %s", row[4] ? row[4] : "NULL");
        printf("\nPhone Number: %s", row[5] ? row[5] : "NULL");
        printf("\nEmail: %s\n", row[6] ? row[6] : "NULL");
        printf("--------------------------------------\n");
    }

    mysql_free_result(result);
}

// 3. SEARCH EMPLOYEE BY ID
void searchbyid() {
    int id;
    char query[200];

    printf("\nEnter Employee ID to search: ");

    if (scanf("%d", &id) != 1) {
        clearinput();
        printf("Invalid Employee ID.\n");
        return;
    }
    clearinput();

    snprintf(query, sizeof(query),
        "SELECT emp_id, name, dept_id, address, age, phonenumber, email "
        "FROM Employee WHERE emp_id = %d", id);

    if (mysql_query(conn, query) != 0) {
        printf("Search failed: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row == NULL) {
        printf("\nEmployee with ID %d not found.\n", id);
    } else {
        printf("\n========== EMPLOYEE DETAILS ==========\n");
        printf("Employee ID: %s\n", row[0] ? row[0] : "NULL");
        printf("Name: %s\n", row[1] ? row[1] : "NULL");
        printf("Department ID: %s\n", row[2] ? row[2] : "NULL");
        printf("Address: %s\n", row[3] ? row[3] : "NULL");
        printf("Age: %s\n", row[4] ? row[4] : "NULL");
        printf("Phone Number: %s\n", row[5] ? row[5] : "NULL");
        printf("Email: %s\n", row[6] ? row[6] : "NULL");
        printf("======================================\n");
    }

    mysql_free_result(result);
}

// 4. DELETE EMPLOYEE
void deleteEmployee() {
    int id;

    printf("\nEnter Employee ID to delete: ");

    if (scanf("%d", &id) != 1) {
        clearinput();
        printf("Invalid Employee ID.\n");
        return;
    }
    clearinput();

    const char *sql = "DELETE FROM Employee WHERE emp_id = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);

    if (stmt == NULL) {
        printf("Statement initialization failed: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        printf("Prepare failed: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND param[1] = {0};

    param[0].buffer_type = MYSQL_TYPE_LONG;
    param[0].buffer = &id;

    if (mysql_stmt_bind_param(stmt, param) != 0) {
        printf("Binding failed: %s\n", mysql_stmt_error(stmt));
    } else if (mysql_stmt_execute(stmt) != 0) {
        printf("Delete failed: %s\n", mysql_stmt_error(stmt));
    } else if (mysql_stmt_affected_rows(stmt) > 0) {
        printf("\nEmployee deleted successfully!\n");
    } else {
        printf("\nEmployee with ID %d not found.\n", id);
    }

    mysql_stmt_close(stmt);
}

// 5. UPDATE EMPLOYEE
void updateEmployee() {
    int id, choice;
    int intValue = 0;
    char strValue[257] = {0};

    printf("\nEnter Employee ID to update: ");

    if (scanf("%d", &id) != 1) {
        clearinput();
        printf("Invalid Employee ID.\n");
        return;
    }
    clearinput();

    printf("\nWhat do you want to update?\n");
    printf("1. Name\n");
    printf("2. Department ID\n");
    printf("3. Address\n");
    printf("4. Age\n");
    printf("5. Phone Number\n");
    printf("6. Email\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        clearinput();
        printf("Invalid choice.\n");
        return;
    }
    clearinput();

    const char *column = NULL;

    switch (choice) {
        case 1:
            column = "name";
            printf("Enter new name: ");
            readline(strValue, sizeof(strValue));
            if (strlen(strValue) == 0 || strlen(strValue) > 50) {
                printf("Name must contain 1-50 characters.\n");
                return;
            }
            break;

        case 2:
            column = "dept_id";
            printf("Enter new Department ID: ");
            if (scanf("%d", &intValue) != 1) {
                clearinput();
                printf("Invalid Department ID.\n");
                return;
            }
            clearinput();
            break;

        case 3:
            column = "address";
            printf("Enter new address: ");
            readline(strValue, sizeof(strValue));
            if (strlen(strValue) > 100) {
                printf("Address cannot exceed 100 characters.\n");
                return;
            }
            break;

        case 4:
            column = "age";
            printf("Enter new age: ");
            if (scanf("%d", &intValue) != 1) {
                clearinput();
                printf("Invalid age.\n");
                return;
            }
            clearinput();
            break;

        case 5:
            column = "phonenumber";
            printf("Enter new phone number: ");
            readline(strValue, sizeof(strValue));
            if (strlen(strValue) > 15) {
                printf("Phone number cannot exceed 15 characters.\n");
                return;
            }
            break;

        case 6:
            column = "email";
            printf("Enter new email: ");
            readline(strValue, sizeof(strValue));
            if (strlen(strValue) > 256) {
                printf("Email cannot exceed 256 characters.\n");
                return;
            }
            break;

        default:
            printf("Invalid choice.\n");
            return;
    }

    char sql[200];

    snprintf(sql, sizeof(sql),
        "UPDATE Employee SET %s = ? WHERE emp_id = ?", column);

    MYSQL_STMT *stmt = mysql_stmt_init(conn);

    if (stmt == NULL) {
        printf("Statement initialization failed: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        printf("Prepare failed: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND param[2] = {0};
    unsigned long strLength = strlen(strValue);

    if (choice == 2 || choice == 4) {
        param[0].buffer_type = MYSQL_TYPE_LONG;
        param[0].buffer = &intValue;
    } else {
        param[0].buffer_type = MYSQL_TYPE_STRING;
        param[0].buffer = strValue;
        param[0].buffer_length = sizeof(strValue);
        param[0].length = &strLength;
    }

    param[1].buffer_type = MYSQL_TYPE_LONG;
    param[1].buffer = &id;

    if (mysql_stmt_bind_param(stmt, param) != 0) {
        printf("Binding failed: %s\n", mysql_stmt_error(stmt));
    } else if (mysql_stmt_execute(stmt) != 0) {
        printf("Update failed: %s\n", mysql_stmt_error(stmt));
    } else if (mysql_stmt_affected_rows(stmt) > 0) {
        printf("\nEmployee updated successfully!\n");
    } else {
        printf("\nNo record updated. Employee may not exist or the value is unchanged.\n");
    }

    mysql_stmt_close(stmt);
}

// 6. EMPLOYEE MENU
void employeeMenu() {
    int choice;

    // Reconnect if the previous connection was closed
    if (conn == NULL) {
        connectDB();
    }

    if (conn == NULL) {
        printf("Database connection failed.\n");
        return;
    }

    do {
        printf("\n========== EMPLOYEE SERVICES ==========\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearinput();
            printf("Invalid input. Enter a number.\n");
            continue;
        }

        clearinput();

        switch (choice) {
            case 1:
                addemployee();
                break;

            case 2:
                displayall();
                break;

            case 3:
                searchbyid();
                break;

            case 4:
                updateEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 0:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);
}
>>>>>>> 4ca925396e71162ca5df19ab07e15ec06d428f8d
