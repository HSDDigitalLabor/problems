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

/* Die folgenden Funktionen müssen implementiert werden: */
void add_task(struct list_head *head,
              int id,
              const char *name,
              int priority);
void print_tasks(struct list_head *head);
void prioritize_task(struct list_head *head);
void remove_task(struct list_head *head, int id);
int is_empty(struct list_head *head);
