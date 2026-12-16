#include <assert.h>
#include <stdio.h>
#include "linux_list.h"


struct item {
    int value;
    struct list_head link; /* Embedded list node */
};

static void print_items(const struct list_head *head)
{
    const struct list_head *node;
    list_for_each(node, head) {
        const struct item *item = list_entry(node, const struct item, link);
        printf("%d ", item->value);
    }
    putchar('\n');
}

int main(void)
{
    LIST_HEAD(items); /* Initialize an empty list */
    struct item a = { .value = 10 };
    struct item b = { .value = 20 };
    struct item c = { .value = 30 };
    struct item *item, *next;

    /* Append three elements: 10 -> 20 -> 30 */
    list_add_tail(&a.link, &items);
    list_add_tail(&b.link, &items);
    list_add_tail(&c.link, &items);
    printf("Initial: ");
    print_items(&items);

    /* Typed iteration */
    int sum = 0;
    list_for_each_entry(item, &items, link) {
        sum += item->value;
    }
    assert(sum == 60);

    /* Move the last element to the front: 30 -> 10 -> 20 */
    list_move(&c.link, &items);
    printf("Moved:   ");
    print_items(&items);

    /* Remove the element with value 20 safely while iterating. */
    list_for_each_entry_safe(item, next, &items, link) {
        if (item->value == 20) {
            list_del_init(&item->link);
        }
    }
    printf("Removed: ");
    print_items(&items);
    assert(list_first_entry(&items, struct item, link) == &c);
    assert(list_last_entry(&items, struct item, link) == &a);

    /* Unlink the remaining stack-allocated items. */
    list_del_init(&a.link);
    list_del_init(&c.link);
    assert(list_empty(&items));
    puts("List is empty.");
    return 0;
}
