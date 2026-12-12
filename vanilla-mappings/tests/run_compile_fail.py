import argparse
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
    failures = 0

    pos_path = test_dir / POSITIVE_CASE
    pos_res = subprocess.run(
        build_compile_cmd(args.compiler, args.include_dir, pos_path, args.sysroot),
        capture_output=True,
        text=True,
    )
    if pos_res.returncode != 0:
        print(f"FAIL [positive] {POSITIVE_CASE} exited with {pos_res.returncode}")
        print(pos_res.stderr)
        failures += 1
    else:
        print(f"PASS [positive] {POSITIVE_CASE}")

    for name in NEGATIVE_CASES:
        neg_path = test_dir / name
        res = subprocess.run(
            build_compile_cmd(args.compiler, args.include_dir, neg_path, args.sysroot),
            capture_output=True,
            text=True,
        )
        output = res.stdout + res.stderr
        if res.returncode == 0:
            print(f"FAIL [negative] {name} unexpectedly compiled")
            failures += 1
        elif (
            "No such file or directory" in output
            or "Cannot open include file" in output
            or "file not found" in output
        ):
            print(f"FAIL [negative] {name} failed due to missing include:")
            print(output)
            failures += 1
        else:
            print(f"PASS [negative] {name} rejected (exit {res.returncode})")

    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
