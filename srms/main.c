#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_STUD "students.txt"
#define FILE_LOGIN "credentials.txt"

typedef struct {
    int rno;
    char sname[50];
    float score;
} STUD;

char role[15];
char loggedUser[30];

/* Function Headers */
int authenticate();
void dashboard();
void adminPanel();
void staffPanel();

void addRecord();
void showAll();
void searchRecord();
void editRecord();
void removeRecord();

int main() {
    if (authenticate())
        dashboard();
    else
        printf("Login failed. Program terminated.\n");

    return 0;
}

int authenticate() {

    char uname[25], pass[25];
    char fu[25], fp[25], fr[15];

    printf("====== LOGIN ======\n");
    printf("Username: ");
    scanf("%24s", uname);
    printf("Password: ");
    scanf("%24s", pass);

    FILE *log = fopen(FILE_LOGIN, "r");
    if (!log) {
        printf("Error: credentials.txt missing!\n");
        return 0;
    }

    while (fscanf(log, "%s %s %s", fu, fp, fr) == 3) {
        if (strcmp(uname, fu) == 0 && strcmp(pass, fp) == 0) {
            strcpy(role, fr);
            strcpy(loggedUser, fu);
            fclose(log);
            return 1;
        }
    }

    fclose(log);
    return 0;
}

void dashboard() {

    if (strcmp(role, "ADMIN") == 0)
        adminPanel();
    else
        staffPanel();
}

/* ADMIN MENU */
void adminPanel() {

    int opt;

    do {
        printf("\n====== ADMIN MENU ======\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Choose: ");
        scanf("%d", &opt);

        switch (opt) {
            case 1: addRecord(); break;
            case 2: showAll(); break;
            case 3: searchRecord(); break;
            case 4: editRecord(); break;
            case 5: removeRecord(); break;
            case 6: printf("Logged out.\n"); return;
            default: printf("Invalid choice!\n");
        }

    } while (1);
}

/* STAFF MENU */
void staffPanel() {

    int opt;

    do {
        printf("\n====== STAFF MENU ======\n");
        printf("1. View Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Choose: ");
        scanf("%d", &opt);

        switch (opt) {
            case 1: showAll(); break;
            case 2: searchRecord(); break;
            case 3: printf("Logged out.\n"); return;
            default: printf("Invalid choice!\n");
        }

    } while (1);
}

/* CRUD FUNCTIONS */

void addRecord() {

    STUD st;
    FILE *fp = fopen(FILE_STUD, "a");

    if (!fp) {
        printf("Error opening student file!\n");
        return;
    }

    printf("Roll No: ");
    scanf("%d", &st.rno);
    printf("Name: ");
    scanf("%49s", st.sname);
    printf("Marks: ");
    scanf("%f", &st.score);

    fprintf(fp, "%d %s %.2f\n", st.rno, st.sname, st.score);

    fclose(fp);

    printf("Student added successfully.\n");
}

void showAll() {

    STUD st;
    FILE *fp = fopen(FILE_STUD, "r");

    if (!fp) {
        printf("Error reading student file!\n");
        return;
    }

    printf("\n==== STUDENT LIST ====\n");
    printf("RNO\tNAME\tMARKS\n");

    while (fscanf(fp, "%d %s %f", &st.rno, st.sname, &st.score) == 3) {
        printf("%d\t%s\t%.2f\n", st.rno, st.sname, st.score);
    }

    fclose(fp);
}

void searchRecord() {

    int rn, flag = 0;
    STUD st;

    FILE *fp = fopen(FILE_STUD, "r");
    if (!fp) {
        printf("File error!\n");
        return;
    }

    printf("Enter Roll No: ");
    scanf("%d", &rn);

    while (fscanf(fp, "%d %s %f", &st.rno, st.sname, &st.score) == 3) {
        if (st.rno == rn) {
            printf("FOUND: %d %s %.2f\n", st.rno, st.sname, st.score);
            flag = 1;
            break;
        }
    }

    if (!flag)
        printf("Record not found.\n");

    fclose(fp);
}

void editRecord() {

    int rn, found = 0;
    STUD st;

    printf("Enter Roll No to modify: ");
    scanf("%d", &rn);

    FILE *fp = fopen(FILE_STUD, "r");
    FILE *tmp = fopen("temp.txt", "w");

    if (!fp || !tmp) {
        printf("File error!\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &st.rno, st.sname, &st.score) == 3) {
        if (st.rno == rn) {
            printf("Old Data: %d %s %.2f\n", st.rno, st.sname, st.score);
            printf("New Name: ");
            scanf("%49s", st.sname);
            printf("New Marks: ");
            scanf("%f", &st.score);
            found = 1;
        }
        fprintf(tmp, "%d %s %.2f\n", st.rno, st.sname, st.score);
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        printf("Roll No not found.\n");
        remove("temp.txt");
    } else {
        remove(FILE_STUD);
        rename("temp.txt", FILE_STUD);
        printf("Updated successfully.\n");
    }
}

void removeRecord() {

    int rn, found = 0;
    STUD st;

    printf("Enter Roll No to delete: ");
    scanf("%d", &rn);

    FILE *fp = fopen(FILE_STUD, "r");
    FILE *tmp = fopen("temp.txt", "w");

    if (!fp || !tmp) {
        printf("File error!\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &st.rno, st.sname, &st.score) == 3) {
        if (st.rno == rn) {
            printf("Deleted: %d %s %.2f\n", st.rno, st.sname, st.score);
            found = 1;
        } else {
            fprintf(tmp, "%d %s %.2f\n", st.rno, st.sname, st.score);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found)
        printf("Roll No not found.\n");
    else {
        remove(FILE_STUD);
        rename("temp.txt", FILE_STUD);
        printf("Record removed.\n");
    }
}