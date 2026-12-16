#include "storage.h"

#include <stdlib.h>
#include <string.h>

void list_init(CourseList *list){
    list-> items = NULL;
    list->count = 0;
}
void list_free(CourseList *list){
    free(list->items);
    list_init(list);
}
Course *list_find_by_id(const CourseList *list, int id)
{
    for (size_t i = 0; i < list->count; i++)
        if (list->items[i].id == id){
            return &list->items[i];
        }
    return NULL;
}
bool list_add(CourseList *list, const Course *course){
    Course *bigger;

    if(list_find_by_id(list, course->id) != NULL){
        return false;
    }
    bigger = malloc((list->count + 1) * sizeof(*bigger));
    if(bigger == NULL){
        return false;
    }
    for(size_t i = 0; i < list->count; i++){
        bigger[i] = list->items[i];
    }
    bigger[list->count] = *course;

    free(list->items);
    list->items = bigger;
    list->count++;
    return true;

}
bool list_remove(CourseList *list, int id){
    Course *course = list_find_by_id(list, id);
    size_t position;

    if (course == NULL){
        return false;
    }
    position = (size_t)(course - list->items);

    for(size_t i = position; i + 1 < list->count; i++){
        list->items[i] = list->items[i+1];
    }
    list->count--;
    return true;
}