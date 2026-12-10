"""
Use check50.hidden() to hide "running ./treeTest X..."
where X is the test_case while running check50.
The docstring from the function will show regardless.
"""

import re
from pathlib import Path

import check50
import check50.c

FILE_NAME = "tree.c"
TEST_FILE = "checks/testing.c"

COMBINED_FILE_NAME = "treeTest.c"
BINARY_NAME = "treeTest"

NUM_TEST_CASES = 15  # test cases 0..14 in testing.c


@check50.check()
def exists():
    """file exists"""
    check50.exists(FILE_NAME)
    check50.include(TEST_FILE)


@check50.hidden("")
@check50.check(exists)
def compiles():
    """file compiles"""
    check50.c.compile(FILE_NAME)

    student_solution = re.sub(
        r"int\s+main\s*\(", "int distro_main(", Path(FILE_NAME).read_text()
    )

    testing = Path(Path(TEST_FILE).name).read_text()

    with Path(COMBINED_FILE_NAME).open("w") as f:
        f.write(student_solution)
        f.write("\n")
        f.write(testing)

    check50.c.compile(COMBINED_FILE_NAME)


def run_test_case(test_case: int):
    check50.run(f"./{BINARY_NAME} {test_case}").exit(0)


@check50.hidden("")
@check50.check(compiles)
def empty_tree():
    """Test case 0: Searching an empty tree should return false"""
    run_test_case(0)


@check50.hidden("")
@check50.check(compiles)
def insert_empty():
    """Test case 1: Inserting into an empty tree should create a root node"""
    run_test_case(1)


@check50.hidden("")
@check50.check(compiles)
def insert_two_levels():
    """Test case 2: Inserting three values should create the correct tree"""
    run_test_case(2)


@check50.hidden("")
@check50.check(compiles)
def insert_larger_tree():
    """Test case 3: Inserting multiple values should create the correct tree"""
    run_test_case(3)


@check50.hidden("")
@check50.check(compiles)
def insert_duplicates():
    """Test case 4: Duplicate values should be inserted into the right subtree"""
    run_test_case(4)


@check50.hidden("")
@check50.check(compiles)
def insert_ascending():
    """Test case 5: Inserting ascending values should create a right-skewed tree"""
    run_test_case(5)


@check50.hidden("")
@check50.check(compiles)
def insert_descending():
    """Test case 6: Inserting descending values should create a left-skewed tree"""
    run_test_case(6)


@check50.hidden("")
@check50.check(compiles)
def exists_root():
    """Test case 7: Searching for the root value should return true"""
    run_test_case(7)


@check50.hidden("")
@check50.check(compiles)
def exists_subtrees():
    """Test case 8: Searching for values in both subtrees should return true"""
    run_test_case(8)


@check50.hidden("")
@check50.check(compiles)
def exists_missing():
    """Test case 9: Searching for missing values should return false"""
    run_test_case(9)


@check50.hidden("")
@check50.check(compiles)
def exists_empty():
    """Test case 10: Searching an empty tree should return false"""
    run_test_case(10)


@check50.hidden("")
@check50.check(compiles)
def exists_duplicates():
    """Test case 11: Searching for a duplicated value should return true"""
    run_test_case(11)


@check50.hidden("")
@check50.check(compiles)
def free_empty():
    """Test case 12: Freeing an empty tree should not cause an error"""
    run_test_case(12)


@check50.hidden("")
@check50.check(compiles)
def free_single_node():
    """Test case 13: Freeing a single-node tree should not cause an error"""
    run_test_case(13)


@check50.hidden("")
@check50.check(compiles)
def free_larger_tree():
    """Test case 14: Freeing a larger tree should not cause an error"""
    run_test_case(14)


@check50.hidden("")
@check50.check(compiles)
def free_memory():
    """Running every test case again and checking for memory errors"""

    # run valgrind manually here
    # using check50.c.valgrind causes an uncatchable error as check50 is unable to parse
    # the .xml file valgrind produces
    for i in range(NUM_TEST_CASES):
        cmd = f"./{BINARY_NAME} {i}"
        valgrind_cmd = (
            f"valgrind --leak-check=full "
            f"--show-leak-kinds=all "
            f"--errors-for-leak-kinds=definite "
            f"--error-exitcode=1 {cmd}"
        )
        result = check50.run(valgrind_cmd).exit()
        if result != 0:
            msg = f"Test case {i} failed"
            help = "Check for invalid memory accesses or leaks"
            raise check50.Failure(msg, help)
