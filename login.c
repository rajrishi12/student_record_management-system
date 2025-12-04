#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUD_FILE "students.txt"
#define CRE_FILE  "credentials.txt"

char currentUser[50];
char currentRole[20];
char currentDOB[20];

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

typedef struct {
    int roll;
    char name[50];
    float cs, oop, dm, de;
    int total, attended;
} STUD;

int login() {
    char inUser[50], inPass[50];
    char u[50], p[50], r[50], dob[50];

    printf("\n=== LOGIN ===\n");
    printf("USERNAME: ");
    scanf("%s", inUser);
    printf("PASSWORD: ");
    scanf("%s", inPass);

    FILE *fp = fopen(CRE_FILE, "r");
    if (!fp) {
        printf("Credential file missing.\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s %s", u, p, r, dob) == 4) {
        if (strcmp(inUser, u) == 0 && strcmp(inPass, p) == 0) {
            strcpy(currentUser, u);
            strcpy(currentRole, r);
            strcpy(currentDOB, dob);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void forgotPassword() {
    char user[50], dob[50];
    char u[50], p[50], r[50], d[50];

    printf("\n=== FORGOT PASSWORD ===\n");
    printf("USERNAME: ");
    scanf("%s", user);
    printf("DOB (YYYY-MM-DD): ");
    scanf("%s", dob);

    FILE *fp = fopen(CRE_FILE, "r");
    FILE *tmp = fopen("temp_cred.txt", "w");

    int found = 0;

    while (fscanf(fp, "%s %s %s %s", u, p, r, d) == 4) {
        if (strcmp(u, user) == 0 && strcmp(d, dob) == 0) {
            found = 1;
            char newPass[50];
            printf("Enter NEW PASSWORD: ");
            scanf("%s", newPass);
            fprintf(tmp, "%s %s %s %s\n", u, newPass, r, d);
        } else {
            fprintf(tmp, "%s %s %s %s\n", u, p, r, d);
        }
    }

    fclose(fp);
    fclose(tmp);
    remove(CRE_FILE);
    rename("temp_cred.txt", CRE_FILE);

    if (found)
        printf("\nYour password was updated.\n");
    else
        printf("\nUsername or DOB not matched.\n");
}

void addStudent() {
    STUD s;
    printf("\n--- ADD STUDENT ---\n");
    printf("Roll: ");
    scanf("%d", &s.roll);
    clearBuffer();

    printf("Name: ");
    scanf(" %[^\n]", s.name);

    printf("\nEnter Marks Below:\n");
    printf("Coding Skills: ");
    scanf("%f", &s.cs);
    printf("OOP with C++: ");
    scanf("%f", &s.oop);
    printf("Discrete Mathematics: ");
    scanf("%f", &s.dm);
    printf("Digital Electronics: ");
    scanf("%f", &s.de);

    printf("\nTotal Classes Conducted: ");
    scanf("%d", &s.total);
    printf("Classes Attended: ");
    scanf("%d", &s.attended);

    FILE *fp = fopen(STUD_FILE, "a");
    fprintf(fp, "%d %s %.2f %.2f %.2f %.2f %d %d\n",
            s.roll, s.name, s.cs, s.oop, s.dm, s.de, s.total, s.attended);
    fclose(fp);

    printf("Student Added.\n");
}

void displayStudents() {
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) {
        printf("No student file.\n");
        return;
    }

    STUD s;
    printf("\nROLL\tNAME\n------------------\n");
    while (fscanf(fp, "%d %s %f %f %f %f %d %d",
                  &s.roll, s.name, &s.cs, &s.oop,
                  &s.dm, &s.de, &s.total, &s.attended) == 8) {
        printf("%d\t%s\n", s.roll, s.name);
    }
    fclose(fp);
}

void showMarks() {
    int r;
    printf("Enter Roll: ");
    scanf("%d", &r);

    FILE *fp = fopen(STUD_FILE, "r");
    if(!fp){
        printf("Student file missing.\n");
        return;
    }

    STUD s;

    while (fscanf(fp, "%d %s %f %f %f %f %d %d",
                  &s.roll, s.name, &s.cs, &s.oop,
                  &s.dm, &s.de, &s.total, &s.attended) == 8) {
        if (s.roll == r) {
            printf("\n--- MARKS for %s ---\n", s.name);
            printf("Coding Skills: %.2f\n", s.cs);
            printf("OOP with C++: %.2f\n", s.oop);
            printf("Discrete Math: %.2f\n", s.dm);
            printf("Digital Electronics: %.2f\n", s.de);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("Not found.\n");
}

void showAttendance() {
    int r;
    printf("Enter Roll: ");
    scanf("%d", &r);

    FILE *fp = fopen(STUD_FILE, "r");
    if(!fp){
        printf("Student file missing.\n");
        return;
    }

    STUD s;

    while (fscanf(fp, "%d %s %f %f %f %f %d %d",
                  &s.roll, s.name, &s.cs, &s.oop,
                  &s.dm, &s.de, &s.total, &s.attended) == 8) {
        if (s.roll == r) {
            float perc = (float)s.attended / s.total * 100;
            printf("\n--- Attendance for %s ---\n", s.name);
            printf("Total: %d\n", s.total);
            printf("Attended: %d\n", s.attended);
            printf("Percentage: %.2f\n", perc);

            if (perc < 75) {
                int needed = (0.75 * s.total) - s.attended;
                if (needed < 0) needed = 0;
                printf("Need %d more classes.\n", needed);
            } else {
                printf("Eligible for SEM Exam\n");
            }
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("Not found.\n");
}

void deleteStudent() {
    int r;
    printf("Enter Roll: ");
    scanf("%d", &r);

    FILE *fp = fopen(STUD_FILE, "r");
    FILE *tmp = fopen("temp.txt", "w");

    STUD s;
    int found = 0;

    while (fscanf(fp, "%d %s %f %f %f %f %d %d",
                  &s.roll, s.name, &s.cs, &s.oop,
                  &s.dm, &s.de, &s.total, &s.attended) == 8) {
        if (s.roll == r) found = 1;
        else fprintf(tmp, "%d %s %.2f %.2f %.2f %.2f %d %d\n",
                      s.roll, s.name, s.cs, s.oop,
                      s.dm, s.de, s.total, s.attended);
    }

    fclose(fp);
    fclose(tmp);
    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    printf(found ? "Deleted.\n" : "Roll not found.\n");
}

void adminMenu() {
    int ch;
    do {
        printf("\n=== ADMIN MENU ===\n");
        printf("1. Add Student\n2. Display Students\n3. Show Marks\n4. Show Attendance\n5. Delete Student\n6. Logout\n");

        scanf("%d", &ch);
        clearBuffer();

        switch (ch) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: showMarks(); break;
            case 4: showAttendance(); break;
            case 5: deleteStudent(); break;
            case 6:
                printf("Successfully logged out.\n");
                return;
            default: printf("Invalid.\n");
        }
    } while (1);
}

void staffMenu() {
    int ch;
    do {
        printf("\n=== STAFF MENU ===\n");
        printf("1. Add Student\n2. Display Students\n3. Show Marks\n4. Show Attendance\n5. Logout\n");

        scanf("%d", &ch);
        clearBuffer();

        switch (ch) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: showMarks(); break;
            case 4: showAttendance(); break;
            case 5:
                printf("Successfully logged out.\n");
                return;
            default: printf("Invalid.\n");
        }
    } while (1);
}

void studentMenu() {
    int ch;
    do {
        printf("\n=== STUDENT MENU ===\n");
        printf("1. Show My Marks\n2. Show My Attendance\n3. Logout\n");

        scanf("%d", &ch);
        clearBuffer();

        switch (ch) {
            case 1: showMarks(); break;
            case 2: showAttendance(); break;
            case 3:
                printf("Successfully logged out.\n");
                return;
            default: printf("Invalid.\n");
        }
    } while (1);
}

int main() {
    int choice;

    printf("\n1. Login\n2. Forgot Password\nChoice: ");
    scanf("%d", &choice);
    clearBuffer();

    if (choice == 2) {
        forgotPassword();
        return 0;
    }

    if (!login()) {
        printf("Invalid Login.\n");
        return 0;
    }

    printf("\nLogged in as: %s\n", currentRole);

    if (strcmp(currentRole, "admin") == 0)
        adminMenu();
    else if (strcmp(currentRole, "staff") == 0)
        staffMenu();
    else
        studentMenu();

    return 0;
}
