#include <stdlib.h>
#include <stdio.h>
#include "db_connect.h"
#include "quiz.h"

MYSQL *connectDB(void)
{
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return NULL;
    }

    if (mysql_real_connect(
            conn,
            "localhost",
            "root",
            "MYSQL_PASS",
            "quiz_db",
            3306,
            NULL,
            0) == NULL)
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return NULL;
    }

    printf("\nConnected to MySQL successfully!\n");
    printf("Database: quiz_db\n");

    return conn;
}

void closeDB(MYSQL *conn)
{
    if (conn != NULL)
    {
        mysql_close(conn);
        printf("MySQL connection closed.\n");
    }
}
