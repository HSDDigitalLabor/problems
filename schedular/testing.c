#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

enum TestResult { TEST_PASS = 0, TEST_FAIL = 1 };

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

static void add_sample_tasks(struct list_head *head)
{
    size_t i;

    for (i = 0; i < sizeof(sample_tasks) / sizeof(sample_tasks[0]); i++) {
        add_task(head,
                 sample_tasks[i].id,
                 sample_tasks[i].name,
                 sample_tasks[i].priority);
    }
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
    return passed ? TEST_PASS : TEST_FAIL;
}

static int printed_tasks_match(struct list_head *head)
{
    FILE *capture = tmpfile();
    int saved_stdout;
    char output[2048];
    size_t output_length;
    size_t i;
    char *cursor = output;

    if (capture == NULL) {
        return 0;
    }

    saved_stdout = dup(STDOUT_FILENO);
    if (saved_stdout < 0) {
        fclose(capture);
        return 0;
    }

    fflush(stdout);
    if (dup2(fileno(capture), STDOUT_FILENO) < 0) {
        close(saved_stdout);
        fclose(capture);
        return 0;
    }

    print_tasks(head);
    fflush(stdout);

    if (dup2(saved_stdout, STDOUT_FILENO) < 0) {
        close(saved_stdout);
        fclose(capture);
        return 0;
    }
    close(saved_stdout);

    rewind(capture);
    output_length = fread(output, 1, sizeof(output) - 1, capture);
    if (ferror(capture)) {
        fclose(capture);
        return 0;
    }
    output[output_length] = '\0';
    fclose(capture);

    for (i = 0; i < sizeof(sample_tasks) / sizeof(sample_tasks[0]); i++) {
        char id[32];
        char priority[16];
        char *id_position;
        char *line_end;
        char *name_position;
        char *priority_position;

        snprintf(id, sizeof(id), "%d", sample_tasks[i].id);
        snprintf(priority, sizeof(priority), "%d", sample_tasks[i].priority);

        id_position = strstr(cursor, id);
        if (id_position == NULL) {
            return 0;
        }

        line_end = strchr(id_position, '\n');
        if (line_end == NULL) {
            line_end = output + output_length;
        }

        name_position = strstr(id_position, sample_tasks[i].name);
        if (name_position == NULL || name_position >= line_end) {
            return 0;
        }

        priority_position = strstr(
            name_position + strlen(sample_tasks[i].name), priority);
        if (priority_position == NULL || priority_position >= line_end) {
            return 0;
        }

        cursor = line_end < output + output_length ? line_end + 1 : line_end;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    int test_case;

    if (argc != 2) {
        return TEST_FAIL;
    }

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

        add_sample_tasks(&task_list);
        return finish_test(
            &task_list,
            is_empty(&task_list) == 0 &&
                tasks_match(&task_list,
                            sample_tasks,
                            sizeof(sample_tasks) / sizeof(sample_tasks[0])));
    }

    case 3: {
        LIST_HEAD(task_list);
        int passed;

        add_sample_tasks(&task_list);
        passed = printed_tasks_match(&task_list);
        return finish_test(&task_list, passed);
    }

    case 4: {
        LIST_HEAD(task_list);
        const struct expected_task expected[] = {
            {102, "Fehler beheben", 1},
            {101, "Dokumentation schreiben", 3},
            {103, "Tests durchführen", 2},
            {104, "Code aufräumen", 4},
        };

        add_sample_tasks(&task_list);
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

        add_sample_tasks(&task_list);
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
