#include <stdio.h>
#include <string.h>
#include "course.h"

int main(void){
    char *school_names[SCHOOL_COUNT] = {"SITE", "SPIA", "SB", "LAW"};
    char *semester_names[SEM_COUNT] = {"Fall", "Spring", "Summer"};

    Course c = {0};

    c.id = 1;
    strcpy(c.coursecode, "SITE1101");
    strcpy(c.title, "Principles of Information Systems");
    strcpy(c.instructor.first, "Ismayil");
    strcpy(c.instructor.last, "Shahaliyev");
    strcpy(c.location.building,  "B");

    c.location.room = 202;
    c.school = SCHOOL_SITE;
    c.semester = SEM_FALL;
    c.credits = 6;
    c.capacity = 250;
    
    printf("ID:     %d\n", c.id);
    printf("Course Code:       %s\n", c.coursecode);
    printf("Title:      %s\n", c.title);
    printf("Instructor: %s %s\n", c.instructor.first, c.instructor.last);
    printf("Location:   %s %d\n", c.location.building, c.location.room);
    printf("School: %s\n", school_names[c.school]);
    printf("Semester:   %s\n", semester_names[c.semester]);
    printf("Credits:    %d\n", c.credits);
    printf("Capacity:   %d\n", c.capacity);

}