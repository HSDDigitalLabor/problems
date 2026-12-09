import re
from pathlib import Path

import check50
import check50.c

FILE_NAME = "schedular.c"
TEST_FILE = "testing.c"
LIST_HEADER = "html/linux_list.h"

COMBINED_FILE_NAME = "schedularTest.c"
COMPILED_PROGRAM = "./schedularTest"
TEST_CASES = range(7)


@check50.check()
def exists():
    """required files are available"""
    check50.exists(FILE_NAME)
    check50.include(TEST_FILE)
    check50.include(LIST_HEADER)


@check50.hidden("")
@check50.check(exists)
def compiles():
    """functions compile with the tests"""
    solution = re.sub(
        r"int\s+main\s*\(", "int distro_main(", Path(FILE_NAME).read_text(), count=1
    )

    with Path(COMBINED_FILE_NAME).open("w") as combined:
        combined.write(solution)
        combined.write("\n")
        combined.write(Path(TEST_FILE).read_text())

    check50.c.compile(COMBINED_FILE_NAME)


def run_test_case(test_case: int):
    return check50.run(f"{COMPILED_PROGRAM} {test_case}").exit()


@check50.hidden("")
@check50.check(compiles)
def empty_list():
    """Empty list reports empty and prioritization is safe"""
    run_test_case(0)


@check50.hidden("")
@check50.check(compiles)
def add_one_task():
    """Adding a task stores its fields and marks the list non-empty"""
    run_test_case(1)


@check50.hidden("")
@check50.check(compiles)
def add_multiple_tasks():
    """Tasks are appended in insertion order with all fields intact"""
    run_test_case(2)


@check50.hidden("")
@check50.check(compiles)
def print_tasks():
    """Printing includes every task ID, name, and priority in order"""
    run_test_case(3)


@check50.hidden("")
@check50.check(compiles)
def prioritize_highest():
    """The smallest priority value is moved to the front"""
    run_test_case(4)


@check50.hidden("")
@check50.check(compiles)
def prioritize_first_on_tie():
    """The first task wins when multiple tasks share the highest priority"""
    run_test_case(5)


@check50.hidden("")
@check50.check(compiles)
def remove_tasks():
    """Remove first, middle, last, and missing IDs; list becomes empty"""
    run_test_case(6)


@check50.hidden("")
@check50.check(compiles)
def free_memory():
    """All test cases release allocated task memory"""
    for test_case in TEST_CASES:
        command = (
            f"valgrind --leak-check=full --show-leak-kinds=all "
            f"--errors-for-leak-kinds=definite --error-exitcode=1 "
            f"{COMPILED_PROGRAM} {test_case}"
        )
        if check50.run(command).exit() != 0:
            raise check50.Failure(
                f"Test case {test_case} failed under valgrind",
                "Check that every dynamically allocated task is freed.",
            )
