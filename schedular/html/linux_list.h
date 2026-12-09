/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Standalone userspace adaptation of the Linux intrusive linked-list API.
 * Inspired by Linux include/linux/list.h and include/linux/types.h.
 * Copyright (c) Linux kernel contributors for the original API/design.
 *
 * Requires C11 (or GNU C99 for __typeof__). No Linux kernel headers needed.
 * This is a compatibility subset, not a verbatim copy of upstream list.h.
 * Not thread-safe; callers provide synchronization if necessary.
 */
#ifndef STANDALONE_LINUX_LIST_H
#define STANDALONE_LINUX_LIST_H

#include <stddef.h>

#ifndef container_of
#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))
#endif

struct list_head {
    struct list_head *next, *prev;
};

#define LIST_HEAD_INIT(name) { &(name), &(name) }
#define LIST_HEAD(name) struct list_head name = LIST_HEAD_INIT(name)

static inline void INIT_LIST_HEAD(struct list_head *list)
{
    list->next = list;
    list->prev = list;
}

static inline void __list_add(struct list_head *entry,
                              struct list_head *prev,
                              struct list_head *next)
{
    next->prev = entry;
    entry->next = next;
    entry->prev = prev;
    prev->next = entry;
}

static inline void list_add(struct list_head *entry, struct list_head *head)
{
    __list_add(entry, head, head->next);
}

static inline void list_add_tail(struct list_head *entry, struct list_head *head)
{
    __list_add(entry, head->prev, head);
}

static inline void __list_del(struct list_head *prev, struct list_head *next)
{
    next->prev = prev;
    prev->next = next;
}

static inline void list_del(struct list_head *entry)
{
    __list_del(entry->prev, entry->next);
    entry->next = NULL;
    entry->prev = NULL;
}

static inline void list_del_init(struct list_head *entry)
{
    __list_del(entry->prev, entry->next);
    INIT_LIST_HEAD(entry);
}

static inline void list_replace(struct list_head *old, struct list_head *entry)
{
    entry->next = old->next;
    entry->next->prev = entry;
    entry->prev = old->prev;
    entry->prev->next = entry;
}

static inline void list_replace_init(struct list_head *old, struct list_head *entry)
{
    list_replace(old, entry);
    INIT_LIST_HEAD(old);
}

static inline void list_swap(struct list_head *a, struct list_head *b)
{
    struct list_head *ap = a->prev;
    struct list_head *an = a->next;
    struct list_head *bp = b->prev;
    struct list_head *bn = b->next;
    if (a == b) return;
    if (an == b) {
        __list_del(ap, bn);
        __list_add(b, ap, a);
        __list_add(a, b, bn);
    } else if (bn == a) {
        __list_del(bp, an);
        __list_add(a, bp, b);
        __list_add(b, a, an);
    } else {
        __list_del(ap, an);
        __list_del(bp, bn);
        __list_add(a, bp, bn);
        __list_add(b, ap, an);
    }
}

static inline void list_move(struct list_head *entry, struct list_head *head)
{
    __list_del(entry->prev, entry->next);
    list_add(entry, head);
}

static inline void list_move_tail(struct list_head *entry, struct list_head *head)
{
    __list_del(entry->prev, entry->next);
    list_add_tail(entry, head);
}

static inline int list_is_first(const struct list_head *entry,
                                const struct list_head *head)
{
    return entry->prev == head;
}

static inline int list_is_last(const struct list_head *entry,
                               const struct list_head *head)
{
    return entry->next == head;
}

static inline int list_empty(const struct list_head *head)
{
    return head->next == head;
}

static inline int list_empty_careful(const struct list_head *head)
{
    return head->next == head && head->prev == head;
}

static inline int list_is_singular(const struct list_head *head)
{
    return !list_empty(head) && head->next == head->prev;
}

static inline void list_rotate_left(struct list_head *head)
{
    if (!list_empty(head)) list_move_tail(head->next, head);
}

static inline void list_rotate_to_front(struct list_head *entry,
                                        struct list_head *head)
{
    if (entry != head) {
        struct list_head *first = head->next;
        struct list_head *last = entry->prev;
        if (first != entry) {
            __list_del(head->prev, first);
            /* Put head immediately before the requested new first element. */
            __list_add(head, last, entry);
        }
    }
}

static inline void __list_splice(const struct list_head *list,
                                 struct list_head *prev,
                                 struct list_head *next)
{
    struct list_head *first = list->next;
    struct list_head *last = list->prev;
    first->prev = prev;
    prev->next = first;
    last->next = next;
    next->prev = last;
}

static inline void list_splice(const struct list_head *list,
                               struct list_head *head)
{
    if (!list_empty(list)) __list_splice(list, head, head->next);
}

static inline void list_splice_tail(const struct list_head *list,
                                    struct list_head *head)
{
    if (!list_empty(list)) __list_splice(list, head->prev, head);
}

static inline void list_splice_init(struct list_head *list,
                                    struct list_head *head)
{
    if (!list_empty(list)) {
        __list_splice(list, head, head->next);
        INIT_LIST_HEAD(list);
    }
}

static inline void list_splice_tail_init(struct list_head *list,
                                         struct list_head *head)
{
    if (!list_empty(list)) {
        __list_splice(list, head->prev, head);
        INIT_LIST_HEAD(list);
    }
}

static inline void list_cut_position(struct list_head *list,
                                     struct list_head *head,
                                     struct list_head *entry)
{
    if (list_empty(head)) return;
    if (entry == head) {
        INIT_LIST_HEAD(list);
        return;
    }
    struct list_head *first = head->next;
    struct list_head *next = entry->next;
    list->next = first;
    first->prev = list;
    list->prev = entry;
    entry->next = list;
    head->next = next;
    next->prev = head;
}

static inline void list_cut_before(struct list_head *list,
                                   struct list_head *head,
                                   struct list_head *entry)
{
    if (head->next == entry) {
        INIT_LIST_HEAD(list);
    } else {
        list_cut_position(list, head, entry->prev);
    }
}

#define list_entry(ptr, type, member) container_of(ptr, type, member)
#define list_first_entry(head, type, member) \
    list_entry((head)->next, type, member)
#define list_last_entry(head, type, member) \
    list_entry((head)->prev, type, member)
#define list_first_entry_or_null(head, type, member) \
    (list_empty(head) ? NULL : list_first_entry(head, type, member))
#define list_next_entry(pos, member) \
    list_entry((pos)->member.next, __typeof__(*(pos)), member)
#define list_prev_entry(pos, member) \
    list_entry((pos)->member.prev, __typeof__(*(pos)), member)
#define list_entry_is_head(pos, head, member) (&(pos)->member == (head))
#define list_prepare_entry(pos, head, member) \
    ((pos) ? (pos) : list_entry(head, __typeof__(*(pos)), member))

#define list_for_each(pos, head) \
    for ((pos) = (head)->next; (pos) != (head); (pos) = (pos)->next)
#define list_for_each_prev(pos, head) \
    for ((pos) = (head)->prev; (pos) != (head); (pos) = (pos)->prev)
#define list_for_each_safe(pos, n, head) \
    for ((pos) = (head)->next, (n) = (pos)->next; \
         (pos) != (head); (pos) = (n), (n) = (pos)->next)
#define list_for_each_prev_safe(pos, n, head) \
    for ((pos) = (head)->prev, (n) = (pos)->prev; \
         (pos) != (head); (pos) = (n), (n) = (pos)->prev)

/* The typed iterators use __typeof__, supported by GCC and Clang. */
#define list_for_each_entry(pos, head, member) \
    for ((pos) = list_first_entry(head, __typeof__(*(pos)), member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = list_next_entry(pos, member))
#define list_for_each_entry_reverse(pos, head, member) \
    for ((pos) = list_last_entry(head, __typeof__(*(pos)), member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = list_prev_entry(pos, member))
#define list_for_each_entry_safe(pos, n, head, member) \
    for ((pos) = list_first_entry(head, __typeof__(*(pos)), member), \
         (n) = list_next_entry(pos, member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = (n), (n) = list_next_entry(n, member))
#define list_for_each_entry_safe_reverse(pos, n, head, member) \
    for ((pos) = list_last_entry(head, __typeof__(*(pos)), member), \
         (n) = list_prev_entry(pos, member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = (n), (n) = list_prev_entry(n, member))
#define list_for_each_entry_from(pos, head, member) \
    for (; !list_entry_is_head(pos, head, member); \
         (pos) = list_next_entry(pos, member))
#define list_for_each_entry_continue(pos, head, member) \
    for ((pos) = list_next_entry(pos, member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = list_next_entry(pos, member))
#define list_for_each_entry_from_reverse(pos, head, member) \
    for (; !list_entry_is_head(pos, head, member); \
         (pos) = list_prev_entry(pos, member))
#define list_for_each_entry_continue_reverse(pos, head, member) \
    for ((pos) = list_prev_entry(pos, member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = list_prev_entry(pos, member))
#define list_for_each_entry_safe_from(pos, n, head, member) \
    for ((n) = list_next_entry(pos, member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = (n), (n) = list_next_entry(n, member))
#define list_for_each_entry_safe_continue(pos, n, head, member) \
    for ((pos) = list_next_entry(pos, member), \
         (n) = list_next_entry(pos, member); \
         !list_entry_is_head(pos, head, member); \
         (pos) = (n), (n) = list_next_entry(n, member))
#define list_safe_reset_next(pos, n, member) \
    ((n) = list_next_entry(pos, member))

#endif /* STANDALONE_LINUX_LIST_H */
