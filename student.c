#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Student {
    int id;
    char name[50];
    char dept[30];
    float marks[5];
    float total;
    float average;
} *s;

int count = 0;
int capacity = 0;

void printGrade(float avg) {
    if (avg >= 80)
        printf("A+");
    else if (avg >= 75)
        printf("A");
    else if (avg >= 70)
        printf("A-");
    else if (avg >= 65)
        printf("B+");
    else if (avg >= 60)
        printf("B");
    else if (avg >= 55)
        printf("B-");
    else if (avg >= 50)
        printf("C+");
    else if (avg >= 45)
        printf("C");
    else if (avg >= 40)
        printf("D");
    else
        printf("F");
}

int findById(int id) {
    int i;

    for (i = 0; i < count; i++) {
        if (s[i].id == id) {
            return i;
        }
    }
    return -1;
}

void inputMarks(int i) {
    int j;
    float m;
    float sum = 0;

    for (j = 0; j < 5; j++) {
        printf("Enter marks of subject %d: ", j + 1);
        scanf("%f", &m);
        while (m < 0 || m > 100) {
            printf("Marks must be between 0 and 100. Enter again: ");
            scanf("%f", &m);
        }
        s[i].marks[j] = m;
        sum = sum + m;
    }

    s[i].total = sum;
    s[i].average = sum / 5;
}

void addStudent() {
    int id;

    if (count == capacity) {
        printf("No space left!\n");
        return;
    }

    printf("Enter ID: ");
    scanf("%d", &id);

    if (id <= 0) {
        printf("ID must be positive.\n");
        return;
    }
    if (findById(id) != -1) {
        printf("This ID already exists.\n");
        return;
    }

    s[count].id = id;
    printf("Enter name: ");
    scanf("%s", s[count].name);
    printf("Enter department: ");
    scanf("%s", s[count].dept);
    inputMarks(count);

    printf("Student added. Total = %.2f, Average = %.2f, Grade = ", s[count].total, s[count].average);
    printGrade(s[count].average);
    printf("\n");

    count++;
}

void showOne(int i) {
    int j;

    printf("%d\t%s\t%s\t", s[i].id, s[i].name, s[i].dept);
    for (j = 0; j < 5; j++) {
        printf("%.1f\t", s[i].marks[j]);
    }
    printf("%.2f\t%.2f\t", s[i].total, s[i].average);
    printGrade(s[i].average);
    printf("\n");
}

void showHeading() {
    printf("\nID\tName\tDept\tS1\tS2\tS3\tS4\tS5\tTotal\tAverage\tGrade\n");
}

void displayAll() {
    int i;

    if (count == 0) {
        printf("No record found.\n");
        return;
    }

    showHeading();
    for (i = 0; i < count; i++) {
        showOne(i);
    }
}

void searchStudent() {
    int id, i;

    printf("Enter ID to search: ");
    scanf("%d", &id);
    i = findById(id);

    if (i == -1) {
        printf("Student not found.\n");
        return;
    }

    showHeading();
    showOne(i);
}

void updateMarks() {
    int id, i;

    printf("Enter ID to update: ");
    scanf("%d", &id);
    i = findById(id);

    if (i == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Enter new marks for %s\n", s[i].name);
    inputMarks(i);

    printf("Marks updated. Total = %.2f, Average = %.2f, Grade = ", s[i].total, s[i].average);
    printGrade(s[i].average);
    printf("\n");
}

void deleteStudent() {
    int id, i, k;
    char ch;

    printf("Enter ID to delete: ");
    scanf("%d", &id);
    i = findById(id);

    if (i == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Delete %s? (y/n): ", s[i].name);
    scanf(" %c", &ch);

    if (ch != 'y') {
        printf("Delete cancelled.\n");
        return;
    }

    for (k = i; k < count - 1; k++) {
        s[k] = s[k + 1];
    }
    count--;

    printf("Record deleted.\n");
}

void sortByAverage() {
    int i, j;
    struct Student temp;

    if (count == 0) {
        printf("No record found.\n");
        return;
    }

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (s[j].average < s[j + 1].average) {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    printf("Sorted by average (highest first).\n");
    displayAll();
}

void showMatrix() {
    int i, j;
    float m[capacity][5];
    float sum, highest;

    if (count == 0) {
        printf("No record found.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        for (j = 0; j < 5; j++) {
            m[i][j] = s[i].marks[j];
        }
    }

    printf("\nID\tS1\tS2\tS3\tS4\tS5\n");
    for (i = 0; i < count; i++) {
        printf("%d\t", s[i].id);
        for (j = 0; j < 5; j++) {
            printf("%.1f\t", m[i][j]);
        }
        printf("\n");
    }

    printf("\nSubject\tAverage\tHighest\n");
    for (j = 0; j < 5; j++) {
        sum = 0;
        highest = m[0][j];
        for (i = 0; i < count; i++) {
            sum = sum + m[i][j];
            if (m[i][j] > highest) {
                highest = m[i][j];
            }
        }
        printf("S%d\t%.2f\t%.1f\n", j + 1, sum / count, highest);
    }
}

void showStatistics() {
    int i, pass = 0, fail = 0, top = 0;
    float sum = 0;

    if (count == 0) {
        printf("No record found.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        sum = sum + s[i].average;
    }

    for (i = 0; i < count; i++) {
        if (s[i].average >= 40)
            pass++;
        else
            fail++;
    }

    for (i = 0; i < count; i++) {
        if (s[i].average > s[top].average)
            top = i;
    }

    printf("\n--- Class Statistics ---\n");
    printf("Total students: %d\n", count);
    printf("Class average: %.2f\n", sum / count);
    printf("Passed: %d\n", pass);
    printf("Failed: %d\n", fail);
    printf("Topper: %s (ID %d), Average %.2f, Grade ", s[top].name, s[top].id, s[top].average);
    printGrade(s[top].average);
    printf("\n");
}

void reportCard() {
    int id, i, j;

    printf("Enter ID for report card: ");
    scanf("%d", &id);
    i = findById(id);

    if (i == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\n------ REPORT CARD ------\n");
    printf("ID: %d\n", s[i].id);
    printf("Name: %s\n", s[i].name);
    printf("Department: %s\n", s[i].dept);
    for (j = 0; j < 5; j++) {
        printf("Subject %d: %.1f\n", j + 1, s[i].marks[j]);
    }
    printf("Total: %.2f\n", s[i].total);
    printf("Average: %.2f\n", s[i].average);
    printf("Grade: ");
    printGrade(s[i].average);
    printf("\n");

    if (s[i].average >= 40)
        printf("Result: PASS\n");
    else
        printf("Result: FAIL\n");
    printf("-------------------------\n");
}

void saveToFile() {
    int i, j;
    char fileName[100];
    FILE *fp;

    printf("Enter file name (example: students.txt): ");
    scanf("%s", fileName);

    fp = fopen(fileName, "w");
    if (fp == NULL) {
        printf("Cannot open %s\n", fileName);
        return;
    }

    fprintf(fp, "%d\n", count);
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s", s[i].id, s[i].name, s[i].dept);
        for (j = 0; j < 5; j++) {
            fprintf(fp, " %f", s[i].marks[j]);
        }
        fprintf(fp, " %f %f\n", s[i].total, s[i].average);
    }

    fclose(fp);
    printf("%d records saved to %s\n", count, fileName);
}

void loadFromFile() {
    int i, j, n;
    char fileName[100];
    FILE *fp;

    printf("Enter file name (example: students.txt): ");
    scanf("%s", fileName);

    fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("File %s not found.\n", fileName);
        return;
    }

    fscanf(fp, "%d", &n);
    if (n < 0 || n > capacity) {
        printf("File is not correct.\n");
        fclose(fp);
        return;
    }

    for (i = 0; i < n; i++) {
        fscanf(fp, "%d %s %s", &s[i].id, s[i].name, s[i].dept);
        for (j = 0; j < 5; j++) {
            fscanf(fp, "%f", &s[i].marks[j]);
        }
        fscanf(fp, "%f %f", &s[i].total, &s[i].average);
    }

    count = n;
    fclose(fp);
    printf("%d records loaded from %s\n", count, fileName);
}

int main() {
    int choice;
    int n;

    printf("Enter number of students: ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("Number of students must be positive.\n");
        return 0;
    }
    capacity = n;

    s = malloc(n * sizeof(struct Student));
    if (s == NULL) {
        printf("Not enough memory!\n");
        return 0;
    }

    do {
        printf("\n===== Student Result Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Display All\n");
        printf("3. Search by ID\n");
        printf("4. Update Marks\n");
        printf("5. Delete Student\n");
        printf("6. Sort by Average\n");
        printf("7. Subject-wise Marks\n");
        printf("8. Class Statistics\n");
        printf("9. Report Card\n");
        printf("10. Save to File\n");
        printf("11. Load from File\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAll();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateMarks();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                sortByAverage();
                break;
            case 7:
                showMatrix();
                break;
            case 8:
                showStatistics();
                break;
            case 9:
                reportCard();
                break;
            case 10:
                saveToFile();
                break;
            case 11:
                loadFromFile();
                break;
            case 12:
                printf("Goodbye!\n");
                break;
            default:
                printf("Wrong choice. Enter 1 to 12.\n");
        }
    } while (choice != 12);

    free(s);
    return 0;
}
