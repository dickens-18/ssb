#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PASSWORD_LENGTH 20
#define MAX_COURSES 5
#define FILENAME "students.dat"

/* Student structure to hold all student data */
typedef struct {
    char name[MAX_NAME_LENGTH];
    char gender;
    char email[MAX_EMAIL_LENGTH];
    char courses[MAX_COURSES][MAX_NAME_LENGTH];
    float test_scores[MAX_COURSES];
    float assignment_scores[MAX_COURSES];
    float exam_scores[MAX_COURSES];
    float averages[MAX_COURSES];
    int course_count;
} Student;

/* System structure to manage all data */
typedef struct {
    Student students[MAX_STUDENTS];
    int student_count;
    char lecturer_name[MAX_NAME_LENGTH];
    char lecturer_password[MAX_PASSWORD_LENGTH];
} System;

/* Function prototypes */
void initializeSystem(System *system);
void welcomePage();
void signUpPage(System *system);
void lecturerPage(System *system);
void studentPage(System *system, int student_index);
void exitPage();
void addStudent(System *system);
void removeStudent(System *system);
void enterMarks(System *system);
void calculateAverages(System *system);
void generateReport(System *system);
void viewAllStudents(System *system);
void saveToFile(System *system);
void loadFromFile(System *system);
void clearInputBuffer();
int authenticateLecturer(System *system);
void waitForEnter();

int main() {
    System system;


    /* Initialize system and load existing data */
    initializeSystem(&system);
    loadFromFile(&system);

    /* Main program flow */
    welcomePage();
    signUpPage(&system);

    /* Save data before exiting */
    saveToFile(&system);
    exitPage();

    return 0;
}

/* Initialize system with default values */
void initializeSystem(System *system) {
    system->student_count = 0;
    strcpy(system->lecturer_name, "admin");
    strcpy(system->lecturer_password, "admin123");

    /* Initialize all student data */
    for (int i = 0; i < MAX_STUDENTS; i++) {
        strcpy(system->students[i].name, "");
        strcpy(system->students[i].email, "");
        system->students[i].gender = '\0';
        system->students[i].course_count = 0;

        for (int j = 0; j < MAX_COURSES; j++) {
            strcpy(system->students[i].courses[j], "");
            system->students[i].test_scores[j] = 0.0;
            system->students[i].assignment_scores[j] = 0.0;
            system->students[i].exam_scores[j] = 0.0;
            system->students[i].averages[j] = 0.0;
        }
    }
}

/* Wait for Enter key press - SIMPLE AND RELIABLE */
void waitForEnter() {
    printf("Press ENTER to continue...");
    fflush(stdout);  /* Ensure the message is displayed */
    getchar();       /* Wait for Enter key */
}

/* Clear input buffer */
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Display welcome page - FIXED */
void welcomePage() {
    printf("\n");
    printf("=============================================\n");
    printf("           STUDENT SCORE BOARD\n");
    printf("=============================================\n");
    printf("You are welcome! Please sign in to proceed.\n");
    printf("Thank you!\n");
    printf("=============================================\n");
    waitForEnter();  /* This will now work properly */
}

/* Sign up/Login page */
void signUpPage(System *system) {
    int choice;
    char student_name[MAX_NAME_LENGTH];

    while (1) {
        printf("\n");
        printf("=============================================\n");
        printf("           STUDENT SCORE BOARD\n");
        printf("=============================================\n");
        printf("Sign Up Options:\n");
        printf("1. LECTURER\n");
        printf("2. STUDENT\n");
        printf("3. EXIT\n");
        printf("=============================================\n");
        printf("Enter your choice (1-3): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                if (authenticateLecturer(system)) {
                    lecturerPage(system);
                    return;
                }
                break;
            case 2:
                printf("\nEnter your name: ");
                fgets(student_name, MAX_NAME_LENGTH, stdin);
                student_name[strcspn(student_name, "\n")] = 0;

                /* Check if student exists */
                int found = 0;
                for (int i = 0; i < system->student_count; i++) {
                    if (strcasecmp(system->students[i].name, student_name) == 0) {
                        studentPage(system, i);
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("Student not found in the system!\n");
                    printf("Please contact your lecturer to add you to the system.\n");
                    waitForEnter();
                }
                break;
            case 3:
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

/* Authenticate lecturer */
int authenticateLecturer(System *system) {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    printf("\nLecturer Login\n");
    printf("Name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0;

    if (strcmp(name, system->lecturer_name) == 0 &&
        strcmp(password, system->lecturer_password) == 0) {
        printf("Login successful!\n");
        return 1;
    } else {
        printf("Invalid credentials!\n");
        waitForEnter();
        return 0;
    }
}

/* Lecturer main page */
void lecturerPage(System *system) {
    int choice;

    while (1) {
        printf("\n");
        printf("=============================================\n");
        printf("               BSE STUDENTS\n");
        printf("=============================================\n");
        printf("1. Add Student\n");
        printf("2. Remove Student\n");
        printf("3. Enter/Edit Marks\n");
        printf("4. View All Students\n");
        printf("5. Generate Student Report\n");
        printf("6. Calculate Averages\n");
        printf("7. Save Data\n");
        printf("8. Logout\n");
        printf("=============================================\n");
        printf("Enter your choice (1-8): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addStudent(system);
                break;
            case 2:
                removeStudent(system);
                break;
            case 3:
                enterMarks(system);
                break;
            case 4:
                viewAllStudents(system);
                break;
            case 5:
                generateReport(system);
                break;
            case 6:
                calculateAverages(system);
                printf("Averages calculated successfully!\n");
                break;
            case 7:
                saveToFile(system);
                printf("Data saved successfully!\n");
                break;
            case 8:
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }

        waitForEnter();
    }
}

/* Student page */
void studentPage(System *system, int student_index) {
    Student *student = &system->students[student_index];

    printf("\n");
    printf("=============================================\n");
    printf("               BSE STUDENT\n");
    printf("=============================================\n");
    printf("Student Name: %s\n", student->name);
    printf("Gender: %c\n", student->gender);
    printf("Email: %s\n", student->email);
    printf("=============================================\n");
    printf("              ACADEMIC REPORT\n");
    printf("=============================================\n");

    if (student->course_count == 0) {
        printf("No courses or marks available.\n");
    } else {
        printf("%-20s %-8s %-8s %-8s %-8s\n",
               "COURSE", "TEST", "ASSIGN", "EXAM", "AVG");
        printf("------------------------------------------------------------\n");

        for (int i = 0; i < student->course_count; i++) {
            printf("%-20s %-8.1f %-8.1f %-8.1f %-8.1f\n",
                   student->courses[i],
                   student->test_scores[i],
                   student->assignment_scores[i],
                   student->exam_scores[i],
                   student->averages[i]);
        }
    }

    printf("\nNOTE: You have no rights to change/alter/edit any information.\n");
    waitForEnter();
}

/* Add new student to system */
void addStudent(System *system) {
    if (system->student_count >= MAX_STUDENTS) {
        printf("Maximum student capacity reached! Cannot add more students.\n");
        return;
    }

    Student *new_student = &system->students[system->student_count];

    printf("\nAdd New Student\n");
    printf("================\n");

    printf("Enter student name: ");
    fgets(new_student->name, MAX_NAME_LENGTH, stdin);
    new_student->name[strcspn(new_student->name, "\n")] = 0;

    printf("Enter gender (M/F): ");
    scanf("%c", &new_student->gender);
    clearInputBuffer();

    printf("Enter email: ");
    fgets(new_student->email, MAX_EMAIL_LENGTH, stdin);
    new_student->email[strcspn(new_student->email, "\n")] = 0;

    printf("Enter number of courses (max %d): ", MAX_COURSES);
    scanf("%d", &new_student->course_count);
    clearInputBuffer();

    if (new_student->course_count > MAX_COURSES) {
        new_student->course_count = MAX_COURSES;
        printf("Number of courses limited to %d.\n", MAX_COURSES);
    }

    for (int i = 0; i < new_student->course_count; i++) {
        printf("Enter course %d name: ", i + 1);
        fgets(new_student->courses[i], MAX_NAME_LENGTH, stdin);
        new_student->courses[i][strcspn(new_student->courses[i], "\n")] = 0;

        /* Initialize all scores to 0 */
        new_student->test_scores[i] = 0.0;
        new_student->assignment_scores[i] = 0.0;
        new_student->exam_scores[i] = 0.0;
        new_student->averages[i] = 0.0;
    }

    system->student_count++;
    printf("Student added successfully! Total students: %d\n", system->student_count);
}

/* Remove student from system */
void removeStudent(System *system) {
    if (system->student_count == 0) {
        printf("No students in the system!\n");
        return;
    }

    char name[MAX_NAME_LENGTH];
    printf("\nRemove Student\n");
    printf("===============\n");
    printf("Enter student name to remove: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    int found_index = -1;
    for (int i = 0; i < system->student_count; i++) {
        if (strcasecmp(system->students[i].name, name) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("Student not found!\n");
        return;
    }

    /* Confirm deletion */
    printf("Are you sure you want to remove %s? (y/n): ", system->students[found_index].name);
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    /* Shift all students after the removed one */
    for (int i = found_index; i < system->student_count - 1; i++) {
        system->students[i] = system->students[i + 1];
    }

    system->student_count--;
    printf("Student removed successfully! Remaining students: %d\n", system->student_count);
}

/* Enter or edit student marks */
void enterMarks(System *system) {
    if (system->student_count == 0) {
        printf("No students in the system!\n");
        return;
    }

    char name[MAX_NAME_LENGTH];
    printf("\nEnter/Edit Marks\n");
    printf("=================\n");
    printf("Enter student name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    int found_index = -1;
    for (int i = 0; i < system->student_count; i++) {
        if (strcasecmp(system->students[i].name, name) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("Student not found!\n");
        return;
    }

    Student *student = &system->students[found_index];

    printf("\nEntering marks for: %s\n", student->name);
    printf("Available courses:\n");
    for (int i = 0; i < student->course_count; i++) {
        printf("%d. %s\n", i + 1, student->courses[i]);
    }

    if (student->course_count == 0) {
        printf("No courses available for this student.\n");
        return;
    }

    int course_choice;
    printf("Select course (1-%d): ", student->course_count);
    scanf("%d", &course_choice);
    clearInputBuffer();

    if (course_choice < 1 || course_choice > student->course_count) {
        printf("Invalid course selection!\n");
        return;
    }

    int course_index = course_choice - 1;

    printf("Enter test score for %s: ", student->courses[course_index]);
    scanf("%f", &student->test_scores[course_index]);
    clearInputBuffer();

    printf("Enter assignment score for %s: ", student->courses[course_index]);
    scanf("%f", &student->assignment_scores[course_index]);
    clearInputBuffer();

    printf("Enter exam score for %s: ", student->courses[course_index]);
    scanf("%f", &student->exam_scores[course_index]);
    clearInputBuffer();

    /* Calculate average (40% test, 20% assignment, 40% exam) */
    student->averages[course_index] = (student->test_scores[course_index] * 0.4f) +
                                     (student->assignment_scores[course_index] * 0.2f) +
                                     (student->exam_scores[course_index] * 0.4f);

    printf("Marks entered successfully!\n");
    printf("Average calculated: %.1f\n", student->averages[course_index]);
}

/* Calculate averages for all students */
void calculateAverages(System *system) {
    for (int i = 0; i < system->student_count; i++) {
        Student *student = &system->students[i];
        for (int j = 0; j < student->course_count; j++) {
            student->averages[j] = (student->test_scores[j] * 0.4f) +
                                  (student->assignment_scores[j] * 0.2f) +
                                  (student->exam_scores[j] * 0.4f);
        }
    }
}

/* Generate detailed report for a student */
void generateReport(System *system) {
    if (system->student_count == 0) {
        printf("No students in the system!\n");
        return;
    }

    char name[MAX_NAME_LENGTH];
    printf("\nGenerate Student Report\n");
    printf("=======================\n");
    printf("Enter student name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    int found_index = -1;
    for (int i = 0; i < system->student_count; i++) {
        if (strcasecmp(system->students[i].name, name) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("Student not found!\n");
        return;
    }

    Student *student = &system->students[found_index];

    printf("\n");
    printf("=============================================\n");
    printf("           DETAILED ACADEMIC REPORT\n");
    printf("=============================================\n");
    printf("Student: %s\n", student->name);
    printf("Gender: %c\n", student->gender);
    printf("Email: %s\n", student->email);
    printf("=============================================\n");

    if (student->course_count == 0) {
        printf("No courses registered.\n");
    } else {
        printf("%-20s %-6s %-6s %-6s %-6s\n",
               "COURSE", "TEST", "ASSIGN", "EXAM", "AVG");
        printf("--------------------------------------------------\n");

        float overall_avg = 0.0;
        for (int i = 0; i < student->course_count; i++) {
            printf("%-20s %-6.1f %-6.1f %-6.1f %-6.1f\n",
                   student->courses[i],
                   student->test_scores[i],
                   student->assignment_scores[i],
                   student->exam_scores[i],
                   student->averages[i]);
            overall_avg += student->averages[i];
        }

        if (student->course_count > 0) {
            overall_avg /= student->course_count;
            printf("--------------------------------------------------\n");
            printf("OVERALL AVERAGE: %.1f\n", overall_avg);

            /* Grade classification */
            printf("PERFORMANCE: ");
            if (overall_avg >= 80) printf("EXCELLENT\n");
            else if (overall_avg >= 70) printf("VERY GOOD\n");
            else if (overall_avg >= 60) printf("GOOD\n");
            else if (overall_avg >= 50) printf("AVERAGE\n");
            else printf("NEEDS IMPROVEMENT\n");
        }
    }
}

/* View all students in the system */
void viewAllStudents(System *system) {
    if (system->student_count == 0) {
        printf("No students in the system!\n");
        return;
    }

    printf("\n");
    printf("=============================================\n");
    printf("             ALL STUDENTS DATABASE\n");
    printf("=============================================\n");
    printf("%-20s %-6s %-30s %-8s\n", "NAME", "GENDER", "EMAIL", "COURSES");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < system->student_count; i++) {
        Student *student = &system->students[i];
        printf("%-20s %-6c %-30s %-8d\n",
               student->name,
               student->gender,
               student->email,
               student->course_count);
    }
    printf("Total students: %d\n", system->student_count);
}

/* Save system data to file */
void saveToFile(System *system) {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Error: Cannot open file for writing!\n");
        return;
    }

    /* Write system data */
    fwrite(system, sizeof(System), 1, file);

    fclose(file);
}

/* Load system data from file */
void loadFromFile(System *system) {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        printf("No previous data found. Starting with new system.\n");
        return;
    }

    /* Read system data */
    size_t items_read = fread(system, sizeof(System), 1, file);

    fclose(file);

    if (items_read == 1) {
        printf("Previous data loaded successfully! Students: %d\n", system->student_count);
    } else {
        printf("Error reading previous data. Starting with new system.\n");
        system->student_count = 0;
    }
}

/* Display exit page */
void exitPage() {
    printf("\n");
    printf("=============================================\n");
    printf("           STUDENT SCORE BOARD\n");
    printf("=============================================\n");
    printf("Thank you for visiting us. Please come back again!\n");
    printf("=============================================\n");
}
