# Contributing to Blokk Lite

Thanks for helping! Contributions don't have to be code: testing, docs, examples, bug reports and ideas all count.

- **Chat:** https://discord.gg/3HRxs3PWu
- **Repo:** https://github.com/hammykat/Blokk-Lite

## Ways to contribute

| Kind | Examples |
|---|---|
| Code | Fix an item from [Known Issues](documentation/KnownIssues.md), new engine features |
| Testing | Build on another OS/compiler, run the examples, report crashes |
| Docs | Fix typos, improve guides, add examples |
| Examples | Small games that show a feature |
| Bug reports | A clear issue is a contribution |
| Ideas | Open an issue describing what, why and how |

For large features, discuss the idea in an issue or on Discord first.

## Setup

```bash
# 1. Fork the repo on GitHub, then clone YOUR fork with submodules
git clone --recurse-submodules https://github.com/<your-username>/Blokk-Lite.git
cd Blokk-Lite

# 2. Add the original repo as "upstream"
git remote add upstream https://github.com/hammykat/Blokk-Lite.git

# 3. Build
cmake -S . -B build
cmake --build build
```

## Workflow: branch, change, pull request

```bash
# 1. Sync main
git fetch upstream
git switch main
git merge upstream/main

# 2. Create a branch for ONE change
git switch -c fix/sound-load-failure

# 3. Edit, build, test, then commit in small steps
git add -p
git commit -m "Register sound name only after load succeeds"

# 4. Push to your fork
git push -u origin fix/sound-load-failure

# 5. Open the pull request (GitHub shows a "Compare & pull request" button)
#    Base repository: hammykat/Blokk-Lite, base branch: main
gh pr create --fill          # optional: with the GitHub CLI
```

After feedback, push more commits to the same branch; the PR updates automatically. If `main` moved on:

```bash
git fetch upstream
git rebase upstream/main
git push --force-with-lease
```

When the PR is merged, delete the branch and sync `main` again.

## Branch names

| Prefix | Use |
|---|---|
| `feature/` | New functionality (`feature/sprite-sheets`) |
| `fix/` | Bug fixes (`fix/chunk-negative-coords`) |
| `docs/` | Documentation only |
| `refactor/` | Internal cleanup without behavior change |
| `test/` | Tests and CI |

Maintainer rules: `main` always builds; all changes (including the maintainer's) go through pull requests; PRs are squash-merged.

## Pull request checklist

- [ ] Builds without errors on your platform
- [ ] You tested the change (say how)
- [ ] One focused change per PR
- [ ] Docs/examples updated if behavior changed
- [ ] No new dependency unless discussed

A PR description should say **what changed, why, how it was tested, and any known limits**.

## Code style

- C++20. Match the surrounding code (naming, braces, comment style).
- Prefer simple code over clever code; performance-sensitive code should say why.
- Measure before optimizing.
- Avoid new dependencies; Blokk Lite aims to stay small.
- Public functions get a short comment describing behavior and error cases.

## Reporting bugs

Include: OS, compiler and version, CMake version, commit hash, what you did, what you expected, what happened, error output, and a minimal example if possible.

## Code of conduct

Be respectful. Constructive criticism and questions are welcome.
