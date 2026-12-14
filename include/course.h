#define COURSE_H

#define CODE_LEN 12
#define TITLE_LEN 64
#define NAME_LEN 32
#define BUILDING_LEN 32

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
    char coursecode[CODE_LEN];
    char title[TITLE_LEN];
    Name instructor;
    Location location;
    School school;
    Semester semester;

    int capacity;
    int credits;
} Course;