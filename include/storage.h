#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include "course.h"

typedef struct {
    Course *items;
    size_t count;
} CourseList;


void list_init(CourseList *list);
void list_free(CourseList *list);
Course *list_find_by_id(const CourseList *list, int id);
bool list_add(CourseList *list, const Course *course);
bool list_remove(CourseList *list, int id);
#endif
