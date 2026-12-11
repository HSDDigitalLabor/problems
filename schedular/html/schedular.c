#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linux_list.h"

struct task {
    int id;
    char name[50];
    int priority;
    struct list_head list;
};

static void set_task_name(char name[50], const char *source)
{
    if (source != NULL) {
        strncpy(name, source, 49);
        name[49] = '\0';
    } else {
        name[0] = '\0';
    }
}

/* Die folgenden Funktionen sind zu implementieren: */
void add_task(struct list_head *head,
              int id,
              const char *name,
              int priority);
void print_tasks(struct list_head *head);
void prioritize_task(struct list_head *head);
void remove_task(struct list_head *head, int id);
int is_empty(struct list_head *head);
