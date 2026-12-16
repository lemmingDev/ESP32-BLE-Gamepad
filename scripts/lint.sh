#!/usr/bin/env bash
# Runs the same checks as .github/workflows/lint.yml. Run from anywhere in the repo:
#
#   scripts/lint.sh            # every check
#   scripts/lint.sh cpp        # one group: text, cpp, python, shell, yaml, links
#   scripts/lint.sh fix        # apply clang-format to every C++ source
#
# Tool versions are pinned in CI; install the same ones locally (see CONTRIBUTING.md):
#   pip install clang-format==23.1.5 ruff==0.17.7 yamllint==1.38.0
#   plus ShellCheck 0.12.0, actionlint 1.7.12 and lychee 0.24.2
set -euo pipefail

cd "$(git rev-parse --show-toplevel)"

CLANG_FORMAT_VERSION="23.1.5"
failed=0

fail() {
  echo "FAIL: $*" >&2
  failed=1
}

cpp_files() { git ls-files -z '*.cpp' '*.h' '*.hpp' '*.ino'; }

# Text files git tracks (binaries excluded by grep -I).
text_files() { git grep -zIl '' -- .; }

check_text() {
  echo "== text: line endings, encoding, whitespace, final newline, keywords.txt"
  local out

  out=$(text_files | xargs -0 grep -lI $'\r' || true)
  [ -z "$out" ] || fail "CRLF line endings (use LF):"$'\n'"$out"

  out=$(cpp_files | xargs -0 grep -l $'\t' || true)
  [ -z "$out" ] || fail "tab characters in C++ sources (use spaces):"$'\n'"$out"

  # Markdown may end a line with two spaces to force a line break; .editorconfig allows it.
  out=$(git grep -lI -E '[[:space:]]+$' -- . ':!*.md' || true)
  [ -z "$out" ] || fail "trailing whitespace:"$'\n'"$out"

  out=$(text_files | while IFS= read -r -d '' f; do
    [ -s "$f" ] && [ -n "$(tail -c1 "$f")" ] && echo "$f"
  done || true)
  [ -z "$out" ] || fail "missing final newline:"$'\n'"$out"

  out=$(text_files | python3 -I -c '
import sys
for f in sys.stdin.buffer.read().split(b"\0"):
    if f:
        try:
            open(f, "rb").read().decode("utf-8")
        except UnicodeDecodeError:
            print(f.decode())
')
  [ -z "$out" ] || fail "not valid UTF-8:"$'\n'"$out"

  # Arduino reads keywords.txt as KEYWORD<TAB>TYPE; a space separator hides the keyword.
  out=$(awk -F'\t' 'NF && $0 !~ /^#/ && !($2 ~ /^(KEYWORD[123]|LITERAL1)$/) {print FILENAME ":" FNR ": " $0}' keywords.txt)
  [ -z "$out" ] || fail "keywords.txt lines that aren't KEYWORD<TAB>TYPE:"$'\n'"$out"
}

check_cpp() {
  echo "== cpp: clang-format $CLANG_FORMAT_VERSION"
  local version
  version=$(clang-format --version | sed -E 's/.*version ([0-9.]+).*/\1/')
  if [ "$version" != "$CLANG_FORMAT_VERSION" ]; then
    echo "warning: clang-format $version found, CI uses $CLANG_FORMAT_VERSION; results may differ" >&2
  fi
  cpp_files | xargs -0 clang-format --dry-run --Werror -style=file || fail "clang-format (run: scripts/lint.sh fix)"
}

check_python() {
  echo "== python: ruff"
  git ls-files -z '*.py' | xargs -0 ruff check --isolated --no-cache || fail "ruff"
}

check_shell() {
  echo "== shell: shellcheck"
  git ls-files -z '*.sh' | xargs -0 shellcheck -S style || fail "shellcheck"
}

check_yaml() {
  echo "== yaml: yamllint, actionlint"
  yamllint .github .yamllint.yml || fail "yamllint"
  actionlint || fail "actionlint"
}

check_links() {
  echo "== links: lychee (offline: links between files in this repo)"
  git ls-files -z '*.md' | xargs -0 lychee --offline --no-progress || fail "lychee"
}

case "${1:-all}" in
  text) check_text ;;
  cpp) check_cpp ;;
  python) check_python ;;
  shell) check_shell ;;
  yaml) check_yaml ;;
  links) check_links ;;
  all)
    check_text
    check_cpp
    check_python
    check_shell
    check_yaml
    check_links
    ;;
  fix)
    cpp_files | xargs -0 clang-format -i -style=file
    echo "clang-format applied; review with git diff"
    ;;
  *)
    echo "usage: $0 [all|text|cpp|python|shell|yaml|links|fix]" >&2
    exit 2
    ;;
esac

if [ "$failed" -ne 0 ]; then
  echo "lint: FAILED" >&2
  exit 1
fi
echo "lint: OK"
