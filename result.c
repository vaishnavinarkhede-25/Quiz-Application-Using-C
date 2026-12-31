
#include <stdio.h>
#include <string.h>
#include "result.h"

void saveResult(MYSQL *conn, int categoryId,
                int total, int correct, int wrong,
                int score, float percentage,
                char playerName[])
{
    char query[700];
    char escapedName[201];

    // Safely handle special characters in the name
    mysql_real_escape_string(
        conn, escapedName, playerName, strlen(playerName)
    );

    sprintf(query,
            "INSERT INTO results "
            "(player_name, category_id, total_questions, correct_answers, "
            "wrong_answers, score, percentage) "
            "VALUES ('%s', %d, %d, %d, %d, %d, %.2f)",
            escapedName, categoryId, total, correct,
            wrong, score, percentage);

    if (mysql_query(conn, query))
    {
        printf("\nFailed to save result: %s\n", mysql_error(conn));
    }
    else
    {
        printf("\nQuiz result saved successfully in database!\n");
    }
}
