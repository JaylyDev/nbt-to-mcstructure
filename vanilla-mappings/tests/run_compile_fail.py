import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import subprocess
import sys

POSITIVE_CASE = "valid_0_9.cpp"
NEGATIVE_CASES = [
    "oob_high.cpp",
    "oob_low.cpp",
    "oob_assign.cpp",
    "struct_init_oob.cpp",
    "struct_assign_oob.cpp",
    "bool_assign.cpp",
    "runtime_int_assign.cpp",
]


def build_compile_cmd(
    compiler: str,
    include_dirs: list[str],
    source: Path,
    sysroot: str = "",
) -> list[str]:
    if Path(compiler).stem.lower() == "cl":
        flags = ["/nologo", "/std:c++latest", "/EHsc", "/Zs"]
        includes = [f"/I{d}" for d in include_dirs]
        return [compiler, *flags, *includes, str(source)]
    flags = ["-std=c++23", "-fsyntax-only"]
    if sysroot:
        flags.extend(["-isysroot", sysroot])
    includes = [f"-I{d}" for d in include_dirs]
    return [compiler, *flags, *includes, str(source)]


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", required=True)
    parser.add_argument("--include-dir", action="append", default=[])
    parser.add_argument("--test-dir", required=True)
    parser.add_argument("--sysroot", default="")
    args = parser.parse_args()

    test_dir = Path(args.test_dir)
    cases = [(True, POSITIVE_CASE), *((False, name) for name in NEGATIVE_CASES)]

    def run_case(case: tuple[bool, str]) -> tuple[bool, list[str]]:
        is_positive, name = case
        res = subprocess.run(
            build_compile_cmd(args.compiler, args.include_dir, test_dir / name, args.sysroot),
            capture_output=True,
            text=True,
        )
        if is_positive:
            if res.returncode != 0:
                return False, [
                    f"FAIL [positive] {name} exited with {res.returncode}",
                    res.stderr,
                ]
            return True, [f"PASS [positive] {name}"]

        output = res.stdout + res.stderr
        if res.returncode == 0:
            return False, [f"FAIL [negative] {name} unexpectedly compiled"]
        if (
            "No such file or directory" in output
            or "Cannot open include file" in output
            or "file not found" in output
        ):
            return False, [
                f"FAIL [negative] {name} failed due to missing include:",
                output,
            ]
        return True, [f"PASS [negative] {name} rejected (exit {res.returncode})"]

    failures = 0
    max_workers = min(len(cases), os.cpu_count() or 1)
    with ThreadPoolExecutor(max_workers=max_workers) as executor:
        for passed, lines in executor.map(run_case, cases):
            for line in lines:
                print(line)
            if not passed:
                failures += 1

    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
