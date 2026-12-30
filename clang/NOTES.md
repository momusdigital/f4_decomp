# Notes on the Clang build and Linux support

A side project of this repository. Nothing outside `clang/` needs it. `WINDOWS_BUILD.md` says how to build on Windows, `WINDOWS_TESTS.md` what was tried in the game.

## Goal

1. Compile all of the source with Clang.
2. Link it into something that runs.
3. Later: a native Linux version.

The output does **not** have to match the original bytes here. Behaviour has to stay the same.

## Rules

- Do not change `src/`, `include/`, `build/units/` or `tools/` in a way that breaks the byte-exact build with Visual C++. Prefer to adapt sources on the fly, as
  `clang/build.py` does. If a source edit is the better fix, put it behind `#ifdef __clang__`.
- Never commit or upload the game's executable, anything taken from it, Microsoft's compilers or headers, or a built executable. Keep them outside
  the repository or under a git-ignored folder.
- Report what you measured. Say what was not tested.

## What is here

- `clang/build.py` compiles the source with Clang for the Windows target (`x86_64-pc-windows-msvc`), on Windows or Linux, without Wine. It adapts a temporary
  copy of each file; a function that does not compile is left out and the rest of the file is tried again. Its report lists the first error of each.
  `--list FILE` and `--again REPORT` compile only some files. A function that fails with the rest of its file is tried again alone and gets an object of its own (`name.N.obj`).
  With `--target linux` it compiles for native Linux (`x86_64-linux-gnu`) instead.
- `clang/linux/` holds what the native target needs in place of Visual C++'s headers. Its functions are declarations: nothing implements them yet.
- `clang/layouts.json` lists the classes that Clang lays out differently from Visual C++ 2012, by file. A class with a table pointer of its own and something aligned to 16
  in it gets its first member at 16 from Clang (and from Visual C++ 2013), but at 8 from 2012. `build.py` moves the table pointer of these classes into a base class in its
  temporary copy, which puts the members back. `clang/layouts.py check` compares every class of the listed files with `cl.exe`'s own layout (`--all`: of all files), and
  `find` and `merge` write the list anew, which is needed when such a class is added. Do not correct the padding of such a class by hand under `#ifdef __clang__`.
- `clang/wide.json` lists functions that are reached through tables, return a bool, char or short by their declaration and fill the whole of eax in the game. Some callers read all
  of it. `build.py` makes these functions return all of it. `clang/wide.py <Fallout4.exe>` writes the list; it needs Capstone.
- `clang/tables.json` holds what the original has in the argument registers at calls through a table. `calls.py` passes on what such a call lacks. `clang/tables.py <Fallout4.exe>`
  writes it; it needs iced-x86.
- `clang/through.json` lists calls that Clang makes directly and Visual C++ through the object's table; `build.py` sends them through the table. `clang/through.py REPORT ...` adds what
  the reports of `build.py --report` name.
- For the Windows target every file goes through the intermediate code. There `build.py` puts arrays and classes on the stack at 16 and leaves room behind every variable, for stand-ins
  that are smaller or less aligned than the class they stand for (`locals_()`).
- The game runs on processors without SSE3 and newer. Only 24 functions of Havok's (`..._SSE42`, called after a check) and one frustum test use more. Clang has to be told to accept
  such instructions and then uses them everywhere, so `processors()` in `build.py` takes them from every function that does not ask for one itself.
- With something that is not a number, Visual C++ takes `<`, `<=` and `==` to hold where it branches on them under `/fp:fast` and in `_mm_comilt_ss` and the like, and not where it returns
  the result of `<` or `<=`. `fast()` and `compared()` do the same. A reference is no promise to Visual C++ that something is there, so Clang is not told so either (`PROMISE`).
- `clang/link_check.py FOLDER` reads the objects written with `--out FOLDER` and says what each name they need leads to.
- For the rest of the repository read `README.md` first ("Names and files", "What you need").

Needed: Clang 18 or newer, Python 3.10 or newer, 7-Zip, and the Visual C++ 2012 headers. `tools/get_vs2012.py` says at its top what to download from Microsoft and
unpacks it; set `F4_MSVC_ROOT` to that folder. Running the result needs your own `Fallout4.exe` 1.10.163 with plain code.

    python3 clang/build.py --sample 300 --report /tmp/s.json          # quick check
    python3 clang/build.py --out /tmp/objs --report /tmp/full.json    # everything
    python3 clang/link_check.py /tmp/objs
    python3 clang/build.py --target linux --report /tmp/linux.json    # native Linux

## What is known (27 December 2026)

Full runs, Clang 21.1.8 on Linux, all 15,037 files and 269,826 functions:

| Target | Functions that compile | Files that compile whole |
|---|---|---|
| Windows, `build.py` as handed over | 258,606 (95.8%) | 12,795 |
| Windows, now | 269,736 (99.97%) | 14,958 |
| Native Linux, now | 268,387 (99.47%) | 14,542 |

"Compiles" is all that says; what links is below. One check went further: three functions (`setMulQH<4>`, `ReadUInt32fixlen`, `SwapOrder`), 33,188 calls
with made-up input, linked with `lld-link` and run under Wine for Windows, and run natively on Linux. Both gave the same hash.
The Windows builds of Python and Clang, run under Wine, compiled a sample of 60 files to the same code and constants as on Linux (59 objects compared).
A sample (`--sample 300`) is kinder than the full run, because it misses folders with their own kind of error; `--only src/bnet` and the like find those.

**Native Linux.** What stood in the way, and what `build.py` does about it, in the adapted copies only:

- The unknown type name that failed every file was glibc's `__extern_always_inline`: `-fms-compatibility` stops Clang from saying it is GNU C.
  `-fgnuc-version` brings that back. `intrin.h` was missing too, and `char16_t` is off below `-fms-compatibility-version=19`.
- `widths()` turns `long` into `int`, `__int64` and `long long` into `long`, and `long double` into `double`, outside strings and comments. So `size_t`, `int64_t` and
  `__int64` are one type, as on Windows. Clang's 64-bit intrinsics take `long long`, so `linux/wide.h` has its own (tested at run time, `-O0` and `-O2`).
- `windows.h`, Direct3D and XAudio2 come from the 2012 SDK, adapted the same way, so these files need `F4_MSVC_ROOT`. `linux/sdk_begin.h` and `sdk_end.h` go around
  each of those headers, so that only they see `_WIN32` and `_MSC_VER`. The functions they declare still have to be replaced.
- Names from inside Visual C++'s own library (`std::_Wrap_alloc`, `_Tree_val`, ...) are not there on Linux. The functions that use them do not compile.
- **Class layout differs.** Linux puts a derived class's first members into the padding at the end of its base; Visual C++ does not. Clang has no switch for it
  (`-fc++-abi=microsoft` is refused for Linux). The source's own `static_assert`s catch many cases, but **a class without one is silently different**, and code that
  uses fixed offsets into it would be wrong. The fix is explicit padding at the end of the base. `std::string`, `std::vector` and so on differ as well.
- `wchar_t` is 2 bytes (`-fshort-wchar`), so the C library's `wcs...` functions must not be used on it.

- **Another way, probably the better one:** `--target=x86_64-pc-windows-msvc-elf` makes Clang write Linux object files with Windows' types, class layout and calls. A Linux
  program with one such object linked in called a virtual function in it correctly. But Clang 21's back end stops on classes with run-time type information, on
  `#pragma comment(lib)` and on some exception clean-up: 262 of 2,882 functions of a sample came through as things are. That was not taken further.

**Both targets.** `build.py` acts on Clang's own errors before it leaves a function out. `mend()` holds the repairs, each for one message; all of them
change only the temporary copy, and only code that the original compiler took:

- A declaration that clashes with a header or with data gets a name of its own (`name__N`, as `part()` does). An unnamed namespace is called `f4_unnamed`.
- A hand-made declaration of an `_Interlocked` intrinsic becomes a function around the intrinsic.
- `operator new` or `delete` inside a namespace goes away only where that changes nothing: it is just declared, does exactly what the game's global one does, or
  nothing uses it. Otherwise the function is left out.
- A class whose `operator delete` is ambiguous gets one that is declared and never defined, so that code which really calls it does not link and is noticed.
- A template specialized inside a namespace moves out of it; a temporary bound to a non-const reference goes through `f4_lvalue`.

An error inside a header is put down to the function that led there. Files with `#line` are read without it first, because it moves the line numbers. DirectXMath's
operators for `XMVECTOR` are taken out, since Clang has its own. Both targets are compiled with `-fwrapv`, `-fno-delete-null-pointer-checks`,
`-fno-strict-return` and the like (`SAFE`), because the source relies on what the old compiler left alone.
`-fcheck-new` is one of them: the old compiler skips a placement `new` into a null pointer, and the game's containers count on it. Arrays that are only declared get
`aligned(1)`, since Clang takes any array of 16 bytes or more to be aligned to 16 and the game's are not. `-msse4.1 -mpopcnt` only let Clang
accept such instructions (see `processors()` below); the Linux target still uses them anywhere.

**Calls that leave something out.** The source declares what it calls anew in each file, and thousands of declarations miss arguments that are in their registers anyway, or a
result the caller reads. The original compiler's code is right all the same; Clang's would not be. `registers.py` compiles the source with the original compiler and reads from that code
which registers each function reads and what they hold at each call: mostly what the caller received itself. `registers.json` holds what matters (3,918 files); nothing in it
comes from the game's executable. `build.py` compiles those files to LLVM's intermediate code first, where `calls.py` adds the missing arguments and results, so the
source stays as it is. A mended call goes to `f4fit$NAME`, one that could not be mended to `f4bad$NAME`: whoever links the objects has to know both. Only for the Windows target; native Linux still has
the wrong calls. The functions of the 2005, 2008 and 2010 compilers were not analysed. Run `registers.py` again when the source changes much (it needs `iced-x86` from pip).

**Bits that a type hides.** A register keeps all its bits when the source calls an address an `int` or a `bool`: Visual C++ passes it on whole, Clang cuts it to the type. `calls.py` passes
on the whole register where the original does, for arguments (`pointers`, `unchanged()`) and for results. A float that does not fit into a small or unsigned number leaves its lowest
part (`whole()` in `build.py`). A `memcpy` whose two sides overlap copies upwards in Visual C++; `bhkQuadOrientationController` was the only one that counted on it.

**Bodies nobody compared.** An inline function that Visual C++ left out of line is a call in the matched code, so only the call was ever compared with the game, not the body the
source gives. Many of these bodies are guesses and some are wrong; Clang puts them into the caller. `calls.py` therefore turns every definition whose name has an address in the
file's `symbols` into a declaration (5,378 in 2,091 files), and the linker takes the game's function or its own source.
Where a file calls such a body and `build/units` does not say so, `bodies()` in `names.py` finds it: of 6,777 bodies 73 are not what the game has, and `names.json` lists them.
The 623 files of the 2008 compiler (`tools/get_vs2008.py`) have none.
`delete` on a class without virtual functions is the case this does not see: Visual C++ calls the deleting destructor (`??_G`, `??_E`), which has an address, and Clang never uses that
name but puts the destructor of the source into the caller. 48 files call one that they define themselves. 30 are the game's to the byte and 13 do the same with other registers or order; five
did something else (the message queue of `BGSProcedureRange` and `BGSProcedureSandbox`, `SubgraphClipData`) and are corrected in the source. The queue crashed a walk through a town.

**Alignment and pointer differences.** Some classes ask for 16 bytes, but the game's allocator is often only asked for 8. Visual C++ counts on it for values of SSE types alone; Clang
wrote neighbouring members of any kind together with `movaps`, and the first fight crashed in the constructor of `AStarSearch`. `lower()` in `build.py` takes the claim back everywhere but on
the stack; of what is left, only two functions of Scaleform work with aligned instructions where the game does not, on addresses they round themselves. Clang also counts on two pointers being a whole number of elements apart and multiplies by an inverse; `divided()` shifts or divides as Visual C++ does.

**Returned objects as a base class.** Visual C++ lets a function build the object it returns right inside a base class; Clang makes a temporary, copies it bit by bit and
destroys it. Where the source declares a destructor but no copy constructor, that releases what the copy holds. The two constructors of `BSGFxObject` were the only case that mattered.

**Bytes the source calls `bool`.** Visual C++ takes any byte but 0 for true, Clang looks at the lowest bit. Some of these bytes are not a `bool` in the game: the one that
`0x140040b60` reads is the first letter of a mod's name, and with Clang's test Codsworth had no parts and could not be seen. `build.py` turns every such read into a
comparison with 0 before Clang optimizes.

**Linking.** `tools/clang_exe.py` of f4_decomp_exe (branch `clang`) links the Windows objects by address and puts them into a copy of the game's executable:
all 269,826 functions compile, and all but 72 can be used that way. With `--link` it does not patch: `tools/link_exe.py` turns the owner's executable into one object file with the data and the remaining code, and `lld-link` links
that with an object file per source file.
With `--link --data-only` none of the game's code goes in: 269,808 functions come from Clang, and the other 18 (destructors and closures that only the original compiler makes) are used
by nothing. No PDB is needed. `clang/pdb_names.json` holds the names that came from it, `names.json` and `by_hand.json` those that `build/units` lacks, `imports.json` the C++ names that
the game gets from DLLs: Clang must not put such a function into its callers, since inside it there are names the game does not import.
A small program that stands in for the game (calls, globals, thread-local variables, imports,
exceptions, virtual calls, jump tables) runs correctly with its functions replaced this way. 
**In the game:** the executable without the game's code loads a save in Sanctuary, and its dialogue scene looks as it does in the original. Walking, shooting, jumping, the Pip-Boy, quicksave and
quickload work. `WINDOWS_TESTS.md` has the later tests on Windows, with fights and Diamond City.

**Comparison without the game.** `tools/compare_run.py` there runs each function in the game's version and in Clang's with the same made-up memory and arguments.
Of the 269,754 functions 135,896 can be tested so; the others stop early without the running game. About 70 behave differently. Those looked at are effects of the made-up input:
pointers whose distance is no multiple of the element's size, blocks that overlap, padding that is copied or not, variables that a function that does nothing was to set. Made-up input is not what the game passes, so this is a help and no proof.

## How the source is built up, and why it matters for linking

- Almost every function was matched alone. It sits in a namespace named after it (`ns_<function>`) with its own copy of the types it uses. **Two files name the
  same function or global differently**, so an ordinary link cannot work. `build/units/*.json` holds the truth: for each file, the address behind each
  decorated name it defines (`functions`) or uses (`symbols`). Link by address.
- `name__N` from `part()` stands for `name`; `link_check.py` already undoes that.
- The source has code, **not data**. Global variables, constants, vtables and strings mostly live in the owner's executable. The 96 objects needed 510 different
  addresses that only the executable has.
- `f4_decomp_exe` (https://github.com/Yeet-Masta/f4_decomp_exe) links the original compiler's objects by address and patches jumps into a copy of the
  executable, and compares every function with the game. Its `clang_exe.py` does the same for Clang's objects. A byte comparison is impossible there; `compare_run.py`
  runs the functions in both versions instead.

## Suggested order

1. Done: compile and link the Windows target (see above).
2. Play the executable `clang_exe.py --link --data-only` builds, beyond the first scene. `--half`, `--only` and `--skip` switch functions over in groups (without `--data-only`):
   that is how to find the one that breaks.
3. The functions that still behave differently in the comparison.
4. Only then native Linux: `x86_64-pc-windows-msvc-elf` (above) keeps Windows' types, class layout and calls, so the data in `game.obj` and the game's remaining code would fit
   without a conversion. What the game asks Windows for (Direct3D 11, XAudio2, windows, files, the closed DLLs) is the larger part.

Watch for these when it runs:

- **Exceptions:** the game's code uses `__CxxFrameHandler3`. Clang's Windows target writes compatible tables; throwing and catching across both works in the stand-in program.
- **Floating point:** many files use `/fp:fast`. Clang's version is not the same as Microsoft's.
- **Undefined behaviour** that the old compiler left alone. See `SAFE` in `build.py`; try `/Od` or `/O1` for a function that breaks.
- **Hand-written types** give only the fields a function needs. Sizes and offsets can be wrong where the function did not depend on them. A type that is too small
  and lies on the stack is the worst case: a callee writes past it, and Clang's stack has less spare room.
- **`bool` fields** that hold more than 0 and 1 in the game. Clang relies on the two values, the old compiler tests for zero.
- **Thread-local variables** (`etMemContextS` and others) have to use the game's slot. `clang_exe.py` reads the offset from the game's own code and leaves a function out when that is not clear.

For native Linux, more has to be decided, and it is a much larger job:

- `long` is 8 bytes and `wchar_t` 4 on Linux, calls pass arguments in other registers, and vtables and exceptions have another layout. While any data or code comes from
  the game's executable, functions have to keep the Windows conventions. Compiling for the Windows target and loading that from a Linux program avoids most of it.
- Direct3D 11, XAudio2, Win32 and Steam need replacements: DXVK's native build, FAudio, SDL, and Steam's Linux library are the usual ones.
- The game already runs under Proton. A native version is for portability and for being able to change it.

Update this file as things turn out differently.
