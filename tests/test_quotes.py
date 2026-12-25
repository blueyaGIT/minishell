#!/usr/bin/env python3
"""
Quote rule tests for minishell.
Every case runs in minishell and is compared with the output of bash 5.
Usage (from the project root, after make):   python3 tests/test_quotes.py
Show only failures:                          python3 tests/test_quotes.py -q
"""
import json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
MINISHELL = os.path.join(ROOT, "minishell")
ENV = {'HOME': '/home/test', 'USER': 'lilli', 'SP': ' x  y ', 'Q': 'a"b', 'P': 'a | b', 'R': '> zz', 'E': '', 'TB': 'a\tb', 'TERM': 'dumb', 'LANG': 'C'}
CASES = json.loads(r"""[
 {
  "rule": "1",
  "desc": "single quotes: everything literal",
  "input": "echo '$USER | > x'",
  "stdout": "$USER | > x\nrc=0\n",
  "files": {}
 },
 {
  "rule": "1",
  "desc": "single quotes keep spaces",
  "input": "echo 'a   b'",
  "stdout": "a   b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "2",
  "desc": "double quotes: only $ special",
  "input": "echo \"$USER | > x\"",
  "stdout": "lilli | > x\nrc=0\n",
  "files": {}
 },
 {
  "rule": "2",
  "desc": "double quotes keep spaces",
  "input": "echo \"a   b\"",
  "stdout": "a   b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "3",
  "desc": "operators inside quotes are text",
  "input": "./args \"a | b\" 'c > d' \"<<\" '>>'",
  "stdout": "4:[a | b][c > d][<<][>>]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "3",
  "desc": "tab from a value kept inside quotes",
  "input": "./args \"$TB\"",
  "stdout": "1:[a\tb]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "4",
  "desc": "quoted parts join into one word",
  "input": "./args a\"b\"'c'd",
  "stdout": "1:[abcd]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "4",
  "desc": "joining with spaces inside",
  "input": "./args x\" y \"z",
  "stdout": "1:[x y z]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "5",
  "desc": "single quotes inside double",
  "input": "./args \"'$USER'\"",
  "stdout": "1:['lilli']\nrc=0\n",
  "files": {}
 },
 {
  "rule": "5",
  "desc": "double quotes inside single",
  "input": "./args '\"$USER\"'",
  "stdout": "1:[\"$USER\"]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "5",
  "desc": "apostrophe inside double",
  "input": "echo \"it's\"",
  "stdout": "it's\nrc=0\n",
  "files": {}
 },
 {
  "rule": "5",
  "desc": "nested look-alike",
  "input": "./args \"''\" '\"\"'",
  "stdout": "2:[''][\"\"]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "6",
  "desc": "no nesting, same quote closes",
  "input": "./args \"a\"b\"c\"",
  "stdout": "1:[abc]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "6",
  "desc": "alternating quotes",
  "input": "./args '\"'\"'\"",
  "stdout": "1:[\"']\nrc=0\n",
  "files": {}
 },
 {
  "rule": "7",
  "desc": "unclosed double quote",
  "input": "echo \"abc",
  "stdout": "rc=2\n",
  "files": {}
 },
 {
  "rule": "7",
  "desc": "unclosed single quote",
  "input": "echo 'abc",
  "stdout": "rc=2\n",
  "files": {}
 },
 {
  "rule": "7",
  "desc": "unclosed quote after closed ones",
  "input": "echo \"a\" 'b",
  "stdout": "rc=2\n",
  "files": {}
 },
 {
  "rule": "8",
  "desc": "quote removal after expansion",
  "input": "./args \"$USER\"'$USER'",
  "stdout": "1:[lilli$USER]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "9",
  "desc": "quotes from a value are literal",
  "input": "./args $Q \"$Q\"",
  "stdout": "2:[a\"b][a\"b]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "10",
  "desc": "pipe inside a value is text",
  "input": "echo $P",
  "stdout": "a | b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "10",
  "desc": "redirect inside a value is text",
  "input": "./args $R",
  "stdout": "2:[>][zz]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "11",
  "desc": "empty quotes = empty argument",
  "input": "./args \"\" ''",
  "stdout": "2:[][]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "11",
  "desc": "echo with empty argument (two spaces)",
  "input": "echo a \"\" b",
  "stdout": "a  b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "11",
  "desc": "several empty arguments",
  "input": "echo '' '' x",
  "stdout": "  x\nrc=0\n",
  "files": {}
 },
 {
  "rule": "12",
  "desc": "empty quotes next to text vanish",
  "input": "./args \"\"a a\"\" a\"\"b",
  "stdout": "3:[a][a][ab]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "13",
  "desc": "unquoted empty variable disappears",
  "input": "./args $NOPE a $E",
  "stdout": "1:[a]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "13",
  "desc": "echo with unset variable",
  "input": "echo a $NOPE b",
  "stdout": "a b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "14",
  "desc": "quoted empty variable stays",
  "input": "./args \"$NOPE\" \"$E\"",
  "stdout": "2:[][]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "15",
  "desc": "empty quotes as command",
  "input": "\"\"",
  "stdout": "rc=127\n",
  "files": {}
 },
 {
  "rule": "15",
  "desc": "empty single quotes as command",
  "input": "'' a",
  "stdout": "rc=127\n",
  "files": {}
 },
 {
  "rule": "15",
  "desc": "quoted empty variable as command",
  "input": "\"$NOPE\"",
  "stdout": "rc=127\n",
  "files": {}
 },
 {
  "rule": "15",
  "desc": "unquoted empty variable as command",
  "input": "$NOPE",
  "stdout": "rc=0\n",
  "files": {}
 },
 {
  "rule": "15",
  "desc": "empty variable before command",
  "input": "$NOPE ./args hi",
  "stdout": "1:[hi]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "16",
  "desc": "$ in single vs double",
  "input": "./args '$USER' \"$USER\" $USER",
  "stdout": "3:[$USER][lilli][lilli]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "16",
  "desc": "$? in all quote kinds",
  "input": "./args $? \"$?\" '$?'",
  "stdout": "3:[0][0][$?]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "17",
  "desc": "name ends at quote",
  "input": "./args $US\"ER\"",
  "stdout": "1:[ER]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "17",
  "desc": "name ends at quote 2",
  "input": "./args \"$USER\"x $USER\"x\"",
  "stdout": "2:[lillix][lillix]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "17",
  "desc": "name ends at non-name char",
  "input": "./args $USER.txt $USER/x $USER-y",
  "stdout": "3:[lilli.txt][lilli/x][lilli-y]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "18",
  "desc": "lone $ stays",
  "input": "./args \"$\" \"a$\" $ $% \"$ a\"",
  "stdout": "5:[$][a$][$][$%][$ a]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "19",
  "desc": "$ before quote, unquoted",
  "input": "./args $\"USER\" $'USER'",
  "stdout": "2:[USER][USER]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "19",
  "desc": "$ before quote, inside double",
  "input": "./args \"$\"USER \"$\"'x'",
  "stdout": "2:[$USER][$x]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "20",
  "desc": "digit name is one char",
  "input": "./args $1abc",
  "stdout": "1:[abc]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "21",
  "desc": "variables joined",
  "input": "./args \"$USER$USER\" $USER$USER",
  "stdout": "2:[lillililli][lillililli]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "22",
  "desc": "unquoted value is split",
  "input": "./args a$SP b",
  "stdout": "4:[a][x][y][b]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "22",
  "desc": "split value alone",
  "input": "./args $SP",
  "stdout": "2:[x][y]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "22",
  "desc": "echo split value",
  "input": "echo [$SP]",
  "stdout": "[ x y ]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "23",
  "desc": "quoted value not split",
  "input": "./args a\"$SP\"b",
  "stdout": "1:[a x  y b]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "23",
  "desc": "echo quoted value keeps spaces",
  "input": "echo \"[$SP]\"",
  "stdout": "[ x  y ]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "24",
  "desc": "typed spaces collapse, quoted stay",
  "input": "echo \"a   b\" a   b",
  "stdout": "a   b a b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "24",
  "desc": "tabs in a value split like spaces",
  "input": "./args $TB",
  "stdout": "2:[a][b]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "24",
  "desc": "leading and trailing spaces",
  "input": "   echo   a   b   ",
  "stdout": "a b\nrc=0\n",
  "files": {}
 },
 {
  "rule": "25",
  "desc": "export NAME=$VAR not split",
  "input": "export T=$SP\n./args \"$T\"",
  "stdout": "1:[ x  y ]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "25",
  "desc": "export with quoted value",
  "input": "export T=\"a   b\"\n./args \"$T\" $T",
  "stdout": "3:[a   b][a][b]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "26",
  "desc": "quoted filename with space",
  "input": "echo hi > \"my file\"",
  "stdout": "rc=0\n",
  "files": {
   "my file": "hi\n"
  }
 },
 {
  "rule": "26",
  "desc": "single-quoted $ in filename",
  "input": "echo hi > '$USER'",
  "stdout": "rc=0\n",
  "files": {
   "$USER": "hi\n"
  }
 },
 {
  "rule": "26",
  "desc": "filename from variable",
  "input": "echo hi > $USER.out",
  "stdout": "rc=0\n",
  "files": {
   "lilli.out": "hi\n"
  }
 },
 {
  "rule": "27",
  "desc": "ambiguous redirect: unset",
  "input": "echo hi > $NOPE",
  "stdout": "rc=1\n",
  "files": {}
 },
 {
  "rule": "27",
  "desc": "ambiguous redirect: spaces",
  "input": "echo hi > $SP",
  "stdout": "rc=1\n",
  "files": {}
 },
 {
  "rule": "28",
  "desc": "quoted empty filename",
  "input": "echo hi > \"$NOPE\"",
  "stdout": "rc=1\n",
  "files": {}
 },
 {
  "rule": "29",
  "desc": "quoted operators are words",
  "input": "echo \">\" \"|\" '<' \">>\"",
  "stdout": "> | < >>\nrc=0\n",
  "files": {}
 },
 {
  "rule": "30",
  "desc": "heredoc: quotes removed from delimiter",
  "input": "cat << E\"O\"F\nx\nEOF",
  "stdout": "x\nrc=0\n",
  "files": {}
 },
 {
  "rule": "30",
  "desc": "heredoc: delimiter with space",
  "input": "cat << 'E O'\nx\nE O",
  "stdout": "x\nrc=0\n",
  "files": {}
 },
 {
  "rule": "30",
  "desc": "heredoc: $ in delimiter not expanded",
  "input": "cat << $USER\nx\n$USER",
  "stdout": "x\nrc=0\n",
  "files": {}
 },
 {
  "rule": "31",
  "desc": "heredoc: quoted delimiter, no expansion",
  "input": "cat << 'EOF'\n$USER \"$USER\" '$USER'\nEOF",
  "stdout": "$USER \"$USER\" '$USER'\nrc=0\n",
  "files": {}
 },
 {
  "rule": "32",
  "desc": "heredoc: expansion, quotes are text",
  "input": "cat << EOF\n$USER \"$USER\" '$USER' $?\nEOF",
  "stdout": "lilli \"lilli\" 'lilli' 0\nrc=0\n",
  "files": {}
 },
 {
  "rule": "33",
  "desc": "heredoc: no splitting",
  "input": "cat << EOF\n[$SP]\nEOF",
  "stdout": "[ x  y ]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "33",
  "desc": "heredoc: spaces in body kept",
  "input": "cat << EOF\n  a   b  \nEOF",
  "stdout": "  a   b  \nrc=0\n",
  "files": {}
 },
 {
  "rule": "34",
  "desc": "quotes in command name",
  "input": "'ec'ho hi",
  "stdout": "hi\nrc=0\n",
  "files": {}
 },
 {
  "rule": "34",
  "desc": "fully quoted command",
  "input": "\"echo\" hi",
  "stdout": "hi\nrc=0\n",
  "files": {}
 },
 {
  "rule": "35",
  "desc": "quoted command with space",
  "input": "\"ls -d\" /",
  "stdout": "rc=127\n",
  "files": {}
 },
 {
  "rule": "36",
  "desc": "quoted -n is still an option",
  "input": "echo \"-n\" hi",
  "stdout": "hirc=0\n",
  "files": {}
 },
 {
  "rule": "36",
  "desc": "-n with text is one argument",
  "input": "./args \"-n hi\"",
  "stdout": "1:[-n hi]\nrc=0\n",
  "files": {}
 },
 {
  "rule": "36",
  "desc": "echo -n variants",
  "input": "echo -n -nnn hi\necho -nx hi\necho hi -n",
  "stdout": "hi-nx hi\nhi -n\nrc=0\n",
  "files": {}
 }
]""")


def build_args():
    out = os.path.join(tempfile.gettempdir(), "ms_args")
    subprocess.run(["cc", "-o", out, os.path.join(HERE, "args.c")], check=True)
    return out


def find_prompt(env):
    p = subprocess.run([MINISHELL], input="", capture_output=True, text=True, env=env, timeout=5)
    return p.stdout


def strip_echo(out, lines, prompt):
    # readline prints "prompt + typed line" when stdin is not a terminal; remove those
    for line in lines:
        for p in (prompt, "> "):
            pat = p + line + "\n"
            idx = out.find(pat)
            if idx != -1:
                out = out[:idx] + out[idx + len(pat):]
                break
    if prompt and out.endswith(prompt):
        out = out[: -len(prompt)]
    return out


def run_case(case, args_bin, env, prompt):
    d = tempfile.mkdtemp()
    shutil.copy(args_bin, os.path.join(d, "args"))
    inp = case["input"] + "\necho rc=$?\n"
    try:
        p = subprocess.run([MINISHELL], input=inp, capture_output=True, text=True,
                           cwd=d, env=env, timeout=5)
        out = strip_echo(p.stdout, inp.split("\n")[:-1], prompt)
    except subprocess.TimeoutExpired:
        out = "TIMEOUT\n"
    files = {f: open(os.path.join(d, f), errors="replace").read()
             for f in sorted(os.listdir(d)) if f != "args"}
    shutil.rmtree(d)
    return out, files


def main():
    quiet = "-q" in sys.argv
    if not os.path.exists(MINISHELL):
        sys.exit("minishell not found, run make first")
    env = dict(ENV, PATH=os.environ.get("PATH", "/usr/bin:/bin"))
    args_bin = build_args()
    prompt = find_prompt(env)
    failed = 0
    for c in CASES:
        out, files = run_case(c, args_bin, env, prompt)
        ok = out == c["stdout"] and files == c["files"]
        if not ok:
            failed += 1
        if ok and quiet:
            continue
        print(("OK   " if ok else "FAIL ") + "rule %-3s %s" % (c["rule"], c["desc"]))
        if not ok:
            print("     input:    " + repr(c["input"]))
            print("     expected: " + repr(c["stdout"]) + ("" if files == c["files"] else "  files " + repr(c["files"])))
            print("     got:      " + repr(out) + ("" if files == c["files"] else "  files " + repr(files)))
    print("\n%d/%d passed" % (len(CASES) - failed, len(CASES)))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
