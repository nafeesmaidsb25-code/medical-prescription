#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define DBFILE "prescriptions.dat"
#define MAX 100

struct Prescription {
    int id;
    char name[50];
    char dob[10];
    int age;
    char gender[10];
    char date[20];
    char medicine[500];
    char doctor[50];
    char notes[100];
};

struct Prescription list[MAX];
int count = 0;
int nextID = 1;

// ---------------- VALIDATION FUNCTIONS ----------------

// Allow only alphabets and spaces
int isValidName(char name[]) {
    for (int i = 0; name[i] != '\0'; i++) {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z') ||
               name[i] == ' '))
            return 0;
    }
    return 1;
}

// Allow only numbers and '-' in DOB
int isValidDOB(char dob[]) {
    for (int i = 0; dob[i] != '\0'; i++) {
        if (!((dob[i] >= '0' && dob[i] <= '9') || dob[i] == '-'))
            return 0;
    }
    return 1;
}

// Validate Gender (Male/Female/Other)
int isValidGender(char gender[]) {
    char temp[20];
    strcpy(temp, gender);

    for (int i = 0; temp[i]; i++)
        temp[i] = tolower(temp[i]);

    return (
        strcmp(temp, "male") == 0 ||
        strcmp(temp, "female") == 0 ||
        strcmp(temp, "other") == 0 ||
        strcmp(temp, "m") == 0 ||
        strcmp(temp, "f") == 0 ||
        strcmp(temp, "o") == 0
    );
}

// Validate Age Limit (1 - 110)
int isValidAge(int age) {
    return (age >= 1 && age <= 110);
}

// ------------ CALCULATE AGE FROM DOB ------------
int calculateAge(char dob[]) {
    int d, m, y;
    sscanf(dob, "%d-%d-%d", &d, &m, &y);

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    int age = tm.tm_year + 1900 - y;

    if ((tm.tm_mon + 1 < m) || ((tm.tm_mon + 1 == m) && (tm.tm_mday < d))) {
        age--;
    }

    return age;
}

// ------------ GET TODAY DATE (AUTO) ----------
void getTodayDate(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    sprintf(buffer, "%02d-%02d-%04d",
            tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);
}

// ----------------- SAVE DATA -----------------
void saveToFile() {
    FILE *fp = fopen(DBFILE, "wb");
    if (!fp) return;
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(&nextID, sizeof(int), 1, fp);
    fwrite(list, sizeof(struct Prescription), count, fp);
    fclose(fp);
}

// ----------------- LOAD DATA -----------------
void loadFromFile() {
    FILE *fp = fopen(DBFILE, "rb");
    if (!fp) return;
    fread(&count, sizeof(int), 1, fp);
    fread(&nextID, sizeof(int), 1, fp);
    fread(list, sizeof(struct Prescription), count, fp);
    fclose(fp);
}

// --------- DATE DIFFERENCE IN MONTHS ---------
int dateDifferenceMonths(char oldDate[], char newDate[]) {
    int d1, m1, y1;
    int d2, m2, y2;

    sscanf(oldDate, "%d-%d-%d", &d1, &m1, &y1);
    sscanf(newDate, "%d-%d-%d", &d2, &m2, &y2);

    int months = (y2 - y1) * 12 + (m2 - m1);
    if (d2 < d1) months--;
    return months;
}

// ----------------- ADD PRESCRIPTION -----------------
void addPrescription() {

    struct Prescription p;
    p.id = nextID++;

    printf("\nPatient ID: %d\n", p.id);

    // AUTO DATE
    getTodayDate(p.date);
    printf("Date (Auto): %s\n", p.date);

    // NAME VALIDATION
    while (1) {
        printf("Enter Patient Name: ");
        scanf(" %[^\n]", p.name);
        if (isValidName(p.name)) break;
        else printf("? Invalid! Name must contain alphabets only.\n");
    }

    // DOB VALIDATION + AGE LIMIT
    while (1) {
        printf("Enter Date of Birth (DD-MM-YYYY): ");
        scanf(" %[^\n]", p.dob);

        if (!isValidDOB(p.dob)) {
            printf("? Invalid! Use only numbers and '-' Example: 12-05-2000\n");
            continue;
        }

        p.age = calculateAge(p.dob);

        if (!isValidAge(p.age)) {
            printf("? Age must be between 1 and 110. Calculated Age = %d\n", p.age);
            continue;
        }

        printf("Patient Age: %d\n", p.age);
        break;
    }

    // GENDER VALIDATION
    while (1) {
        printf("Enter Gender (Male/Female/Other): ");
        scanf(" %[^\n]", p.gender);

        if (isValidGender(p.gender))
            break;

        printf("? Invalid! Gender must be Male, Female, or Other.\n");
    }

    printf("Enter Medicine: ");
    scanf(" %[^\n]", p.medicine);

    printf("Enter Doctor Name: ");
    scanf(" %[^\n]", p.doctor);

    printf("Enter Notes: ");
    scanf(" %[^\n]", p.notes);

    list[count++] = p;
    saveToFile();

    printf("\n? Prescription Added Successfully!\n");
}

// ----------------- VIEW BY ID -----------------
void viewByID() {
    int id;
    char today[20];

    printf("Enter ID: ");
    scanf("%d", &id);

    getTodayDate(today);

    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nDate: %s\nMedicine: %s\nDoctor: %s\nNotes: %s\n",
                   list[i].id, list[i].name, list[i].age, list[i].gender,
                   list[i].date, list[i].medicine, list[i].doctor, list[i].notes);

            int diff = dateDifferenceMonths(list[i].date, today);

            printf("STATUS: %s\n", (diff >= 3 ? "EXPIRED" : "VALID"));
            return;
        }
    }
    printf("Record Not Found.\n");
}

// ----------------- VIEW BY DATE -----------------
void viewByDate() {
    char searchDate[20];
    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%s", searchDate);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].date, searchDate) == 0) {
            printf("\nID: %d | Name: %s | Medicine: %s | Doctor: %s\n",
                   list[i].id, list[i].name, list[i].medicine, list[i].doctor);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo Records Found.\n");
}

// ----------------- VIEW ALL -----------------
void viewAll() {
    if (count == 0) {
        printf("No Data.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nDate: %s\nMedicine: %s\nDoctor: %s\nNotes: %s\n",
               list[i].id, list[i].name, list[i].age, list[i].gender,
               list[i].date, list[i].medicine, list[i].doctor, list[i].notes);
    }
}

// ----------------- SAVE CSV -----------------
void saveCSV() {
    FILE *fp = fopen("prescriptions.csv", "w");
    if (!fp) return;

    fprintf(fp, "ID,Name,Age,Gender,Date,Medicine,Doctor,Notes\n");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%d,%s,%s,%s,%s,%s\n",
                list[i].id, list[i].name, list[i].age, list[i].gender,
                list[i].date, list[i].medicine, list[i].doctor, list[i].notes);
    }

    fclose(fp);
    printf("CSV Saved.\n");
}

// ----------------- MAIN -----------------
int main() {
    loadFromFile();
    int choice;

    while (1) {
        printf("\n--- Prescription Management System ---\n");
        printf("1. Add Prescription\n");
        printf("2. View By ID\n");
        printf("3. View By Date\n");
        printf("4. View All\n");
        printf("5. Save CSV\n");
        printf("6. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPrescription(); break;
            case 2: viewByID(); break;
            case 3: viewByDate(); break;
            case 4: viewAll(); break;
            case 5: saveCSV(); break;
            case 6: saveToFile(); exit(0);
            default: printf("Invalid!\n");
        }
    }
    return 0;
}

