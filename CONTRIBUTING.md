# Contributing

## Code style / linting

Every pull request must pass the **Lint** workflow ([.github/workflows/lint.yml](.github/workflows/lint.yml))
before it can be merged. Run the same checks locally before you push:

```sh
scripts/lint.sh            # every check
scripts/lint.sh cpp        # one group: text, cpp, python, shell, yaml, links
scripts/lint.sh fix        # apply clang-format to every C++ source
```

A clean run ends with `lint: OK`. Each group is a separate CI job, so a failing PR shows which group to look
at.

| Group | Checks | Tool (version used in CI) |
| --- | --- | --- |
| `text` | LF line endings, valid UTF-8, no trailing whitespace (Markdown may end a line with two spaces), a final newline, no tabs in C++ sources, `keywords.txt` entries as `KEYWORD<TAB>TYPE` | git, Python 3 |
| `cpp` | Formatting of every `.cpp`, `.h`, `.hpp` and `.ino`, per [.clang-format](.clang-format) | clang-format 23.1.5 |
| `python` | Python scripts, with ruff's default rules | ruff 0.17.7 |
| `shell` | Shell scripts | ShellCheck 0.12.0 |
| `yaml` | Workflow and issue-template YAML, per [.yamllint.yml](.yamllint.yml); the workflows themselves | yamllint 1.38.0, actionlint 1.7.12 |
| `links` | Links between files in this repo, in every Markdown file | lychee 0.24.2 |

Formatting differs a little between clang-format versions, so use **23.1.5** to get the same result as CI.
`scripts/lint.sh cpp` warns if your version differs.

[.editorconfig](.editorconfig) sets LF line endings, UTF-8, 4-space indentation in C++ and trimming of
trailing whitespace. Most editors pick it up automatically, which keeps the `text` checks passing as you
type.

### Installing the tools

The Python-packaged tools, on any OS:

```sh
pip install clang-format==23.1.5 ruff==0.17.7 yamllint==1.38.0
```

The others:

| Tool | macOS (Homebrew) | Linux | Windows |
| --- | --- | --- | --- |
| ShellCheck | `brew install shellcheck` | `apt install shellcheck`, or the [release binary](https://github.com/koalaman/shellcheck/releases) | `winget install koalaman.shellcheck` |
| actionlint | `brew install actionlint` | the [release binary](https://github.com/rhysd/actionlint/releases) | the release binary |
| lychee | `brew install lychee` | the [release binary](https://github.com/lycheeverse/lychee/releases) | the release binary |

`scripts/lint.sh` needs a POSIX shell: on Windows use Git Bash or WSL. If you only change C++ code, the
`text` and `cpp` groups are the ones that matter, and they only need git, Python and clang-format.

### Fixing clang-format findings

Run `scripts/lint.sh fix`, review the result with `git diff`, and commit it. To fix only the files you
changed:

```sh
git diff --name-only --diff-filter=ACMR master... -- '*.cpp' '*.h' '*.hpp' '*.ino' \
  | xargs clang-format -i -style=file
```

To preview what clang-format would change in one file, without touching it:

```sh
diff -u BleGamepad.cpp <(clang-format -style=file BleGamepad.cpp)
```

Each finding is reported as `file:line:col: error: code should be clang-formatted`, followed by the line and
a `^` at the column, for example:

```
BleGamepad.h:95:17: error: code should be clang-formatted [-Wclang-format-violations]
    NimBLEServer* pServer;
                ^
```

Typical causes: `NimBLEServer*` instead of `NimBLEServer *` (pointers and references bind to the name),
`if (...) {` instead of Allman braces (`{` on its own line), and trailing whitespace on blank lines.

Tables whose layout carries meaning, such as HID report descriptors with one item and its comment per row,
are wrapped in `// clang-format off` and `// clang-format on` so they stay as written. Do the same for a new
table like that, and keep the guarded block as small as possible.

### Editor integration (optional)

Most editors use `.clang-format` once the extension or plugin is installed:

- **VS Code**: the [Clang-Format extension](https://marketplace.visualstudio.com/items?itemName=xaver.clang-format), or `C_Cpp.clang_format_style: file` with the Microsoft C/C++ extension.
- **CLion and other JetBrains IDEs**: built in, under *Settings → Editor → Code Style → C/C++ → Enable ClangFormat*.
- **Vim/Neovim**: `clang-format.py` or `clang-format.vim` from LLVM, or format on save through your LSP client.

Point the editor at clang-format 23.1.5 if you have more than one version installed.

### git blame

The one-off reformat of the whole codebase is listed in [.git-blame-ignore-revs](.git-blame-ignore-revs), so
`git blame` skips it. GitHub's blame view does this automatically. For a local `git blame`, run once:

```sh
git config blame.ignoreRevsFile .git-blame-ignore-revs
```
