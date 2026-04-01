

//Header Files
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Structures
struct Student
{
   char universityID[10];
   char firstName[50];
   char lastName[50];
   int numGrades[3];
   float **assignmentGrades;
   float *assignmentAverages;
   float courseGrade; 
};

//Defined Variables
#define MAX 100

//Global Variables
int count;
struct Student Students[MAX];
float *weightVector;

//Prototype Functions
void addStudent(struct Student *Student); //This function will add a new student
int searchByID(char*); //This function will look up a student's information
void safeStudentData(struct Student *Student, int count); //This will actually save the data for the program to use
int loadStudentData(struct Student *Student); //This function will obtain the saved data
void programMenu(void); //This program handles the menu options
void studentGradeManagement(struct Student*); //Actual logic of student management
float calculateStudentGrades(struct Student *s, float *weights); //This function calculates the final student grades

//Written Functions
void addStudent(struct Student *Students)
{
    printf("Enter University ID: ");
    scanf("%10s", Students[count].universityID);
    printf("Enter First and Last Name: \n");
    printf("First Name: ");
    scanf("%s", Students[count].firstName);
    printf("Last Name: ");
    scanf("%s", Students[count].lastName);
    count++;
}

int searchByID(char *universityID)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(Students[i].universityID, universityID) == 0) {
        printf("Found: %s %s, Grade: %.2f\n",
        Students[i].firstName,
        Students[i].lastName,
        Students[i].courseGrade);
        return i;
        }
    }
    printf("Student not found.\n");
    return -1;
}

void safeStudentData(struct Student *Students, int count)
{
    FILE *fp = fopen("studentData.txt", "w");
    if(fp == NULL) {
        printf("Error: Could not create file\n");
        return;
    }

    fprintf(fp, "%d\n", count);

    for(int i = 0; i < count; i++) {
        // Save Basic Info
        fprintf(fp, "%s %s %s %.2f\n", 
            Students[i].universityID,
            Students[i].firstName,
            Students[i].lastName,
            Students[i].courseGrade);

        // Save the 3 categories
        for(int cat = 0; cat < 3; cat++) {
            int num = Students[i].numGrades[cat]; 
            fprintf(fp, "%d ", num); 

            // Save each individual grade
            for(int g = 0; g < num; g++) {
                if(Students[i].assignmentGrades != NULL && Students[i].assignmentGrades[cat] != NULL) {
                    fprintf(fp, "%.2f ", Students[i].assignmentGrades[cat][g]);
                } else {
                    fprintf(fp, "0.00 "); // Safety fallback
                }
            }
            fprintf(fp, "\n");
        }
    }
    fclose(fp);
    printf("Data saved successfully.\n");
}

int loadStudentData(struct Student *Students)
{
    FILE *fp = fopen("studentData.txt", "r");
    if(fp == NULL) return 0;

    int totalStudents;
    if(fscanf(fp, "%d", &totalStudents) != 1) {
        fclose(fp);
        return 0;
    }

    for(int i = 0; i < totalStudents; i++) {
        fscanf(fp, "%s %s %s %f", 
            Students[i].universityID, Students[i].firstName, 
            Students[i].lastName, &Students[i].courseGrade);

        Students[i].assignmentGrades = malloc(3 * sizeof(float *));
        Students[i].assignmentAverages = malloc(3 * sizeof(float)); // FIXED: Added this

        for(int cat = 0; cat < 3; cat++) {
            int num;
            fscanf(fp, "%d", &num);
            Students[i].numGrades[cat] = num; 
            Students[i].assignmentAverages[cat] = 0.0; // Initializing

            if(num == 0) {
                Students[i].assignmentGrades[cat] = NULL;
            } else {
                Students[i].assignmentGrades[cat] = malloc(num * sizeof(float));
                for(int g = 0; g < num; g++) {
                    fscanf(fp, "%f", &Students[i].assignmentGrades[cat][g]);
                }
            }
        }
    }
    fclose(fp);
    return totalStudents;
}

void menu(void)
{       
        int option; //This variable will let the user choose their options
        
        printf("What would you like to do? \n");
        printf("Add a student to the records [0]\n");
        printf("Check a student's record [1]\n");
        printf("Manage a student's grades [2]");
        scanf("%d", &option);

        switch(option)
        {
            case 0:
            {
                if(count < MAX)
                    addStudent(Students);
                else
                    printf("No more students can be added.\n");    
                 break;
            }
            case 1:
            {
                char studentID[10];

                printf("What is the student's ID number?");
                scanf("%s", studentID);

                searchByID(studentID);
                break;
            }
            case 2:
            {
                studentGradeManagement(Students);
            }
            default:
            {
                printf("Invalid option\n");
                break;
            }
        }

}

float calculateStudentGrades(struct Student *s, float *weights)
{
    float finalCourseGrade = 0.0;

    // Safety check for weights
    if (weights == NULL) return 0.0;

    for(int cat = 0; cat < 3; cat++)
    {
        if(s->numGrades[cat] > 0 && s->assignmentGrades[cat] != NULL)
        {
            float categorySum = 0;
            for(int g = 0; g < s->numGrades[cat]; g++)
            {
                categorySum += s->assignmentGrades[cat][g];
            }
            
            float avg = categorySum / s->numGrades[cat];
            
            // Store the average in the student's record
            if (s->assignmentAverages != NULL) {
                s->assignmentAverages[cat] = avg;
            }
            
            finalCourseGrade += (avg * weights[cat]);
        }
    }
    return finalCourseGrade;
}

void studentGradeManagement(struct Student *Students)
{
    char studentID[10];
    int assignmentType;
    int studentLocation;

    printf("Which student are you gonna work on? (Insert Student ID): ");
    scanf("%9s", studentID);

    studentLocation = searchByID(studentID);
    if(studentLocation == -1) return;

    printf("What will you add? [1].Homework [2].Labs [3].Tests: ");
    scanf("%d", &assignmentType);
    assignmentType--; 

    // Initialize Cabinet and Averages if NULL
    if(Students[studentLocation].assignmentGrades == NULL) {
        Students[studentLocation].assignmentGrades = malloc(3 * sizeof(float *));
        Students[studentLocation].assignmentAverages = malloc(3 * sizeof(float));
        for(int i = 0; i < 3; i++) {
            Students[studentLocation].assignmentGrades[i] = NULL;
            Students[studentLocation].numGrades[i] = 0;
            Students[studentLocation].assignmentAverages[i] = 0.0;
        }
    }

    if (assignmentType >= 0 && assignmentType <= 2) {
        int number;
        float grade;

        printf("Enter the assignment number (e.g., 5 for HW #5): ");
        scanf("%d", &number);
        printf("Enter the grade: ");
        scanf("%f", &grade);

        // Manage Memory
        if(Students[studentLocation].assignmentGrades[assignmentType] == NULL) {
            Students[studentLocation].assignmentGrades[assignmentType] = malloc(number * sizeof(float));
            // Initialize new slots to 0.0 if you want to be safe
            for(int j=0; j<number; j++) Students[studentLocation].assignmentGrades[assignmentType][j] = 0;
        } else if (number > Students[studentLocation].numGrades[assignmentType]) {
            Students[studentLocation].assignmentGrades[assignmentType] = realloc(
                Students[studentLocation].assignmentGrades[assignmentType], 
                number * sizeof(float)
            );
        }

        // Update count and store grade
        if (number > Students[studentLocation].numGrades[assignmentType]) {
            Students[studentLocation].numGrades[assignmentType] = number;
        }
        Students[studentLocation].assignmentGrades[assignmentType][number - 1] = grade;

        // Recalculate everything live
        Students[studentLocation].courseGrade = calculateStudentGrades(&Students[studentLocation], weightVector);
        
        printf("Grade updated! New Average: %.2f\n", Students[studentLocation].courseGrade);
    } 
    else
    {
        printf("Invalid selection.\n");
    }   
}

int main(void)
{
    // Initialize Weight Vector (e.g., HW 20%, Labs 30%, Tests 50%)
    weightVector = malloc(3 * sizeof(float));
    weightVector[0] = 0.20; 
    weightVector[1] = 0.30; 
    weightVector[2] = 0.50;

    for(int k = 0; k < MAX; k++)
    {
        Students[k].assignmentGrades = NULL;
    }

    count = loadStudentData(Students);

    int running = 1; //This variable will keep the program running

    printf("Welcome to the Student Record Management System\n");

    while(running != 0)
    {
        menu();
        printf("Anything else I can do for you today? (0. No, 1. Yes)\n");
        scanf("%d", &running);
    }

    safeStudentData(Students, count);

    printf("Thank you for using the Student Record Management System\n");
    printf("Goodbye!\n");

    return 0;
}