#include <stdio.h>
#include <sqlite3.h> // https://sqlite.org/cintro.html

// Callback function required to print the results of a SELECT query
static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("------------------------\n");
    return 0;
}

void setup_db(sqlite3* db) {
    const char *setup_sql = 
        "CREATE TABLE users (id INTEGER PRIMARY KEY, name TEXT, secret_key TEXT);"
        "INSERT INTO users (name, secret_key) VALUES ('admin', 'SUPER_SECRET_ADMIN_KEY');"
        "INSERT INTO users (name, secret_key) VALUES ('alice', 'alices_personal_key');"
        "INSERT INTO users (name, secret_key) VALUES ('bob', 'bobs_personal_key');";

    sqlite3_exec(db, setup_sql, 0, 0, NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <username>\n", argv[0]);
        return 1;
    }
    
    sqlite3 *db;
    char *errMsg = 0;
    
    sqlite3_open(":memory:", &db); // Open in-memory DB
    
    setup_db(db); // Populate the DB
    
    char query[256];
    snprintf(query, sizeof(query), "SELECT * FROM users WHERE name = '%s';", argv[1]);
    
    // Execute the query and pass the callback function to print the results
    printf("\nExecuting Query: %s\n\n", query);
    sqlite3_exec(db, query, callback, 0, &errMsg);
    
    sqlite3_close(db);
    return 0;
}








// ./bin/sql_inj "admin' OR 1=1; --"