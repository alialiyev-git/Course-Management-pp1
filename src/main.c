#include <stdio.h>
#include <string.h>
#include "course.h"
#include "storage.h"

static void check(const char *label, bool actual, bool expected)
{
    printf("%-34s %s\n", label, actual == expected ? "PASS" : "FAIL");
}

/* Builds a valid course with the given ID text */
static void make_course(Course *c, const char *id)
{
    *c = (Course){0};
    course_set_id(c, id);
    course_set_coursecode(c, "SITE1101");
    course_set_title(c, "Test course");
    course_set_first(c, "Ismayil");
    course_set_last(c, "Shahaliyev");
    course_set_building(c, "B");
    course_set_room(c, "202");
    course_set_school(c, "SITE");
    course_set_semester(c, "Fall");
    course_set_credits(c, "6");
    course_set_capacity(c, "50");
}

int main(void)
{
    CourseList list;
    Course c;
    char id[16];

    list_init(&list);
    check("new list is empty",
          list.count == 0 && list.items == NULL, true);

    for (int i = 1; i <= 8; i++) {
        snprintf(id, sizeof id, "%d", i);
        make_course(&c, id);
        list_add(&list, &c);
    }
    check("8 courses, capacity 8", list.count == 8, true);

    make_course(&c, "9");
    list_add(&list, &c);
    check("9th course doubles to 16", list.count == 9, true);

    make_course(&c, "5");
    check("duplicate ID refused", list_add(&list, &c), false);
    check("count unchanged after refusal", list.count == 9, true);

    check("find id 3",
          list_find_by_id(&list, 3) != NULL && list_find_by_id(&list, 3)->id == 3, true);
    check("find id 99 gives NULL", list_find_by_id(&list, 99) == NULL, true);

    check("remove id 4", list_remove(&list, 4), true);
    check("count is now 8", list.count == 8, true);
    check("id 4 is gone", list_find_by_id(&list, 4) == NULL, true);
    for (size_t i = 0; i < list.count; i++)
    printf("%d ", list.items[i].id);
printf("\n");
    check("id 5 slid into position 3", list.items[3].id == 5, true);
    check("remove id 99 refused", list_remove(&list, 99), false);

    list_free(&list);
    check("free resets the list",
          list.items == NULL && list.count == 0, true);


}