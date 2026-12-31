
#include <stdio.h>
#include <string.h>
#include "db_connect.h"
#include "quiz.h"

int main()
{
    MYSQL *conn;
    int categoryId;
    char playerName[100];

    printf("================================\n");
    printf("       QUIZ APPLICATION\n");
    printf("================================\n");

    printf("\nEnter player name: ");
    fgets(playerName, sizeof(playerName), stdin);

    // Remove newline from the entered name
    playerName[strcspn(playerName, "\n")] = '\0';

    if (strlen(playerName) == 0)
    {
        printf("Player name cannot be empty!\n");
        return 1;
    }

    printf("\nWelcome, %s!\n", playerName);

    conn = connectDB();

    if (conn == NULL)
    {
        printf("Unable to connect to database.\n");
        return 1;
    }

    displayCategories(conn);

    categoryId = selectCategory(conn);

    if (categoryId != 0)
    {
        startQuiz(conn, categoryId, playerName);
    }

    closeDB(conn);

    return 0;
}
