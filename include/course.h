#ifndef COURSE_H
#include <stdbool.h>
#define COURSE_H


#define COURSECODE_LEN 12
#define TITLE_LEN 64
#define NAME_LEN 32
#define BUILDING_LEN 32
#define MIN_CREDITS   1
#define MAX_CREDITS   6
#define MIN_CAPACITY  10
#define MAX_CAPACITY  350

typedef struct {
    char first[NAME_LEN];
    char last[NAME_LEN];
}Name;

typedef struct {
    char building[BUILDING_LEN];
    int room;
} Location;

typedef enum{
    SCHOOL_SITE, SCHOOL_SPIA, SCHOOL_SB, 
    SCHOOL_LAW, SCHOOL_COUNT
} School;
typedef enum{
    SEM_FALL, SEM_SPRING, SEM_SUMMER, SEM_COUNT
} Semester;

typedef struct{
    int id;
    char coursecode[COURSECODE_LEN];
    char title[TITLE_LEN];
    Name instructor;
    Location location;
    School school;
    Semester semester;

    int capacity;
    int credits;
} Course;

bool course_set_id(Course *c, const char *text);
bool course_set_coursecode(Course *c, const char *text);
bool course_set_title(Course *c, const char *text);
bool course_set_first(Course *c, const char *text);
bool course_set_last(Course *c, const char *text);
bool course_set_building(Course *c, const char *text);
bool course_set_room(Course *c, const char *text);
bool course_set_school(Course *c, const char *text);
bool course_set_semester(Course *c, const char *text);
bool course_set_credits(Course *c, const char *text);
bool course_set_capacity(Course *c, const char *text);

#endif