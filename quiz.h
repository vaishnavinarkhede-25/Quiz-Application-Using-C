
#ifndef QUIZ_H
#define QUIZ_H

#include <mysql.h>

void displayCategories(MYSQL *conn);
int selectCategory(MYSQL *conn);
void displayQuestions(MYSQL *conn, int categoryId);
void startQuiz(MYSQL *conn, int categoryId, char playerName[]);

#endif
