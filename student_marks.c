/* Student Marks Analysis System using Arrays - 26GE005 */
#include <stdio.h>
#define MAX_STUDENTS 50
#define SUBJECTS 5
#define PASS_MARK 40

void clearInput(void) { int ch; while ((ch = getchar()) != '\n' && ch != EOF) {} }
int readInt(const char *prompt, int min, int max) {
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= min && value <= max) {
            clearInput(); return value;
        }
        printf("Invalid input. Enter a number from %d to %d.\n", min, max);
        clearInput();
    }
}
void enterMarks(int marks[MAX_STUDENTS][SUBJECTS], int *count) {
    int i, j;
    *count = readInt("Number of students (1-50): ", 1, MAX_STUDENTS);
    for (i = 0; i < *count; i++) {
        printf("\nStudent %d:\n", i + 1);
        for (j = 0; j < SUBJECTS; j++) {
            char prompt[60];
            snprintf(prompt, sizeof(prompt), "  Subject %d mark (0-100): ", j + 1);
            marks[i][j] = readInt(prompt, 0, 100);
        }
    }
    puts("Marks recorded successfully.");
}
int totalMarks(const int row[SUBJECTS]) {
    int j, sum = 0;
    for (j = 0; j < SUBJECTS; j++) sum += row[j];
    return sum;
}
int hasPassed(const int row[SUBJECTS]) {
    int j;
    for (j = 0; j < SUBJECTS; j++) if (row[j] < PASS_MARK) return 0;
    return 1;
}
void displayReport(int marks[MAX_STUDENTS][SUBJECTS], int count) {
    int i, j;
    if (count == 0) { puts("No marks entered. Select option 1 first."); return; }
    puts("\nStudent   S1   S2   S3   S4   S5   Total  Average  Result");
    puts("----------------------------------------------------------");
    for (i = 0; i < count; i++) {
        printf("%-8d", i + 1);
        for (j = 0; j < SUBJECTS; j++) printf("%5d", marks[i][j]);
        printf("%7d%9.2f  %s\n", totalMarks(marks[i]),
               totalMarks(marks[i]) / (double)SUBJECTS,
               hasPassed(marks[i]) ? "PASS" : "FAIL");
    }
}
void showSummary(int marks[MAX_STUDENTS][SUBJECTS], int count) {
    int i, j, top = 0, passed = 0, sum = 0;
    if (count == 0) { puts("No marks entered. Select option 1 first."); return; }
    for (i = 0; i < count; i++) {
        int total = totalMarks(marks[i]);
        sum += total;
        if (total > totalMarks(marks[top])) top = i;
        if (hasPassed(marks[i])) passed++;
    }
    printf("\nClass average: %.2f / 100\n", sum / (double)(count * SUBJECTS));
    printf("Top student: Student %d (%d / %d)\n", top + 1,
           totalMarks(marks[top]), SUBJECTS * 100);
    printf("Passed: %d | Failed: %d\n", passed, count - passed);
    for (j = 0; j < SUBJECTS; j++) {
        int subjectSum = 0;
        for (i = 0; i < count; i++) subjectSum += marks[i][j];
        printf("Subject %d average: %.2f\n", j + 1, subjectSum / (double)count);
    }
}
int main(void) {
    int marks[MAX_STUDENTS][SUBJECTS] = {{0}}, count = 0, choice;
    do {
        puts("\n=== STUDENT MARKS ANALYSIS SYSTEM ===");
        puts("1. Enter / replace marks");
        puts("2. Display student report");
        puts("3. Class summary");
        puts("4. Exit");
        choice = readInt("Enter choice (1-4): ", 1, 4);
        switch (choice) {
            case 1: enterMarks(marks, &count); break;
            case 2: displayReport(marks, count); break;
            case 3: showSummary(marks, count); break;
            case 4: puts("Goodbye!"); break;
        }
    } while (choice != 4);
    return 0;
}
