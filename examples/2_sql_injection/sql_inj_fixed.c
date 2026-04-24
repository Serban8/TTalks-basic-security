#include <stdio.h>
#include <string.h>
#include <sqlite3.h> // https://sqlite.org/cintro.html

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
    sqlite3_open(":memory:", &db);
    setup_db(db);
    
    // Prepare the statement with a placeholder (?)
    sqlite3_stmt *stmt;
    const char *query = "SELECT * FROM users WHERE name = ?;";
    
    if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) != SQLITE_OK) {
        printf("Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    
    // Bind the user input to the placeholder safely
    // The '1' is the index of the placeholder (starts at 1)
    // SQLITE_STATIC tells SQLite the string won't be modified in memory while executing
    if (sqlite3_bind_text(stmt, 1, argv[1], -1, SQLITE_STATIC) != SQLITE_OK) {
        printf("Failed to bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }
    
    printf("\nExecuting Secure Query for user: %s\n\n", argv[1]);
    
    // Execute the statement and iterate through the rows
    int result;
    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Fetch values column by column
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        const unsigned char *secret = sqlite3_column_text(stmt, 2);
        
        printf("id = %d\n", id);
        printf("name = %s\n", name ? (const char*)name : "NULL");
        printf("secret_key = %s\n", secret ? (const char*)secret : "NULL");
        printf("------------------------\n");
    }
    
    if (result != SQLITE_DONE) {
        printf("Execution failed: %s\n", sqlite3_errmsg(db));
    }
    
    // Clean up the statement
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}

// also check https://github.com/srombauts/sqlitecpp for cleaner C++ syntax