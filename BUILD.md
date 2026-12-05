# Building with libsrc

## Build ownership and prerequisites

The repository has no checked-in solution, project, makefile, package or automated test suite. Its files are compiled by consumers or separate support-library builds, together with the corresponding [include](https://github.com/LTRData/include) headers. [props](https://github.com/LTRData/props) contains shared MSVC property sheets but does not build these files or supply compiled libraries.

Use the Windows C/C++ compiler, SDK/WDK and CRT configuration required by the consumer. Source editing on Linux or FreeBSD does not make the Windows APIs portable to those systems. Record the revisions of all relevant repositories.

## Example consumer build

For projects using the sibling-relative paths:

```text
src/
  include/
  libsrc/
  props/
  rawcopy/
```

[rawcopy](https://github.com/LTRData/rawcopy) provides a concrete example. Its current rawcopy.vcxproj directly compiles `..\\libsrc\\wconmsgw.cpp`, `..\\libsrc\\woemprnf.c` and `..\\libsrc\\wwperror.c` in addition to rawcopy.cpp. It imports the shared winstrct.props and local Properties.props. The latter defines `NO_WINSTRCT_LIB_IMPORT=1`; the former adds the shared include path and architecture-specific library search path.

From a Visual Studio Developer Command Prompt with the required x64 v143 tools, Windows SDK 10.0.19041.0 and any other dependencies specified by the consumer, run from the rawcopy checkout:

```bat
msbuild rawcopy.sln /m /p:Configuration=Debug /p:Platform=x64
```

This is an example of a checked-in consumer configuration, not a build of all libsrc files. Other rawcopy configurations select Win32 v141, ARM v120 and ARM64 v141; Release imports a maintainer-specific signing property sheet. Inspect the current project and README before building; do not obtain or invent signing material for a local development build.

## Selecting implementation files

- Add only the sources and dependencies required by the consumer. Not every declaration in include requires a libsrc file; many implementations are inline. Not every source is suitable for every target.
- Match the actual header, C or C++ language mode, `UNICODE`, `_UNICODE`, architecture macros, compiler, Windows target and CRT. Preserve source-specific preprocessor definitions and include order.
- With MSVC, winstrct.h normally requests winstrct.lib and winstrcp.lib through pragmas. `NO_WINSTRCT_LIB_IMPORT` suppresses those requests, but is not a substitute for the implementations. Link the required source objects or compatible libraries, together with the required system import libraries. Inspect individual sources for additional pragmas and external symbols.
- Select sources according to the required symbols. For example, wtime.c supplies date/time formatting and wtimeflt.c supplies PrintAbsoluteTime; wcslen.c contains an x86 assembly implementation and its own wmain. Do not indiscriminately glob all sources into a consumer.
- spsleep.cpp implements the scheduling helper only for x86. Its companion header provides a no-op macro on other architectures. wcslen.c uses unguarded x86 assembly and conditionally requests minwcrt. Do not assume compatibility with x64/ARM/ARM64.
- The include collection contains compatibility headers that can shadow SDK/CRT headers. Select the intended header and avoid substituting root ntdll.h with bjy/ntdll.h.

## Verification

Compile and link the actual affected consumer with the intended warnings and architecture. For a narrow helper, a temporary harness built against the same headers and compiler settings can supplement consumer testing. A successful rawcopy build covers only its selected helper sources.

Test runtime behavior appropriate to the change, such as byte/string conversions, error reporting, bounded I/O, handles, and supported/unsupported mapping flags. Use disposable files and controlled local connections, not real data disks or production services. Privileged and native API operations should be tested in an isolated Windows environment. Check relevant A/W and architecture variants, including old toolchains or OS releases where the change depends on them.

Record exact commands, revisions, warnings/errors and results. Distinguish compilation, linking and runtime coverage, and identify any unavailable target configurations. Do not present an unexecuted command as a passing test.

## Shared Windows/Linux/FreeBSD checkouts

This repository commits `* text=auto eol=lf` in .gitattributes so text files use LF in the index and working tree regardless of platform defaults. If the same physical checkout is accessed from multiple operating systems, inspect local changes first:

```sh
git ls-files --eol
git diff --summary
git status
```

On a shared filesystem where executable bits are not meaningful or reported inconsistently, the following checkout-local settings avoid false mode changes and align line-ending defaults:

```sh
git config --local core.fileMode false
git config --local core.autocrlf input
```

These settings are optional and stored in the checkout's Git configuration, not distributed by the repository. Disabling file mode tracking means intentional executable-bit changes must be staged explicitly, for example with git add --chmod=+x. The committed attributes already enforce LF for tracked text files. Check actual diffs and preserve genuine edits before any working-tree rewrite; do not commit filesystem-induced mode changes or unrelated line-ending noise.
