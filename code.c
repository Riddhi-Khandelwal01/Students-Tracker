#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include<windows.h>
// Structure to store student details
struct Student
{
 int rollNo;
 // Unique roll number for each student
 char name[50];
 // Student name
 char password[20];
 // Student password for login
};
// Function declarations
void mainMenu();
void teacherLogin();
void teacherMenu();
void studentLogin();
void studentMenu(struct Student s);
void addStudent();
void updateStudent();
void markAttendance();
void viewAttendanceSummary();
void searchStudent();
void generateAttendanceReport();
void viewStudentAttendance(struct Student s);
// Function to clear console screen depending on OS
void clearScreen()
{
#ifdef _WIN32
 system("cls");
#else
 system("clear");
#endif
}
// Main function – program starts here
int main()
{
 mainMenu();
 // Display main menu first
 return 0;
}
// MAIN MENU – select Teacher / Student / Exit
void mainMenu()
{
 int choice;
 while (1)
 {
 clearScreen();
 printf("\n=====================================\n");
 printf(" STUDENT ATTENDANCE TRACKER \n");
 printf("=====================================\n");
 printf("1. Teacher Login\n");
 printf("2. Student Login\n");
 printf("3. Exit\n");
 printf("Enter your choice: ");
 scanf("%d", &choice);
 // Menu navigation
 switch (choice)
 {
 case 1: teacherLogin(); break;
 // Teacher login page
 case 2: studentLogin(); break;
 // Student login page
 case 3:
 printf("\nThank you for using Attendance Tracker!\n");
 exit(0);
 // End program
 default:
 printf("\nInvalid choice! Try again.\n");
 }
 }
}
// TEACHER LOGIN – fixed username and password
void teacherLogin()
 {
 char user[20], pass[20];
 printf("\n------ TEACHER LOGIN ------\n");
 printf("Enter Username: ");
 scanf("%s", user);
 printf("Enter Password: ");
 scanf("%s", pass);
 // Verify credentials
 if (strcmp(user, "teacher") == 0 && strcmp(pass, "1234") == 0)
 {
 printf("\nLogin Successful!\n");
 teacherMenu();
 // Open teacher panel
 }
 else
 {
 printf("\nWrong Username or Password!\n");
 }
}
// TEACHER MENU – all teacher functionalities
void teacherMenu()
 {
 int ch;
 while (1)
 {
 clearScreen();
 printf("\n------ TEACHER MENU ------\n");
 printf("1. Add Student\n");
 printf("2. Mark Attendance\n");
 printf("3. View Attendance Summary\n");
 printf("4. Search Student\n");
 printf("5. Update Student Record\n");
 printf("6. Generate Attendance Report\n");
 printf("7. Logout\n");
 printf("Enter your choice: ");
 scanf("%d", &ch);
 // Menu operations
 switch (ch)
 {
 case 1: addStudent(); break;
 case 2: markAttendance(); break;
 case 3: viewAttendanceSummary(); break;
 case 4: searchStudent(); break;
 case 5: updateStudent(); break;
 case 6: generateAttendanceReport(); break;
 case 7:
 printf("Logging out... \n");
 mainMenu();
 // Return to main menu
 break;
 default:
 printf("\nInvalid choice!\n");
 }
 printf("\nPress Enter to continue...");
 getchar(); getchar();
 // Pause
 }
}
// STUDENT LOGIN
void studentLogin()
{
 FILE *fp;
 struct Student s, current;
 int roll, found = 0;
 char pass[20];
 printf("\n------ STUDENT LOGIN ------\n");
 printf("Enter Roll Number: ");
 scanf("%d", &roll);
 printf("Enter Password: ");
 scanf("%s", pass);
 // Open student file
 fp = fopen("students.txt", "r");
 if (fp == NULL)
 {
 printf("\nNo student data found! Contact teacher.\n");
 return;
 }
 // Verify student credentials
 while (fscanf(fp, "%d %s %s", &s.rollNo, s.name, s.password) != EOF)
 {
 if (s.rollNo == roll && strcmp(s.password, pass) == 0)
 {
 found = 1;
 current = s;
 // Store logged-in student details
 break;
 }
 }
 fclose(fp);
 if (found)
 {
 printf("\nLogin Successful! Welcome %s\n", current.name);
 studentMenu(current);
 // Open student panel
 }
 else
 {
 printf("\nInvalid Roll Number or Password!\n");
 }
}
// STUDENT MENU
void studentMenu(struct Student s)
{
 int ch;
 while (1)
 {
 clearScreen();
 printf("\n------ STUDENT MENU ------\n");
 printf("Welcome, %s (Roll No: %d)\n", s.name, s.rollNo);
 printf("1. View Attendance Record\n");
 printf("2. View Total Present/Absent\n");
 printf("3. View Attendance Percentage\n");
 printf("4. Logout\n");
 printf("Enter your choice: ");
 scanf("%d", &ch);
 // All 3 options call same function but student reads diƯerent detail
 switch (ch)
 {
 case 1:
 case 2:
 case 3:
 viewStudentAttendance(s);
 break;
 case 4: return;
 // Logout
 default:
 printf("\nInvalid choice!\n");
 }
 printf("\nPress Enter to continue...");
 getchar(); getchar();
 }
}
// ADD NEW STUDENT
void addStudent()
 {
 FILE *fp;
 struct Student s;
 fp = fopen("students.txt", "a");
 if (fp == NULL) {
 printf("\nError opening file!\n");
 return;
 }
 printf("\n------ ADD STUDENT ------\n");
 printf("Enter Roll Number: ");
 scanf("%d", &s.rollNo);
 printf("Enter Name: ");
 scanf("%s", s.name);
 printf("Set Password: ");
 scanf("%s", s.password);
 // Save student record
 fprintf(fp, "%d %s %s\n", s.rollNo, s.name, s.password);
 fclose(fp);
 printf("\nStudent added successfully!\n");
}
// MARK ATTENDANCE FOR EACH STUDENT
void markAttendance()
{
 FILE *fs, *fa;
 struct Student s;
 char status;
 char date[20];
 // Get current date
 time_t t = time(NULL);
 struct tm *tm_info = localtime(&t);
 strftime(date, 20, "%d-%m-%Y", tm_info);
 fs = fopen("students.txt", "r");
 // Read student list
 fa = fopen("attendance.txt", "a");
 // Append attendance
 if (fs == NULL || fa == NULL) {
 printf("\nError opening file!\n");
 return;
 }
 printf("\n------ MARK ATTENDANCE ------\n");
 printf("Date: %s\n", date);
 // Mark P/A for each student
 while (fscanf(fs, "%d %s %s", &s.rollNo, s.name, s.password) != EOF) {
 printf("Roll No: %d | Name: %s | (P/A): ", s.rollNo, s.name);
 scanf(" %c", &status);
 fprintf(fa, "%d %s %c %s\n", s.rollNo, s.name, status, date);
 }
 fclose(fs);
 fclose(fa);
 printf("\nAttendance marked successfully!\n");
}
// TEACHER – VIEW ATTENDANCE SUMMARY FOR A GIVEN DATE
void viewAttendanceSummary() {
 FILE *fp;
 struct Student s;
 char status, date[20], inputDate[20];
 int present = 0, absent = 0, found = 0;
 printf("\nEnter date (DD-MM-YYYY): ");
 scanf("%s", inputDate);
 fp = fopen("attendance.txt", "r");
 if (fp == NULL) {
 printf("\nNo attendance records!\n");
 return;
 }
 // Count P / A
 while (fscanf(fp, "%d %s %c %s", &s.rollNo, s.name, &status, date) != EOF) {
 if (strcmp(date, inputDate) == 0) {
 found = 1;
 if (status == 'P' || status == 'p')
 present++;
 else
 absent++;
 }
 }
 fclose(fp);
 // Display summary
 if (found) {
 printf("\nDate: %s\n", inputDate);
 printf("Total Present: %d\n", present);
 printf("Total Absent : %d\n", absent);
 }
 else {
 printf("\nNo records found for this date.\n");
 }
}
// SEARCH STUDENT & SHOW ATTENDANCE DETAILS
void searchStudent() {
 FILE *fs, *fa;
 struct Student s;
 int roll, found = 0;
 char status, date[20];
 int total = 0, present = 0;
 printf("\nEnter Roll Number to Search: ");
 scanf("%d", &roll);
 fs = fopen("students.txt", "r");
 if (fs == NULL) {
 printf("\nNo student records found!\n");
 return;
 }
 // Search student
 while (fscanf(fs, "%d %s %s", &s.rollNo, s.name, s.password) != EOF) {
 if (s.rollNo == roll) {
 found = 1;
 break;
 }
 }
 fclose(fs);
 if (!found) {
 printf("\nNo student found!\n");
 return;
 }
 printf("\nStudent Found: %s (Roll No: %d)\n", s.name, s.rollNo);
 fa = fopen("attendance.txt", "r");
 if (fa == NULL) {
 printf("\nNo attendance data yet!\n");
 return;
 }
 // Count attendance
 while (fscanf(fa, "%d %s %c %s", &s.rollNo, s.name, &status, date) != EOF) {
 if (s.rollNo == roll) {
 total++;
 if (status == 'P' || status == 'p')
 present++;
 }
 }
 fclose(fa);
 // Display summary
 if (total == 0)
 printf("No attendance data found!\n");
 else {
 float percent = ((float)present / total) * 100;
 printf("Total Classes: %d\n", total);
 printf("Days Present: %d\n", present);
 printf("Attendance %%: %.2f%%\n", percent);
 }
}
// UPDATE STUDENT DETAILS
void updateStudent()
{
 FILE *fp, *temp;
 struct Student s;
 int roll, found = 0;
 fp = fopen("students.txt", "r");
 temp = fopen("temp.txt", "w");
 if (fp == NULL || temp == NULL)
 {
 printf("\nError opening file!\n");
 return;
 }
 printf("\n------ UPDATE STUDENT ------\n");
 printf("Enter Roll Number to Update: ");
 scanf("%d", &roll);
 // Copy data to temp with new changes
 while (fscanf(fp, "%d %s %s", &s.rollNo, s.name, s.password) != EOF)
 {
 if (s.rollNo == roll)
 {
 found = 1;
 printf("Enter New Name: ");
 scanf("%s", s.name);
 printf("Enter New Password: ");
 scanf("%s", s.password);
 }
 fprintf(temp, "%d %s %s\n", s.rollNo, s.name, s.password);
 }
 fclose(fp);
 fclose(temp);
 // Replace old file
 remove("students.txt");
 rename("temp.txt", "students.txt");
 if (found)
 {
 printf("\nRecord updated successfully!\n");
 }
 else
 {
 printf("\nNo record found!\n");
 }
}
// GENERATE FULL REPORT FOR ALL STUDENTS
void generateAttendanceReport()
{
 FILE *fs, *fa;
 struct Student students[100];
 int total[100] = {0}, present[100] = {0};
 int count = 0, roll, i;
 char name[50], pass[20], status, date[20];
 // Load student list
 fs = fopen("students.txt", "r");
 if (fs == NULL)
 {
 printf("\nNo student data found!\n");
 return;
 }
 while (fscanf(fs, "%d %s %s", &students[count].rollNo, students[count].name,
students[count].password) != EOF)
 {
 count++;
 }
 fclose(fs);
 // Read attendance file
 fa = fopen("attendance.txt", "r");
 if (fa == NULL)
 {
 printf("\nNo attendance records yet!\n");
 return;
 }
 // Count P/A for every student
 while (fscanf(fa, "%d %s %c %s", &roll, name, &status, date) != EOF)
 {
 for (i = 0; i < count; i++)
 {
 if (students[i].rollNo == roll)
 {
 total[i]++;
 if (status == 'P' || status == 'p')
 present[i]++;
 }
 }
 }
 fclose(fa);
 printf("\n------ ATTENDANCE REPORT ------\n");
 printf("%-10s %-15s %-15s %-15s\n", "RollNo", "Name", "P/T", "Percentage");
 printf("-----------------------------------------------\n");
 // Display final report
 for (i = 0; i < count; i++)
 {
 if (total[i] > 0)
 {
 float per = ((float)present[i] / total[i]) * 100;
 printf("%-10d %-15s %d/%d %-14.2f%%\n", students[i].rollNo, students[i].name,
present[i], total[i], per);
 }
 else
 {
 printf("%-10d %-15s No Data\n", students[i].rollNo, students[i].name);
 }
 }
}
// STUDENT – VIEW OWN ATTENDANCE
void viewStudentAttendance(struct Student s)
 {
 FILE *fp;
 char status, date[20];
 int roll, total = 0, present = 0;
 fp = fopen("attendance.txt", "r");
 if (fp == NULL) {
 printf("\nNo attendance data found!\n");
 return;
 }
 // Count present/absent for the student
 while (fscanf(fp, "%d %s %c %s", &roll, s.name, &status, date) != EOF)
 {
 if (roll == s.rollNo)
 {
 total++;
 if (status == 'P' || status == 'p')
 {
 present++;
 }
 }
 }
 fclose(fp);
 if (total == 0)
 {
 printf("\nNo attendance marked yet!\n");
 }
 else
 {
 float per = ((float)present / total) * 100;
 printf("\n------ YOUR ATTENDANCE ------\n");
 printf("Total Classes : %d\n", total);
 printf("Days Present : %d\n", present);
 printf("Days Absent : %d\n", total - present);
 printf("Percentage : %.2f%%\n", per);
 }
} 