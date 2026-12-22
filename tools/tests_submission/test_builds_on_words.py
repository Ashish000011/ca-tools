#!/usr/bin/env python3
"""A builds_on written in words fails the pull request check (DECISIONS H6, 2026-12-22).

Before 2026-12-22 it was only a note on the pull request, so a submission could be merged green and its rows were
then held on main. Now tools/check_submission.py exits 1 without --apply as well, the report says it is not ready to
merge, and the array's own result is still reported as passed. With ids or `new` and a link it passes as before.

Runs on a small synthetic table (the helpers of test_above_rule.py), never the live table.
Usage: test_builds_on_words.py   (exit 1 on a failure)
"""
import contextlib
import io
import json
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, "tools"))
sys.path.insert(0, HERE)
import check_submission as cs  # noqa: E402
import test_above_rule as T  # noqa: E402

fails = 0


def check(cond, what):
    global fails
    print(("PASS  " if cond else "FAIL  ") + what)
    fails += 0 if cond else 1


def run(W, TD, cav, name, builds_on):
    S = os.path.join(W, name)
    os.makedirs(S)
    open(os.path.join(S, "HOW.md"), "w").write("Construction: test array\nBuilt from: nothing\nProgram: this test\n")
    with open(os.path.join(S, "a.txt"), "w") as g:
        g.write("0 0 0\n0 1 1\n1 0 1\n1 1 0\n")      # CA(4; 2, 3, 2)
    with open(os.path.join(S, "claims.csv"), "w") as f:
        f.write(",".join(cs.CLAIMS_HEADER) + "\n")
        f.write('2,2,3,4,a.txt,test recipe,orthogonal array of index one,"%s",Test Person,\n' % builds_on)
    out = os.path.join(W, name + "-out")
    with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
        try:
            rc = cs.main([S, "--table-dir", TD, "--ca-verify", cav, "--threads", "2", "--out", out,
                          "--credit-offline", "--date", "2026-12-22"])
        except SystemExit as e:
            rc = e.code if isinstance(e.code, int) else 2
    return rc, open(os.path.join(out, "report.md")).read(), json.load(open(os.path.join(out, "summary.json")))


def main():
    with tempfile.TemporaryDirectory(prefix="cabo-") as W:
        cav = os.path.join(W, "ca_verify")
        subprocess.run(["cc", "-O3", "-pthread", "-o", cav, os.path.join(REPO, "ca_verify.c")], check=True)
        subprocess.run(["cc", "-O3", "-pthread", "-o", os.path.join(W, "ca_crosscheck"),
                        os.path.join(REPO, "tools", "ca_crosscheck.c")], check=True)
        TD = os.path.join(W, "table")
        os.makedirs(TD)
        T.small_table(TD, [])
        rc, rep, sm = run(W, TD, cav, "words", "built by hand from a small search")
        check(rc == 1, "builds_on in words: the check exits 1 (rc=%s)" % rc)
        check("Not ready to merge: builds_on is written in words" in rep, "the report says it is not ready to merge")
        check(sm["claims"][0]["passed"], "the array's own result is still passed")
        check(sm.get("builds_on_pending") == [2], "summary lists the claims.csv line (%s)" % sm.get("builds_on_pending"))
        rc, rep, sm = run(W, TD, cav, "newlink", "new https://example.org/method")
        check(rc == 0 and "Not ready to merge" not in rep, "new with a link: the check passes (rc=%s)" % rc)
    print("ALL PASS" if not fails else "%d FAILURES" % fails)
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
