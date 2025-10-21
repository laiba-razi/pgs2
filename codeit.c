#include <stdio.h>
#include <stdlib.h>
#include <libpq-fe.h>

int main() {
    PGconn *conn;
    PGresult *res;
    int choice, num;

    conn = PQconnectdb("host=localhost dbname=testdb user=laibarazi password=#breath");
    if (PQstatus(conn) != CONNECTION_OK) {
        printf("Connection failed: %s\n", PQerrorMessage(conn));
        PQfinish(conn);
        return 1;
    }

    PQexec(conn, "CREATE TABLE IF NOT EXISTS numbers (id SERIAL PRIMARY KEY, value INT)");

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Enter a number\n");
        printf("2. Print all numbers\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter number: ");
            scanf("%d", &num);
            char query[100];
            sprintf(query, "INSERT INTO numbers(value) VALUES(%d)", num);
            res = PQexec(conn, query);
            PQclear(res);
            printf("Number saved to database.\n");
        }
        else if (choice == 2) {
            res = PQexec(conn, "SELECT value FROM numbers ORDER BY id");
            if (PQresultStatus(res) != PGRES_TUPLES_OK) {
                printf("Error reading data.\n");
                PQclear(res);
                continue;
            }

            int rows = PQntuples(res);
            printf("\nNumbers so far:\n");
            if (rows == 0) printf("(no numbers yet)\n");
            for (int i = 0; i < rows; i++) {
                printf("%s\n", PQgetvalue(res, i, 0));
            }
            PQclear(res);
        }
        else if (choice == 3) {
            res = PQexec(conn, "SELECT value FROM numbers ORDER BY id");
            if (PQresultStatus(res) != PGRES_TUPLES_OK) {
                printf("Error reading data.\n");
                PQclear(res);
            } else {
                int rows = PQntuples(res);
                printf("\nNumbers in database before quitting:\n");
                if (rows == 0) printf("(no numbers yet)\n");
                for (int i = 0; i < rows; i++) {
                    printf("%s\n", PQgetvalue(res, i, 0));
                }
                PQclear(res);
            }

            printf("Quitting...\n");
            break; 
        }
        else {
            printf("Invalid choice.\n");
        }
    }

    PQfinish(conn); 
    return 0;
}
