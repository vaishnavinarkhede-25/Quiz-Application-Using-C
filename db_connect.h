
#ifndef DB_CONNECT_H
#define DB_CONNECT_H

#include <mysql.h>

MYSQL *connectDB(void);
void closeDB(MYSQL *conn);

#endif
