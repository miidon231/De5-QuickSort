"""Kiểm tra bản ghi bước (src/ghi_buoc/*.hpp) khớp TỪNG DÒNG với code thuần (src/*.hpp).

Bỏ các lệnh ghi bước khỏi bản ghi bước thì phải ra đúng code thuần:
    CMP(x), IF(x)      ->  x
    SWAP(a, i, j)      ->  hoanVi(a[i], a[j])
    PUT(a, k, v)       ->  a[k] = v
    CALL(...); CALL1(...); CALLN(); WATCH(...); STEP;   ->  bỏ đi
Dòng chỉ có chú thích (//) trong code thuần thì không so.

Chạy:  python src/ghi_buoc/kiem_tra_khop.py
"""
import re
import sys
from pathlib import Path

FILES = ["sap_xep.hpp", "leetcode.hpp", "de_quy_co_nho.hpp"]
TOK = r"(?:WATCH\([^;]*\);|STEP;|CALL1?\([^;]*\);|CALLN\(\);)"


def unwrap(s, name, make):
    pat = re.compile(r"\b" + name + r"\(")
    while True:
        m = pat.search(s)
        if not m:
            return s
        depth, k, args, start = 0, m.end() - 1, [], m.end()
        while k < len(s):
            c = s[k]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    break
            elif c == "," and depth == 1:
                args.append(s[start:k].strip())
                start = k + 1
            k += 1
        args.append(s[start:k].strip())
        s = s[: m.start()] + make(args) + s[k + 1:]


def strip(line):
    line = re.sub(r"^(\s*)(?:" + TOK + r"\s*)+", r"\1", line)
    line = re.sub(r"\s*" + TOK, "", line)
    line = unwrap(line, "CMP", ", ".join)
    line = unwrap(line, "IF", ", ".join)
    line = unwrap(line, "SWAP", lambda a: f"hoanVi({a[0]}[{a[1]}], {a[0]}[{a[2]}])")
    line = unwrap(line, "PUT", lambda a: f"{a[0]}[{a[1]}] = {a[2]}")
    return line.rstrip()


def check(plain_path, traced_path):
    plain = plain_path.read_text(encoding="utf-8").splitlines()
    traced = traced_path.read_text(encoding="utf-8").splitlines()
    errors = []
    if len(plain) != len(traced):
        errors.append(f"số dòng khác nhau: {len(plain)} và {len(traced)}")
    for no, (p, t) in enumerate(zip(plain, traced), 1):
        if p.lstrip().startswith("//"):
            continue
        if strip(t) != p.rstrip():
            errors.append(f"dòng {no}:\n    code thuần : {p.rstrip()}\n    bản ghi bước: {strip(t)}")
    return errors


def main():
    src = Path(__file__).resolve().parent.parent
    bad = 0
    for name in FILES:
        errors = check(src / name, src / "ghi_buoc" / name)
        if errors:
            bad += 1
            print(f"KHÔNG KHỚP {name}:")
            for e in errors[:10]:
                print("  " + e)
        else:
            print(f"Khớp {name}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    sys.exit(main())
