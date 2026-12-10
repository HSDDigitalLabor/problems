"""
use check50.hidden() to hide "running ./invertTest X..."
where X is the test_case while running check50
the docstring from the function will show regardless
"""

import re
from pathlib import Path

import check50
import check50.c

FILE_NAME = "invert.c"
TEST_FILE = "checks/testing.c"

COMBINED_FILE_NAME = "invertTest.c"
BINARY_NAME = "invertTest"

NUM_TEST_CASES = 10  # test cases 0..9 in testing.c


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
    # exit(0) asserts a zero exit code; a bare exit() only returns the code
    # and would never fail the check
    check50.run(f"./{BINARY_NAME} {test_case}").exit(0)


@check50.hidden("")
@check50.check(compiles)
def null_tree():
    """Test case 0: Inverting a NULL tree should return NULL"""
    run_test_case(0)


@check50.hidden("")
@check50.check(compiles)
def single_node():
    """Test case 1: A single node should be unchanged"""
    run_test_case(1)


@check50.hidden("")
@check50.check(compiles)
def two_children():
    """Test case 2: A root with two children should swap them"""
    run_test_case(2)


@check50.hidden("")
@check50.check(compiles)
def left_child_only():
    """Test case 3: A lone left child should move to the right"""
    run_test_case(3)


@check50.hidden("")
@check50.check(compiles)
def right_child_only():
    """Test case 4: A lone right child should move to the left"""
    run_test_case(4)


@check50.hidden("")
@check50.check(compiles)
def perfect_tree():
    """Test case 5: A perfect 3-level tree should become its mirror image"""
    run_test_case(5)


@check50.hidden("")
@check50.check(compiles)
def invert_twice():
    """Test case 6: Inverting a tree twice should restore the original"""
    run_test_case(6)


@check50.hidden("")
@check50.check(compiles)
def left_skewed():
    """Test case 7: A left-skewed chain should become right-skewed"""
    run_test_case(7)


@check50.hidden("")
@check50.check(compiles)
def returns_root():
    """Test case 8: invertTree should return the same root pointer"""
    run_test_case(8)


@check50.hidden("")
@check50.check(compiles)
def uneven_subtrees():
    """Test case 9: A tree with uneven subtrees should be inverted correctly"""
    run_test_case(9)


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
