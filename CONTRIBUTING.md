# Contributing to WinStructured implementations

Read [AGENTS.md](AGENTS.md), [ARCHITECTURE.md](ARCHITECTURE.md) and [BUILD.md](BUILD.md). This is shared native code, so a change can affect several independently maintained applications.

## Scope and compatibility

Describe the actual consumer problem, source file, matching declaration in [include](https://github.com/LTRData/include), target OS, architecture, toolchain and relevant compiler definitions. Prefer a focused shared fix over duplicate consumer workarounds. Preserve API/ABI, ownership, error behavior, encoding and existing historical compatibility paths unless a deliberate change is agreed.

Do not turn this collection into a standalone monolithic library, remove retained source variants, or mass-modernize the compiler/runtime dependencies without maintainer agreement. Follow surrounding code style and consuming-project warning requirements. If a change requires a header update, prepare coordinated PRs and explain ordering or compatibility requirements.

For native or POSIX API changes, cite the relevant documented contracts or specification revision/sections. Distinguish documented behavior from reverse-engineering evidence, assumptions and observed behavior on particular Windows versions. These adapters do not promise full POSIX conformance; document unsupported flags rather than silently accepting them.

## Validation

Supply a focused reproduction, regression test in a consumer, or suitable temporary harness where practical. Exercise relevant failure paths, bounds, resource ownership, A/W alternatives and architecture-specific behavior. Build and link the actual affected configuration and test runtime behavior separately. Use isolated Windows environments and disposable test data for privileged and destructive operations.

Report exact commands, source/header revisions, warning/error results and unverified configurations. Do not weaken existing tests, add warning suppressions to hide defects, or describe a successful build of one consumer as validation of the whole source collection.

## Licensing and Git conventions

Preserve the complete MIT notice on each original implementation. Identify provenance, license compatibility and redistribution requirements for any external code before adding it. Companion headers have individual licenses and must be treated accordingly.

Respect the committed LF attributes. For shared filesystems, see the optional local Git settings in [BUILD.md](BUILD.md). Keep incidental whitespace, line endings and executable-mode changes out of functional PRs.

## Pull requests

Explain the change, affected consumers and compatibility impact, link related header PRs, and provide validation evidence and limitations. Keep unrelated work out of the PR. Maintainers decide merges, release configuration, signing and publication; development builds should not require private signing credentials.
