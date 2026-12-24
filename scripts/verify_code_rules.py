#!/usr/bin/env python3
"""정적 코드 규칙 검증: 줄 수, 80칸, if 중첩, CMake 등록, 모듈 폴더, 금지 링크."""
import os
import re
import statistics
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CODE_EXT = (".h", ".hpp", ".cpp", ".qml")
SKIP_DIRS = {"third_party", "build", ".git"}
CORE_MODULES = {"types", "parser", "validator", "generator"}
BANNED_TOKENS = (
    "Qt6::Network",
    "QtNetwork",
    "QNetwork",
    "api.anthropic",
    "openai.com",
)


def walk_code_files():
    out = []
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = [d for d in dn if d not in SKIP_DIRS]
        for f in sorted(fn):
            if f.endswith(CODE_EXT):
                out.append(os.path.join(dp, f))
    return sorted(out)


def walk_cmake_files():
    out = []
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = [d for d in dn if d not in SKIP_DIRS]
        for f in fn:
            if f == "CMakeLists.txt":
                out.append(os.path.join(dp, f))
    return sorted(out)


def strip_comments_and_strings(text):
    out = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
            continue
        c = text[i]
        if c == '"' or c == "'":
            q = c
            i += 1
            while i < n:
                if text[i] == "\\":
                    i += 2
                    continue
                if text[i] == q or text[i] == "\n":
                    i += 1
                    break
                i += 1
            out.append(" str ")
            continue
        out.append(c)
        i += 1
    return "".join(out)


def tokenize(text):
    return re.findall(r"[A-Za-z_$][A-Za-z0-9_$]*|[{}();]", text)


def nested_if_hits(text):
    toks = tokenize(strip_comments_and_strings(text))
    stack = []
    pending = None
    prev = ""
    hits = []
    for t in toks:
        if t == "if":
            if prev == "else":
                pending = None
            else:
                if pending == "if" or "if" in stack:
                    hits.append("if")
                pending = "if"
        elif t == "{":
            stack.append(pending if pending else "other")
            pending = None
        elif t == "}":
            if stack:
                stack.pop()
            pending = None
        elif t == ";":
            pending = None
        prev = t if t not in "{}();" else ""
    return hits


def cmake_refs():
    refs = {}
    for p in walk_cmake_files():
        text = open(p, encoding="utf-8").read()
        for m in re.finditer(r'"([^"]+\.(?:cpp|h|hpp|qml))"', text):
            full = os.path.normpath(os.path.join(os.path.dirname(p), m.group(1)))
            refs.setdefault(full, []).append(p)
    return refs


def layout_violations(files):
    bad = []
    for p in files:
        rel = os.path.relpath(p, ROOT).replace(os.sep, "/")
        parts = rel.split("/")
        ok = False
        if rel.startswith("app/core/"):
            ok = len(parts) == 4 and parts[2] in CORE_MODULES
        elif rel.startswith("app/gui/"):
            ok = rel == "app/gui/main.cpp" or (
                len(parts) == 4 and parts[2] in ("backend", "qml"))
        elif rel.startswith("app/tests/"):
            ok = len(parts) == 3
        if not ok:
            bad.append(rel)
    return bad


def banned_token_hits():
    hits = []
    targets = walk_code_files() + walk_cmake_files()
    for p in targets:
        text = open(p, encoding="utf-8").read()
        for token in BANNED_TOKENS:
            if token in text:
                hits.append((os.path.relpath(p, ROOT), token))
    return hits


def gitignore_check():
    path = os.path.join(ROOT, ".gitignore")
    if not os.path.isfile(path):
        return False, ["missing .gitignore"]
    lines = [ln.strip() for ln in open(path, encoding="utf-8").read().splitlines()]
    problems = []
    if "/core" not in lines:
        problems.append("no /core line")
    if "core.[0-9]*" not in lines:
        problems.append("no core.[0-9]* line")
    if "core" in lines:
        problems.append("bare core line ignores app/core/")
    return not problems, problems


def main():
    files = walk_code_files()
    counts = []
    over80 = []
    over90 = []
    buckets = {"<=60": 0, "61-70": 0, "71-80": 0, "81-90": 0, ">90": 0}
    if_hits = []
    for p in files:
        text = open(p, encoding="utf-8").read()
        lines = text.split("\n")
        if lines and lines[-1] == "":
            lines = lines[:-1]
        n = len(lines)
        counts.append(n)
        rel = os.path.relpath(p, ROOT)
        if n <= 60:
            buckets["<=60"] += 1
        elif n <= 70:
            buckets["61-70"] += 1
        elif n <= 80:
            buckets["71-80"] += 1
        elif n <= 90:
            buckets["81-90"] += 1
        else:
            buckets[">90"] += 1
            over90.append((rel, n))
        for idx, line in enumerate(lines, 1):
            if len(line) > 80:
                over80.append((rel, idx, len(line)))
        hits = nested_if_hits(text)
        if hits:
            if_hits.append((rel, len(hits)))

    print("== 코드 파일 줄 수 분포 (총 %d개: .h/.hpp/.cpp/.qml) ==" % len(files))
    for k, v in buckets.items():
        print("  %-6s : %d" % (k, v))
    print("  중앙값 %.1f, 최소 %d, 최대 %d, 합계 %d줄" % (
        statistics.median(counts), min(counts), max(counts), sum(counts)))
    print("  90줄 초과: %d건 %s" % (len(over90), over90[:10]))

    print("\n== 80칸 초과 줄 ==")
    print("  %d건 %s" % (len(over80), over80[:15]))

    print("\n== if 중첩 의심 ==")
    print("  %d건 %s" % (len(if_hits), if_hits[:10]))

    print("\n== CMakeLists 소스 등록 일치 ==")
    refs = cmake_refs()
    missing_on_disk = sorted(k for k in refs if not os.path.exists(k))
    code_files = [p for p in files if os.path.normpath(p) not in refs]
    print("  CMake 참조 %d개 중 디스크 누락: %d %s" % (
        len(refs), len(missing_on_disk),
        [os.path.relpath(x, ROOT) for x in missing_on_disk][:10]))
    print("  디스크 코드 파일 중 미등록: %d %s" % (
        len(code_files), [os.path.relpath(x, ROOT) for x in code_files][:10]))

    print("\n== 모듈 폴더 구조 (모듈당 폴더 1개) ==")
    layout_bad = layout_violations(files)
    print("  위반: %d건 %s" % (len(layout_bad), layout_bad[:10]))

    print("\n== 금지 네트워크/외부 전송 토큰 ==")
    banned = banned_token_hits()
    print("  검출: %d건 %s" % (len(banned), banned[:10]))

    print("\n== .github/workflows 미포함 ==")
    wf = os.path.join(ROOT, ".github", "workflows")
    wf_exists = os.path.isdir(wf)
    print("  .github/workflows 존재: %s" % ("예(위반)" if wf_exists else "아니오(OK)"))

    print("\n== .gitignore /core 규칙 ==")
    gi_ok, gi_problems = gitignore_check()
    print("  %s %s" % ("OK" if gi_ok else "FAIL", gi_problems))

    ok = (not over90 and not over80 and not if_hits and not missing_on_disk
          and not code_files and not layout_bad and not banned
          and not wf_exists and gi_ok)
    print("\n결과:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
