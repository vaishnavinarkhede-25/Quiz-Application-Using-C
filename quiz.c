#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "quiz.h"
#include "result.h"

void displayCategories(MYSQL *conn)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    const char *query = "SELECT category_id, category_name FROM categories";

    if (mysql_query(conn, query))
    {
        printf("Query failed: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Unable to fetch categories!\n");
        return;
    }

    printf("\n========== QUIZ CATEGORIES ==========\n");

    while ((row = mysql_fetch_row(res)))
    {
        printf("%s. %s\n", row[0], row[1]);
    }

    mysql_free_result(res);
}

int selectCategory(MYSQL *conn)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    int choice;
    int categoryId = 0;

    printf("\nEnter category number: ");
    scanf("%d", &choice);

    char query[200];

    sprintf(query,
            "SELECT category_id, category_name FROM categories WHERE category_id = %d",
            choice);

    if (mysql_query(conn, query))
    {
        printf("Query failed: %s\n", mysql_error(conn));
        return 0;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Unable to fetch category!\n");
        return 0;
    }

    row = mysql_fetch_row(res);

    if (row == NULL)
    {
        printf("\nInvalid category selection!\n");
    }
    else
    {
        categoryId = atoi(row[0]);
        printf("\nYou selected: %s\n", row[1]);
    }

    mysql_free_result(res);

    return categoryId;
}

void displayQuestions(MYSQL *conn, int categoryId)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    char query[300];

    sprintf(query,
            "SELECT question_text, option_a, option_b, option_c, option_d "
            "FROM questions WHERE category_id = %d",
            categoryId);

    if (mysql_query(conn, query))
    {
        printf("Query failed: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Unable to fetch questions!\n");
        return;
    }

    printf("\n========== QUIZ QUESTIONS ==========\n");

    int questionNumber = 1;

    while ((row = mysql_fetch_row(res)))
    {
        printf("\nQ%d. %s\n", questionNumber, row[0]);
        printf("A. %s\n", row[1]);
        printf("B. %s\n", row[2]);
        printf("C. %s\n", row[3]);
        printf("D. %s\n", row[4]);

        questionNumber++;
    }

    if (questionNumber == 1)
    {
        printf("\nNo questions available for this category.\n");
    }

    mysql_free_result(res);
}

void startQuiz(MYSQL *conn, int categoryId, char playerName[])
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    char query[300];

    sprintf(query,
            "SELECT question_text, option_a, option_b, option_c, option_d, correct_answer "
            "FROM questions WHERE category_id = %d",
            categoryId);

    if (mysql_query(conn, query))
    {
        printf("Query failed: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Unable to fetch questions!\n");
        return;
    }

    int total = 0;
    int correct = 0;
    int wrong = 0;

    char answer;

    printf("\n========== STARTING QUIZ ==========\n");
printf("Player Name    : %s\n", playerName);
    while ((row = mysql_fetch_row(res)))
    {
        total++;

        printf("\nQ%d. %s\n", total, row[0]);
        printf("A. %s\n", row[1]);
        printf("B. %s\n", row[2]);
        printf("C. %s\n", row[3]);
        printf("D. %s\n", row[4]);

        printf("\nEnter your answer (A/B/C/D): ");
        scanf(" %c", &answer);

        answer = toupper(answer);

        if (answer != 'A' && answer != 'B' &&
            answer != 'C' && answer != 'D')
        {
            printf("Invalid answer! Marked as wrong.\n");
            wrong++;
        }
        else if (answer == toupper(row[5][0]))
        {
            printf("Correct answer!\n");
            correct++;
        }
        else
        {
            printf("Wrong answer!\n");
            wrong++;
        }
    }

    mysql_free_result(res);

    if (total == 0)
    {
        printf("\nNo questions available!\n");
        return;
    }

    float percentage = (correct * 100.0f) / total;
saveResult(conn, categoryId, total, correct,
           wrong, correct, percentage, playerName);
           
    printf("\n========== QUIZ RESULT ==========\n");
    printf("Player Name    : %s\n", playerName);
    printf("Total Questions : %d\n", total);
    printf("Correct Answers: %d\n", correct);
    printf("Wrong Answers  : %d\n", wrong);
    printf("Score          : %d/%d\n", correct, total);
    printf("Percentage     : %.2f%%\n", percentage);

    if (percentage >= 80)
        printf("Performance    : Excellent!\n");
    else if (percentage >= 60)
        printf("Performance    : Good!\n");
    else if (percentage >= 40)
        printf("Performance    : Average\n");
    else
        printf("Performance    : Needs Improvement\n");
}
