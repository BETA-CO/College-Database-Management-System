#include <stdio.h>
#include <mysql.h>
#include <stdlib.h>
#include <time.h>

MYSQL *conn;
FILE *logFile;

void convertToHex(char password[], char hex[])
{
    int i, j = 0;
    for (i = 0; password[i] != '\0'; i++)
    {
        sprintf(&hex[j], "%02X", (unsigned char)password[i]);
        j += 2;
    }
    hex[j] = '\0';
}

void writeLog(char message[])
{
    logFile = fopen("logs.txt", "a");

    if (logFile == NULL)
    {
        printf("Unable to open log file!\n");
        return;
    }

    time_t currentTime = time(NULL);

    fprintf(logFile, "[%s] %s\n", ctime(&currentTime), message);

    fclose(logFile);
}

void connectDB()
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MYSQL initialization failed");
        exit(1);
    }

    if (mysql_real_connect(
            conn,
            "localhost",
            "root",
            "Rohit@2007",
            "company",
            3306,
            NULL,
            0) == NULL)
    {
        printf("Connection Failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("Connected to Database Successfully!\n");
    writeLog("Connected to Database Successfully!");
}

#include "main\mainmanagement.c"
#include "main\employee.c"
#include "main\course.c"
#include "main\student.c"

int login()
{
    
}

int main()
{
    connectDB();
    return 0;
}