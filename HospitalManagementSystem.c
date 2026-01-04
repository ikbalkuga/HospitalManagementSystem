#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#define MAX_HOSPITALS 50
#define MAX_PATIENTS 3

struct hospital {
    char name[50];
    char city[50];
    int beds;
    float price;
    float rating;
    int reviews;
};

struct patient {
    char name[50];
    int age;
};


void printHospital(struct hospital h) {
    printf("Hospital Name : %s\n", h.name);
    printf("City          : %s\n", h.city);
    printf("Beds          : %d\n", h.beds);
    printf("Price         : %.2f\n", h.price);
    printf("Rating        : %.1f (%d reviews)\n\n",
           h.rating, h.reviews);
}

void printPatient(struct patient p) {
    printf("  Patient: %-10s | Age: %d\n", p.name, p.age);
}

void printAllHospitals(struct hospital h[], int n) {
    for (int i = 0; i < n; i++)
        printHospital(h[i]);
}


void sortByPrice(struct hospital h[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (h[j].price > h[j + 1].price) {
                struct hospital t = h[j];
                h[j] = h[j + 1];
                h[j + 1] = t;
            }
}

void sortByBeds(struct hospital h[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (h[j].beds < h[j + 1].beds) {
                struct hospital t = h[j];
                h[j] = h[j + 1];
                h[j + 1] = t;
            }
}

void sortByName(struct hospital h[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (strcmp(h[j].name, h[j + 1].name) > 0) {
                struct hospital t = h[j];
                h[j] = h[j + 1];
                h[j + 1] = t;
            }
}

void sortByRating(struct hospital h[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (h[j].rating * h[j].reviews <
                h[j + 1].rating * h[j + 1].reviews) {
                struct hospital t = h[j];
                h[j] = h[j + 1];
                h[j + 1] = t;
            }
}


void printHospitalInCity(struct hospital h[], int n) {
    char city[50];
    int found = 0;

    printf("Enter city: ");
    scanf("%s", city);

    printf("\nHospitals in %s:\n\n", city);
    for (int i = 0; i < n; i++) {
        if (_stricmp(h[i].city, city) == 0) {
            printHospital(h[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No hospital found in this city.\n");
}


int loadHospitalsFromDB(struct hospital h[], int max) {

    SQLHENV env;
    SQLHDBC dbc;
    SQLHSTMT stmt;
    SQLRETURN ret;
    int count = 0;

    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
    SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION,
                  (void*)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);

    ret = SQLConnect(
        dbc,
        (SQLCHAR*)"HospitalDB", SQL_NTS,
        NULL, 0,
        NULL, 0
    );

    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        printf("Database connection failed\n");
        return 0;
    }

    SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);

    ret = SQLExecDirect(
        stmt,
        (SQLCHAR*)
        "SELECT Name, City, Beds, Price, Rating, Reviews FROM Hospitals",
        SQL_NTS
    );

    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        printf("SQL query failed\n");
        return 0;
    }

    while (SQLFetch(stmt) == SQL_SUCCESS && count < max) {

        SQLGetData(stmt, 1, SQL_C_CHAR,
                   h[count].name, sizeof(h[count].name), NULL);
        SQLGetData(stmt, 2, SQL_C_CHAR,
                   h[count].city, sizeof(h[count].city), NULL);
        SQLGetData(stmt, 3, SQL_C_LONG,
                   &h[count].beds, 0, NULL);
        SQLGetData(stmt, 4, SQL_C_FLOAT,
                   &h[count].price, 0, NULL);
        SQLGetData(stmt, 5, SQL_C_FLOAT,
                   &h[count].rating, 0, NULL);
        SQLGetData(stmt, 6, SQL_C_LONG,
                   &h[count].reviews, 0, NULL);

        count++;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    SQLDisconnect(dbc);
    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    SQLFreeHandle(SQL_HANDLE_ENV, env);

    return count;
}


int main() {

    struct hospital hospitals[MAX_HOSPITALS];

    int hospitalCount = loadHospitalsFromDB(hospitals, MAX_HOSPITALS);

    if (hospitalCount == 0) {
        printf("No hospital data loaded.\n");
        return 1;
    }

    struct patient patients[MAX_HOSPITALS][MAX_PATIENTS] = {
        {{"Ali",30},{"Ayse",40},{"Mehmet",50}},
        {{"Ahmet",25},{"Zeynep",35},{"Can",45}},
        {{"Ece",20},{"Deniz",60},{"Burak",55}},
        {{"Mert",33},{"Elif",44},{"Ozan",29}},
        {{"Cem",38},{"Sena",48},{"Irem",27}}
    };

    int choice;

    do {
        printf("\n=========== HOSPITAL MANAGEMENT SYSTEM ===========\n");
        printf("1. Print Hospitals\n");
        printf("2. Print Patients\n");
        printf("3. Sort Hospitals by Price\n");
        printf("4. Sort Hospitals by Beds\n");
        printf("5. Sort Hospitals by Name\n");
        printf("6. Sort Hospitals by Rating\n");
        printf("7. Filter Hospitals by City\n");
        printf("8. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printAllHospitals(hospitals, hospitalCount);
            break;

        case 2:
            for (int i = 0; i < hospitalCount; i++) {
                printf("\nHospital: %s\n", hospitals[i].name);
                for (int j = 0; j < MAX_PATIENTS; j++)
                    printPatient(patients[i][j]);
            }
            break;

        case 3:
            sortByPrice(hospitals, hospitalCount);
            printAllHospitals(hospitals, hospitalCount);
            break;

        case 4:
            sortByBeds(hospitals, hospitalCount);
            printAllHospitals(hospitals, hospitalCount);
            break;

        case 5:
            sortByName(hospitals, hospitalCount);
            printAllHospitals(hospitals, hospitalCount);
            break;

        case 6:
            sortByRating(hospitals, hospitalCount);
            printAllHospitals(hospitals, hospitalCount);
            break;

        case 7:
            printHospitalInCity(hospitals, hospitalCount);
            break;

        case 8:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 8);

    return 0;
}
