#include <stdio.h>
#include <string.h>
#include "course.h"

void check(const char *label, bool actual, bool expected)
{
    printf("%-32s %s\n", label, actual == expected ? "PASS" : "FAIL");
}
int main(void){
    char *school_names[SCHOOL_COUNT] = {"SITE", "SPIA", "SB", "LAW"};
    char *semester_names[SEM_COUNT] = {"Fall", "Spring", "Summer"};

    Course c = {0};
    
    check("credits \"6\"",          course_set_credits(&c, "6"),        true);
    check("credits \"abc\"",        course_set_credits(&c, "abc"),      false);
    check("credits \"12abc\"",      course_set_credits(&c, "12abc"),    false);
    check("credits \"-3\"",         course_set_credits(&c, "7"),       false);
    check("credits \"31\" (too big)", course_set_credits(&c, "-1"),     false);
    check("credits empty",          course_set_credits(&c, ""),         false);

     check("first \"Ismayil\"",      course_set_first(&c, "Ismayil"),    true);
    check("first \"R2D2\"",         course_set_first(&c, "R2D2"),       false);
    check("first has |",            course_set_first(&c, "A|B"),        false);
    check("first with spaces at end", course_set_first(&c, "Ali "),      false);
    
    check("coursecode \"SITE1101\"", course_set_coursecode(&c, "SITE1101"), true);
    check("coursecode \"SITE_1\"",  course_set_coursecode(&c, "SITE_1"),    false);
    check("coursecode too long",    course_set_coursecode(&c, "ABCDEFGHIJKL"), false);
    
    check("school \"site\"",        course_set_school(&c, "site"),      true);
    check("school \"MEDICINE\"",    course_set_school(&c, "MEDICINE"),  false);
    
    check("semester \"Winter\"",  course_set_semester(&c, "Winter"),  false);
check("credits \"0\"",        course_set_credits(&c, "0"),        false);
check("coursecode \"S!TE1\"", course_set_coursecode(&c, "S!TE1"), false);
check("semester sets semester", course_set_semester(&c, "Spring") && c.semester == SEM_SPRING, true);
    // c.id = 1;
    // strcpy(c.coursecode, "SITE1101");
    // strcpy(c.title, "Principles of Information Systems");
    // strcpy(c.instructor.first, "Ismayil");
    // strcpy(c.instructor.last, "Shahaliyev");
    // strcpy(c.location.building,  "B");

    // c.location.room = 202;
    // c.school = SCHOOL_SITE;
    // c.semester = SEM_FALL;
    // c.credits = 6;
    // c.capacity = 250;
    
    // printf("ID:     %d\n", c.id);
    // printf("Course Code:       %s\n", c.coursecode);
    // printf("Title:      %s\n", c.title);
    // printf("Instructor: %s %s\n", c.instructor.first, c.instructor.last);
    // printf("Location:   %s %d\n", c.location.building, c.location.room);
    // printf("School: %s\n", school_names[c.school]);
    // printf("Semester:   %s\n", semester_names[c.semester]);
    // printf("Credits:    %d\n", c.credits);
    // printf("Capacity:   %d\n", c.capacity);

}