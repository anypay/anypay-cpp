# Contributing to anypay-cpp

Thanks for helping. This repository is the C++ member of the Anypay SDK family; the API contract lives in
[anypay-spec](https://github.com/anypay/anypay-spec). [AGENTS.md](AGENTS.md) has the full working rules; this page is
the short version.

## Before you start

- For anything bigger than a small fix, open an issue first so we can agree on the approach.
- If the change is about what the API or an event looks like, it belongs in anypay-spec first. SDKs follow the spec.

## Set up and check

Prerequisites: CMake 3.20+ and a C++17 compiler (GCC 9+, Clang 10+, MSVC 2019+, Apple Clang 12+).

| Task | Command |
|---|---|
| Configure | `cmake --preset dev` |
| Build | `cmake --build --preset dev` |
| Test | `ctest --preset dev` |
| Lint / format check | `make lint` |
| Everything CI runs | `make check` |

Run all of them before you push. CI runs the same checks on every pull request.

## Pull requests

1. Branch from `main` (`feat/...`, `fix/...`, `docs/...`).
2. Keep each PR to one concern, with tests for every behaviour change.
3. Title it as a [Conventional Commit](https://www.conventionalcommits.org): `feat: add invoice list`, `fix: ...`.
4. Update the README, `docs/STATUS.md` and the `Unreleased` section of `CHANGELOG.md` when behaviour changes.
5. Fill in the pull request template: what changed, why, how it was tested, and what was not run.

## Code style

The formatter decides; do not argue style in review. Public API needs doc comments. Money is an exact decimal, never a
floating-point number. Event types use the `com.anypayx.` prefix.

## Security

Never commit secrets, tokens or real customer data, not even in tests. Report vulnerabilities privately as described in
[SECURITY.md](SECURITY.md), not in a public issue.

## License

By contributing you agree that your contributions are licensed under the [MIT License](LICENSE).
