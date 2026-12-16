#include "course.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

const char *SCHOOL_NAMES[SCHOOL_COUNT] = {"SITE", "SPIA", "SB", "LAW"};
const char *SEMESTER_NAMES[SEM_COUNT] = {"Fall", "Spring", "Summer"};

bool parse_int(const char *text, int min, int max, int *out)
{
    char *end;
    long value;

    if (!isdigit((unsigned char)text[0]))
        return false;
    value = strtol(text, &end, 10);
    if (*end != '\0' || value < min || value > max){
        return false;
    }
    *out = (int)value;
    return true;
}
int compare_text(const char *a, const char *b)
{
    while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}
int find_name(const char *text, const char *const *names, int count)
{
    for (int i = 0; i < count; i++)
        if (compare_text(text, names[i]) == 0)
            return i;
    return -1;
}
// Not empty, fits into the array, no spaces at the ends, no '|'
bool is_valid_text(const char *text, size_t size)
{
    size_t length = strlen(text);

    if (length == 0 || length >= size)
        return false;
    if (text[0] == ' ' || text[length - 1] == ' ')
        return false;
    for (size_t i = 0; i < length; i++)
        if (text[i] == '|')
            return false;
    return true;
}

/* Letters, space, '-' only */
bool is_valid_name(const char *text)
{
    if (!is_valid_text(text, NAME_LEN))
        return false;
    for (size_t i = 0; text[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalpha(ch) && ch != ' ')
            return false;
    }
    return true;
}

// Letters, digits, '-' and space only
bool is_valid_coursecode(const char *text)
{   if (!is_valid_text(text, COURSECODE_LEN))
        return false;
    for (size_t i = 0; text[i] != '\0'; i++){
         unsigned char ch = (unsigned char)text[i];
        if (!isalpha(ch) && !isdigit(ch) && ch != '-' && ch != ' '){
            return false;
        }
}return true;
}
bool course_set_id(Course *c, const char *text){
    return parse_int(text, 1, 999999, &c->id);
}

bool course_set_coursecode(Course *c, const char *text)
{
    if (!is_valid_coursecode(text)){
        return false;
    }
    strcpy(c->coursecode, text);
    return true;
}
bool course_set_first(Course *c, const char *text){
    if(!is_valid_name(text)){
        return false;
    }
    strcpy(c->instructor.first, text);
    return true;
}
bool course_set_room(Course *c, const char *text){
    return parse_int(text, 1, 9999, &c->location.room);
}
bool course_set_school(Course *c, const char *text){
    int index = find_name(text, SCHOOL_NAMES, SCHOOL_COUNT);

    if (index < 0)
        return false;
    c->school = (School)index;
    return true;
}
bool course_set_last(Course *c, const char *text){
    if(!is_valid_name(text)){
        return false;
    }
    strcpy(c->instructor.last, text);
    return true;
}
bool course_set_title(Course *c, const char *text){
    if(!is_valid_text(text,TITLE_LEN)){
        return false;
    }
    strcpy(c->title, text);
    return true;
}
bool course_set_building(Course *c, const char *text){
    if(!is_valid_text(text,BUILDING_LEN)){
        return false;
    }
    strcpy(c->location.building, text);
    return true;
}
bool course_set_semester(Course *c, const char *text){
    int index = find_name(text, SEMESTER_NAMES, SEM_COUNT);
    if (index < 0)
        return false;
    c->semester = (Semester)index;
    return true;
}
bool course_set_credits(Course *c, const char *text){
    return parse_int(text, MIN_CREDITS, MAX_CREDITS, &c->credits);
}
bool course_set_capacity(Course *c, const char *text){
    return parse_int(text, MIN_CAPACITY, MAX_CAPACITY, &c->capacity);
}
