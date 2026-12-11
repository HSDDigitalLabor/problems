import re
import shlex
import textwrap
import tempfile
from pathlib import Path

import check50
import check50.c

FILE_NAME = "schedular.c"
LIST_HEADER = "linux_list.h"
TEST_FILE = "checks/testing.c"


COMBINED_FILE_NAME = "schedularTest.c"
COMPILED_PROGRAM = "./schedularTest"
TEST_CASES = range(7)


@check50.check()
def exists():
    """required files are available"""
    check50.exists(FILE_NAME)
    check50.exists(LIST_HEADER)
    check50.include(TEST_FILE)


@check50.check(exists)
def compiles():
    """functions compile with the tests"""
    student_solution = re.sub(
        r"int\s+main\s*\(", "int distro_main(", Path(FILE_NAME).read_text(), count=1
    )

    with Path(COMBINED_FILE_NAME).open("w") as combined:
        combined.write(student_solution)
        combined.write("\n")
        combined.write(Path(Path(TEST_FILE).name).read_text())

    check50.c.compile(COMBINED_FILE_NAME)


def case_source(test_case: int) -> str:
    DISPLAY_REPLACEMENTS = {"TEST_FAIL": "-1", "TEST_PASS": "0"}

    src = Path(Path(TEST_FILE).name).read_text()
    pattern = (
        rf"^[ \t]*case\s+{test_case}:\s*\{{.*?"
        rf"(?=^[ \t]*(?:case\s+{test_case + 1}:|default:))"
    )
    m = re.search(pattern, src, re.M | re.S)
    if not m:
        return ""
    lines = m.group(0).rstrip().splitlines()
    body = "\n".join(lines[1:-1])
    ret = re.search(r"^([ \t]*)return\b.*?;", body, re.M | re.S)
    if ret:
        body = body[: ret.start()] + ret.group(1) + "return;"
    body = textwrap.dedent(body)
    return re.sub(
        r"\b(?:TEST_FAIL|TEST_PASS)\b",
        lambda t: DISPLAY_REPLACEMENTS[t.group(0)],
        body,
    )


def test_case_hint(test_case: int) -> str:
    return f"Test executes this code:\n{case_source(test_case)}"


def run_test_case(test_case: int):
    cmd = f"{COMPILED_PROGRAM} {test_case}"
    hint = test_case_hint(test_case)
    try:
        code = check50.run(cmd).exit()
    except check50.Failure as e:
        raise check50.Failure(
            f"Test case {test_case} failed in {TEST_FILE}: {e}\n{hint}"
        )
    if code != 0:
        raise check50.Failure(f"Test case {test_case} failed in {TEST_FILE}\n{hint}")


@check50.check(compiles)
def empty_list():
    """Empty list reports empty and prioritization is safe"""
    run_test_case(0)


@check50.check(empty_list)
def add_one_task():
    """Adding a task stores its fields and marks the list non-empty"""
    run_test_case(1)


@check50.check(add_one_task)
def add_multiple_tasks():
    """Tasks are appended in insertion order with all fields intact"""
    run_test_case(2)


@check50.check(add_multiple_tasks)
def print_tasks():
    """Printing includes every task ID, name, and priority in order"""
    expected_tasks = (
        (101, "Dokumentation schreiben", 3),
        (102, "Fehler beheben", 1),
        (103, "Tests durchführen", 2),
        (104, "Code aufräumen", 4),
    )
    pattern = r"[\s\S]*?".join(
        rf"(?<!\d){task_id}(?!\d)[^\r\n]*{re.escape(name)}"
        rf"[^\r\n]*(?<!\d){priority}(?!\d)"
        for task_id, name, priority in expected_tasks
    )
    try:
        check50.run(f"{COMPILED_PROGRAM} 3").stdout(
            pattern, "all four task IDs, names, and priorities in order"
        ).exit(0)
    except check50.Failure as e:
        raise check50.Failure(
            f"Test case 3 failed in {TEST_FILE}: {e}\n{test_case_hint(3)}"
        )


@check50.check(print_tasks)
def prioritize_highest():
    """The smallest priority value is moved to the front"""
    run_test_case(4)


@check50.check(prioritize_highest)
def prioritize_first_on_tie():
    """The first task wins when multiple tasks share the highest priority"""
    run_test_case(5)


@check50.check(prioritize_first_on_tie)
def remove_tasks():
    """Remove first, middle, last, and missing IDs; list becomes empty"""
    run_test_case(6)


@check50.hidden("")
@check50.check(remove_tasks)
def free_memory():
    """All test cases release allocated task memory"""
    with tempfile.TemporaryDirectory(prefix="schedular-valgrind-") as directory:
        for test_case in TEST_CASES:
            log_file = Path(directory) / f"valgrind-{test_case}.log"
            command = (
                f"valgrind --leak-check=full --show-leak-kinds=all "
                f"--errors-for-leak-kinds=definite --error-exitcode=99 "
                f"--log-file={shlex.quote(str(log_file))} "
                f"{COMPILED_PROGRAM} {test_case} --memory-only"
            )
            status = check50.run(command).exit()
            if not log_file.is_file():
                raise check50.Failure(
                    f"Valgrind produced no report for test case {test_case} "
                    f"(exit status {status})."
                )

            if status == 99:
                report = log_file.read_text(encoding="utf-8", errors="replace").strip()
                raise check50.Failure(
                    f"Valgrind detected memory errors in test case {test_case}:\n{report}"
                )
            if status != 0:
                raise check50.Failure(
                    f"Test case {test_case} exited with status {status} under valgrind."
                )
