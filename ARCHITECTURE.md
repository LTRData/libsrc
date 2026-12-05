# WinStructured implementation architecture

## Relationship to include

WinStructured is a reusable collection of native Windows C and C++ helpers developed over many years. [include](https://github.com/LTRData/include) contains declarations and inline implementations. This repository contains the pieces that were not suitable for inline definitions, along with historical compatibility code and experiments. [props](https://github.com/LTRData/props) provides optional consumer build settings.

```text
Native Windows consumer
  |-- include/       declarations and inline helpers
  |-- libsrc/        selected non-inline implementations
  |-- props/         optional MSVC configuration
  +-- Windows SDK/CRT and system DLLs, external dependencies as required
```

The same logical library is used by different consumers, some compiling selected sources directly, others linking matching libraries. There is no single complete libsrc build target or requirement to compile every file together.

## Implementation groups

| Related headers in include | Sources and responsibility |
| --- | --- |
| winstrct.h / winstrct.hpp | waerror.c, wwerror.c, *perror.c, character conversions, wmprintf*.c, wconmsg*.cpp, winstrct.cpp: errors, allocated messages, formatting and wrapper definitions |
| werrlog.h | werrlog.cpp, wherrlog.cpp, wmsglog.cpp: logging |
| wconsole.h | wconsole.c, wconsole.cpp, wconwin.c: console helpers |
| wio.h | wio.cpp, wol*.cpp, wreadpwd*.c: overlapped completion, buffered and line-oriented I/O, input |
| wstring.h | wstring.c, wmemstr.c, wmemwcs.c: string and memory operations |
| wntsecur.h | waenpriv.c, wwenpriv.c: token privilege helpers |
| ntfileio.hpp | ntfileio.cpp: native file/directory operations |
| wsocket.hpp, tcproute.hpp | wsocket.cpp, tcproute.cpp: TCP and proxy connections |
| sys/mman.h | wmmap.c, wmsync.c: Windows mapping compatibility |
| unistd.h | wmsleep.c: millisecond sleep adapter |
| wtime.h, wimath.h | wtime.c, wtimeflt.c, wimath.c: time formatting and arithmetic |
| wthread.h, spsleep.h | wthread.c, spsleep.cpp: thread creation and historical processor-yield support |

Other sources include loadremotelib.cpp, which provides a remote-process DLL-loading helper, and wcslen.c, a historical x86 experiment with a test entry point.

## Shared contracts and dependency direction

Keep declarations and inline definitions in include consistent with implementations here. Sources depend on the appropriate public headers, not on application-specific internals. Shared helper fixes should generally be made at the shared layer, with affected consumers verified. Avoid duplicate implementations, accidental duplicate symbols, gratuitous dependencies, or moving code across the header/source boundary without considering linkage and existing build use.

Preserve error domains (Win32, NTSTATUS, Winsock, errno and others as applicable), caller-visible error state, A/W encoding selection and resource ownership. A function allocating memory with a Windows allocation API must retain its compatible release convention. Overlapped I/O must respect buffer, event and completion lifetimes; avoid treating pending I/O as synchronous success.

## Historical and native boundaries

The sources reflect different generations of Windows compilers and interfaces. Some target old CRTs or native ntdll.dll declarations maintained in the companion header repository. Preserve calling conventions, layouts and architecture-specific behavior; check availability on the intended target OS rather than assuming modern SDK equivalence. Record which configurations are verified; historical paths do not imply a current support commitment.

The files are selected by consumers, not automatically linked together. In particular wtime.c provides date/time formatting while wtimeflt.c provides PrintAbsoluteTime; wcslen.c contains its own entry point and x86 assembly. spsleep.cpp is x86-specific. wsocket.cpp uses IPv4 and older name-resolution APIs. Select according to consumer requirements.

## POSIX compatibility

The portability sources complement declarations and inline adapters in include. They implement selected behavior over Windows rather than a complete POSIX subsystem. For example, wmsleep.c delegates to Sleep with milliseconds, and wmsync.c maps supported synchronization requests to FlushViewOfFile while rejecting MS_ASYNC and MS_INVALIDATE with ENOSYS. That implementation alone is not proof of durable storage persistence. Verify supported flags, failure handling and actual API behavior when making changes.

## Licensing

The implementation files carry full MIT notices and the root [LICENSE](LICENSE). Preserve those notices when reusing individual files. The companion include repository has mixed provenance and file-specific terms. This repository's MIT grant does not change those terms or external SDK/library terms.
