#include <stdlib.h>
#include <string.h>

enum TestResult { TEST_PASS = 0, TEST_FAIL = 1 };

static int memory_only;

struct expected_task {
    int id;
    const char *name;
    int priority;
};

static const struct expected_task sample_tasks[] = {
    {101, "Dokumentation schreiben", 3},
    {102, "Fehler beheben", 1},
    {103, "Tests durchführen", 2},
    {104, "Code aufräumen", 4},
};

static int tasks_match(struct list_head *head,
                       const struct expected_task *expected,
                       size_t expected_count)
{
    struct task *task;
    struct list_head *previous = head;
    size_t index = 0;

    list_for_each_entry(task, head, list) {
        if (index >= expected_count ||
            task->id != expected[index].id ||
            strcmp(task->name, expected[index].name) != 0 ||
            task->priority != expected[index].priority ||
            task->list.prev != previous ||
            previous->next != &task->list) {
            return 0;
        }

        previous = &task->list;
        index++;
    }

    return index == expected_count &&
           previous->next == head &&
           head->prev == previous;
}

static void clear_tasks(struct list_head *head)
{
    struct task *task;
    struct task *next;

    list_for_each_entry_safe(task, next, head, list) {
        list_del(&task->list);
        free(task);
    }
}

static int finish_test(struct list_head *head, int passed)
{
    clear_tasks(head);
    return passed || memory_only ? TEST_PASS : TEST_FAIL;
}

int main(int argc, char *argv[])
{
    int test_case;

    if (argc != 2 && !(argc == 3 && strcmp(argv[2], "--memory-only") == 0)) {
        return TEST_FAIL;
    }

    memory_only = argc == 3;
    test_case = atoi(argv[1]);

    switch (test_case) {
    case 0: {
        LIST_HEAD(task_list);

        prioritize_task(&task_list);
        return finish_test(&task_list, is_empty(&task_list) != 0);
    }

    case 1: {
        LIST_HEAD(task_list);
        const struct expected_task expected[] = {
            {101, "Dokumentation schreiben", 3},
        };

        add_task(&task_list, 101, "Dokumentation schreiben", 3);
        return finish_test(
            &task_list,
            is_empty(&task_list) == 0 &&
                tasks_match(&task_list, expected, sizeof(expected) / sizeof(expected[0])));
    }

    case 2: {
        LIST_HEAD(task_list);

        add_task(&task_list, 101, "Dokumentation schreiben", 3);
        add_task(&task_list, 102, "Fehler beheben", 1);
        add_task(&task_list, 103, "Tests durchführen", 2);
        add_task(&task_list, 104, "Code aufräumen", 4);
        return finish_test(
            &task_list,
            is_empty(&task_list) == 0 &&
                tasks_match(&task_list,
                            sample_tasks,
                            sizeof(sample_tasks) / sizeof(sample_tasks[0])));
    }

    case 3: {
        LIST_HEAD(task_list);

        add_task(&task_list, 101, "Dokumentation schreiben", 3);
        add_task(&task_list, 102, "Fehler beheben", 1);
        add_task(&task_list, 103, "Tests durchführen", 2);
        add_task(&task_list, 104, "Code aufräumen", 4);
        print_tasks(&task_list);
        return finish_test(&task_list, 1);
    }

    case 4: {
        LIST_HEAD(task_list);
        const struct expected_task expected[] = {
            {102, "Fehler beheben", 1},
            {101, "Dokumentation schreiben", 3},
            {103, "Tests durchführen", 2},
            {104, "Code aufräumen", 4},
        };

        add_task(&task_list, 101, "Dokumentation schreiben", 3);
        add_task(&task_list, 102, "Fehler beheben", 1);
        add_task(&task_list, 103, "Tests durchführen", 2);
        add_task(&task_list, 104, "Code aufräumen", 4);
        prioritize_task(&task_list);
        return finish_test(
            &task_list,
            tasks_match(&task_list, expected, sizeof(expected) / sizeof(expected[0])));
    }

    case 5: {
        LIST_HEAD(task_list);
        const struct expected_task tasks_with_tie[] = {
            {201, "First task", 3},
            {202, "First highest", 1},
            {203, "Second highest", 1},
            {204, "Last task", 2},
        };
        const struct expected_task expected[] = {
            {202, "First highest", 1},
            {201, "First task", 3},
            {203, "Second highest", 1},
            {204, "Last task", 2},
        };
        size_t i;

        for (i = 0; i < sizeof(tasks_with_tie) / sizeof(tasks_with_tie[0]); i++) {
            add_task(&task_list,
                     tasks_with_tie[i].id,
                     tasks_with_tie[i].name,
                     tasks_with_tie[i].priority);
        }
        prioritize_task(&task_list);
        return finish_test(
            &task_list,
            tasks_match(&task_list, expected, sizeof(expected) / sizeof(expected[0])));
    }

    case 6: {
        LIST_HEAD(task_list);
        const struct expected_task after_first_removal[] = {
            {102, "Fehler beheben", 1},
            {103, "Tests durchführen", 2},
            {104, "Code aufräumen", 4},
        };
        const struct expected_task after_middle_removal[] = {
            {102, "Fehler beheben", 1},
            {104, "Code aufräumen", 4},
        };
        const struct expected_task after_last_removal[] = {
            {102, "Fehler beheben", 1},
        };
        int passed = 1;

        add_task(&task_list, 101, "Dokumentation schreiben", 3);
        add_task(&task_list, 102, "Fehler beheben", 1);
        add_task(&task_list, 103, "Tests durchführen", 2);
        add_task(&task_list, 104, "Code aufräumen", 4);
        remove_task(&task_list, 101);
        passed = passed && tasks_match(
            &task_list,
            after_first_removal,
            sizeof(after_first_removal) / sizeof(after_first_removal[0]));

        remove_task(&task_list, 103);
        passed = passed && tasks_match(
            &task_list,
            after_middle_removal,
            sizeof(after_middle_removal) / sizeof(after_middle_removal[0]));

        remove_task(&task_list, 999);
        passed = passed && tasks_match(
            &task_list,
            after_middle_removal,
            sizeof(after_middle_removal) / sizeof(after_middle_removal[0]));

        remove_task(&task_list, 104);
        passed = passed && tasks_match(
            &task_list,
            after_last_removal,
            sizeof(after_last_removal) / sizeof(after_last_removal[0]));

        remove_task(&task_list, 102);
        passed = passed && is_empty(&task_list) != 0;
        return finish_test(&task_list, passed);
    }

    default:
        return TEST_FAIL;
    }
}
