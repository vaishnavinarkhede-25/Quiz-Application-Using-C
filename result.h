#ifndef RESULT_H
#define RESULT_H

#include <mysql.h>

void saveResult(MYSQL *conn, int categoryId,
                int total, int correct, int wrong,
                int score, float percentage,
                char playerName[]);

#endif