#!/usr/bin/env python3
"""Compile the source with Clang (clang-cl) instead of the original compilers. The result is NOT byte-exact and is not
compared with the game.

usage: python3 clang/build.py [--target windows|linux] [--clang PATH] [--only TEXT] [--sample N] [--jobs N] [--out
FOLDER]

Needs Clang (clang or clang-cl; Windows or Linux) and the headers of Visual C++ 2012 (F4_MSVC_ROOT names the folder
tools/get_vs2012.py unpacked; no Wine is needed). It writes Windows objects (x86_64-pc-windows-msvc) on either system.
--target linux writes native Linux objects (x86_64-linux-gnu) with the system's own C and C++ headers; F4_MSVC_ROOT is
only needed for the files that include windows.h or DirectX headers. The files in src/ and include/ are not changed:
each is adapted in a temporary folder first (adapt() says how). When a function does not compile it is left out and the
rest of its file is tried again. Writes clang.json (what compiled, and the first error of each function that did not)
and, with --out, the object files.
"""
import argparse, collections, functools, hashlib, json, os, random, re, shutil, subprocess, sys, tempfile, time
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'clang'), str(ROOT / 'tools')]
KIND = {
    'm128_f32': 'float', 'm128d_f64': 'double', 'm128_u8': 'unsigned char', 'm128_i32': 'int',
    'm128_u32': 'unsigned int', 'm128_u64': 'unsigned __int64', 'm128i_i8': 'char', 'm128i_u8': 'unsigned char',
    'm128i_i16': 'short', 'm128i_u16': 'unsigned short', 'm128i_i32': 'int', 'm128i_u32': 'unsigned int',
    'm128i_i64': '__int64', 'm128i_u64': 'unsigned __int64'
}
MEMBER = re.compile(r'(?<![\w)\].>])((?:\w+(?:\[[^\[\]]*\])?(?:\.|->))*\w+(?:\[[^\[\]]*\])?)\.(m128[di]?_\w+)\b')
# the same on what a function returns, which has no address
RESULT = re.compile(r'(?<![\w)\].>])((?:\w+(?:\[[^\[\]]*\])?(?:\.|->))*\w+\(\))\.(m128[di]?_\w+)(?=\s*\[)')
BLOCK = re.compile(r'(?m)^(?=// @f4 0x)')
ONE = re.compile(r'extern\s+"C"\s+([^{};]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)[^;{}]*|(?:\[[^\]]*\])*))\s*;')
MANY = re.compile(r'extern\s+"C"\s*\{([^{}]*)\}')
EACH = re.compile(r'(?<=[;{\n])\s*([^{};]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)[^;{}]*|(?:\[[^\]]*\])*))\s*;')
SKIP = re.compile(
    r'(?:void|int|char|bool|float|double|long|short|throw|noexcept|__\w*|_Interlocked\w*|_ReadWrite\w*|_mm\w*|u?int(?:8|16|32|64|ptr)_t|errno_t|size_t)$'
)

CLANG = shutil.which('clang-cl') or shutil.which('clang') or 'C:/Program Files/LLVM/bin/clang-cl.exe'
# What the original compiler left alone and Clang would use to drop code: signed overflow, checks of a pointer already
# used, functions without a return, types read as others; and a placement new into a null pointer, which the original
# compiler skips
SAFE = [
    '-fwrapv', '-fno-delete-null-pointer-checks', '-fno-strict-return', '-fno-strict-aliasing', '-fno-finite-loops',
    '-fcheck-new'
]
LOCAL = re.compile(r'(?m)^(  %.* = alloca )(.*), align (\d+)$')
COUNT = re.compile(
    r'(?m)^(  (%[\w.]+) = getelementptr inbounds i8, ptr %[\w.]+, i64 -\d+\n)  %([\w.]+) = load i64, ptr \2, align \d+$(?=\n  %delete\.end)'
)
# what Visual C++'s fast floating point makes of a comparison with something that is not a number: < <= == hold, > >= !=
# do not
ORDER = re.compile(r'(?m)^(  %\S+ = fcmp )(olt|ole|oeq|une)(?= (?:float|double) )')
UNORDERED = dict(olt='ult', ole='ule', oeq='ueq', une='one')
ZERO = re.compile(
    r'(?m)^  call void @llvm\.memset\.p0\.i64\(ptr (?:align \d+ )?(%[\w.$-]+), i8 0, i64 \d+, i1 false\)[^\n]*\n(?=  (?:%\S+ = )?(?:call|invoke) [^\n]*?@"\?\?0[^"\n]*"\(ptr [^,\n]*? \1[,)])'
)
# Clang reads through a reference before it is known to be needed; Visual C++ reads where the source does
PROMISE = re.compile(r' (?:nonnull|dereferenceable(?:_or_null)?\(\d+\))(?=[ ,)])')
COMPARED = re.compile(
    r'(?m)^(  )(%\S+) = call (?:noundef )?i32 @llvm\.x86\.(?:sse|sse2)\.u?comi(lt|le|eq|neq)\.s([sd])\(<\d x (?:float|double)> (%[^\s,]+), <\d x (?:float|double)> (%[^\s,)]+)\)[^\n]*$'
)
EMPTY = re.compile(r'(~\w+\s*\(\s*(?:void\s*)?\)(?:(?!\b(?:class|struct|union|enum|namespace)\b)[^{};()])*(?:\([^{};()]*\)\s*)?\{)\s*(?=\})')
ARRAY = re.compile(r'\b(?:extern|static)\b[^;(){}=]*\[[^;(){}=]*\]\s*(?=;)')
LINE = re.compile(r'(?m)^[ \t]*#[ \t]*line\b')
# part() did not see it: the other one is in a header, or data
CLASH = re.compile(
    r"(?:conflicting types for|(?:re)?declaration of|redefinition of|functions that differ only in their return type cannot be overloaded) ?'(\w+)'"
)


def animation_keys(src, t):
    """Match the four-byte array count consumed by the original DeleteArray callbacks."""
    if not re.fullmatch(
        r'Ni(?:Lin|Bez|Step|TCB)(?:Rot|Pos|Float|Bool|Color)Key(?:\.f4|_Insert|_CreateFromStream)\.cpp', src.name
    ):
        return t

    # The standalone units declare their heap operators at global scope.
    def allocate(m):
        typ, count = m.groups()
        scope = typ if '.f4.' in src.name else ''
        return 'f4_keys<%s>(%s, [](size_t n) { return %s::operator new[](n); })' % (typ, count, scope)

    t = re.sub(r'\bnew (\w+)\[([^\]]+)\]', allocate, t)
    release = 'T::operator delete[](block)' if '.f4.' in src.name else '::operator delete[](block)'
    if src.name == 'NiBezFloatKey.f4.cpp':
        release = 'T::operator delete[](block, sizeof(unsigned) + sizeof(T) * *block)'
    t = re.sub(r'delete\[\] (\w+);', r'f4_free_keys(\1);', t)
    return '''#include <new>
template<class T, class Alloc>
static T* f4_keys(unsigned count, Alloc alloc) {
    static_assert(alignof(T) <= 4, "key array requires a different cookie");
    unsigned* block = static_cast<unsigned*>(alloc(sizeof(unsigned) + sizeof(T) * count));
    if (!block) return nullptr;
    *block = count;
    T* keys = reinterpret_cast<T*>(block + 1);
    for (unsigned i = 0; i < count; ++i) ::new (keys + i) T;
    return keys;
}
template<class T> static void f4_free_keys(T* keys) {
    if (!keys) return;
    unsigned* block = reinterpret_cast<unsigned*>(keys) - 1;
    for (unsigned i = *block; i; --i) keys[i - 1].~T();
    %s;
}
''' % release + t


def adapt(t):
    """Clang's vector types have no member arrays, and shifting -1 is not a constant expression for it. It drops the
    functions of an unnamed namespace that the file does not call, so the namespace gets a name; clang/link_check.py and
    f4_decomp_exe know it. It takes any array of 16 bytes or more to lie at a multiple of 16,
    which is not so in the game."""
    t = ARRAY.sub(
        lambda m: m.group() if 'align' in m.group() and re.search(
            r'\balign\(|\baligned\(', m.group()
        ) else m.group() + ' __attribute__((aligned(1)))',
        t
    )
    t = re.sub(r'\bnamespace(\s*)\{', r'inline namespace f4_unnamed\1{', t)
    # Clang does not set the table of an object whose destructor is empty. The game does, and some of its code goes on
    # with the object
    t = EMPTY.sub(r'\1 (void)0; ', t)
    # The MSVC matching sources return a reference to a temporary key.
    # Clang can then discard the entire update of the streamer's first node.
    t = t.replace('static const StreamRequestKey& GetKey(StreamRequest* apReq)',
                  'static StreamRequestKey GetKey(StreamRequest* apReq)')
    t = MEMBER.sub(lambda m: '((%s*)&%s)' % (KIND[m.group(2)], m.group(1)) if m.group(2) in KIND else m.group(), t)
    t = RESULT.sub(
        lambda m: '((%s __attribute__((__vector_size__(16))))%s)' % (
            KIND[m.group(2)], m.group(1)
        ) if m.group(2) in KIND else m.group(),
        t
    )
    t = re.sub(r'\.(?:m128_f32|m128d_f64)(?=\s*\[)', '', t)
    t = re.sub(r'\(-1 << (\w+)\)', r'((int)(~0u << \1))', t)
    return re.sub(r'~\(-1 << \(([^()]+)\)\)', r'((1 << (\1)) - 1)', t)


TEMPLATE = re.compile(r'<[^<>]*>')


def locals_(m):
    """A variable on the stack, in the intermediate code. Stand-ins for a class are sometimes too small, or not aligned
    as the class is, for the function they are passed to. In the original's stack there was room behind them and they
    lay on 16 often enough. So arrays and classes get 16 and 32 bytes behind them, others 8. What is not passed on is
    optimized as before."""
    kind, align = m.group(2), int(m.group(3))
    depth = 0
    for c in kind:
        depth += (c in '[{<(') - (c in ']}>)')
        # a number of them, which is only known when it runs
        if c == ',' and not depth:
            return m.group()
    whole = kind[0] in '[{%<' and not re.match(r'<\d+ x ', kind)
    return '%s{ %s, [%d x i8] }, align %d' % (m.group(1), kind, 32 if whole else 8, max(align, 16 if whole else 8))


HIDE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
ATTR = r'(?:(?:__declspec\s*\((?:[^()]|\([^()]*\))*\)|alignas\s*\([^()]*\)|__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\))\s*)*'


def unaligned(code):
    """Clang takes every array of 16 bytes or more to be aligned to 16. The game's are where Visual C++ put them, so
    this takes the claim back, both where such an array is declared and where it is used."""
    arrays = set()

    def one(m):
        arrays.add(m.group(2))
        return m.group(1) + '8'

    code = re.sub(r'(?m)^((@"[^"\n]*"|@[-\w$.]+) = external [^\n]*?\[\d+ x [^\n]*\], align )(?:16|32)\b', one, code)
    if not arrays:
        return code
    inside = r'(?:getelementptr [^\n()]*\([^\n()]*?)?(@"[^"\n]*"|@[-\w$.]+)'
    # as an argument
    code = re.sub(
        r'\balign (?:16|32) (?=%s)' % inside, lambda m: 'align 8 ' if m.group(1) in arrays else m.group(), code
    )
    code = re.sub(
        r'(?m)^(  [^\n]*?\b(?:load|store) [^\n]*?\bptr %s[^\n]*?, align )(?:16|32)\b' % inside,
        lambda m: m.group(1) + '8' if m.group(2) in arrays else m.group(), code
    )
    return re.sub(r'\bcall align (?:16|32) (ptr @llvm\.threadlocal\.address\.p0\()', r'call align 8 \1', code)


CLAIM = re.compile(r'\balign (?:16|32|64|128)\b')
KEPT = re.compile(
    r'@|\s*(?:%(?:"[^"]*"|[-\w$.]+) = )?(?:alloca|atomicrmw|cmpxchg|(?:load|store) atomic)\b|module asm|!|attributes '
)


def lower(code):
    """An object whose class asks for 16 bytes is not always aligned: the game's allocator is often only asked for 8.
    Visual C++ counts on it only where it works on a value in memory, and copies even SSE values with movups in places;
    Clang counts on it for every member next to each other. So only what is on the stack keeps the claim. On memory that
    is aligned movups takes no longer."""
    return '\n'.join(
        x if 'align ' not in x or KEPT.match(x) or ' asm ' in x or '!nontemporal' in x else re.sub(
            r', !align !\d+', '', CLAIM.sub('align 8', x)
        )
        for x in code.split('\n')
    )


EXACT = re.compile(r'\bsdiv exact (i64|i32) (\S+), (\d+)(?=,|$)', re.M)


def divided(m):
    """How many elements lie between two pointers. Clang counts on there being no rest and multiplies by an inverse,
    which gives a huge number if there is one; Visual C++ shifts or divides."""
    n = int(m.group(3))
    t, x = m.group(1, 2)
    return 'ashr %s %s, %d' % (t, x, n.bit_length() - 1) if n & (n - 1) == 0 else 'sdiv %s %s, %d' % (t, x, n)


@functools.lru_cache(None)
# by names.py
def FOUND():
    p = ROOT / 'clang/names.json'
    return json.loads(p.read_text()) if p.exists() else {}


@functools.lru_cache(None)
# the functions with C++ names that the game gets from a DLL
def IMPORTED():
    return set(json.loads((ROOT / 'clang/imports.json').read_text()))


def mend_code(path, u, facts):
    """Mends a file of intermediate code; returns what calls.py said. This is most of the work here, so it runs in
    processes of its own."""
    import bools, calls
    code = bools.fix(spelled(path.read_bytes().decode('latin-1'), {f['symbol'] for f in u['functions']}, u['symbols']))
    said = set()
    code = calls.unwinding(code, u, FOUND().get(u.get('source'), {}), lambda *x: said.add(x))
    code = calls.fix(code, u, facts or dict(needs={}, calls={}, results={}), lambda *x: said.add(x))
    # Visual C++ writes and reads the number of elements in front of an array as an int; the rest of its place is not
    # set
    code = COUNT.sub(r'\1  %f4n.\3 = load i32, ptr \2, align 4\n  %\3 = sext i32 %f4n.\3 to i64', code)
    code = unaligned(code)
    code = lower(code)
    code = EXACT.sub(divided, code)
    code = PROMISE.sub('', code)
    code = WHOLE.sub(whole, code)
    code = compared(code)
    if '/fp:fast' in u.get('flags', ()):
        code = fast(code, {f['symbol'] for f in u['functions']})
    # where the source makes an object with (), Visual C++ calls its constructor and nothing else; Clang first sets all
    # of it to 0, also what a base class was just made in
    code = ZERO.sub('', code)
    # what the game calls in a DLL is not put into its callers: inside there are names that the game does not import
    code = re.sub(
        r'(?m)^define available_externally [^\n]*?@("[^"\n]*"|[-\w$.]+)\([^\n]*$',
        lambda m: re.sub(
            r' (?=#\d+)', ' noinline ', m.group(), count=1
        ) if calls.bare(m.group(1)) in IMPORTED() else m.group(),
        code
    )
    own = {f['symbol'] for f in u['functions']}
    # a function with a place of its own in the game stays, even where every use of it was inlined
    code = re.sub(
        r'(?m)^define linkonce_odr (?=[^\n]*?@("[^"\n]*"|[-\w$.]+)\()',
        lambda m: 'define weak_odr ' if calls.bare(m.group(1)) in own else m.group(), code
    )
    code = re.sub(
        r'(?m)^define internal (?=[^\n]*?@("[^"\n]*"|[-\w$.]+)\()',
        lambda m: 'define ' if calls.bare(m.group(1)) in own else m.group(), code
    )
    path.write_bytes(LOCAL.sub(locals_, processors(code)).encode('latin-1'))
    return said


PLAIN = '"target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87"'
MORE = PLAIN[:-1] + ',+popcnt,+sse3,+ssse3"'
NEWER = re.compile(r'@llvm\.(?:x86\.(?:sse3|ssse3|sse41|sse42)\.|ctpop\.)')
BODY = re.compile(r'(?m)^define [^\n]*?@("[^"\n]*"|[-\w$.]+)\([^\n]*\n(?:[^}\n][^\n]*\n|\n)*\}')


def processors(code):
    """The game runs on every 64-bit processor: only what it calls after it asked the processor uses the newer
    instructions, and what they are written for says so by name. Clang has to be told to take them at all, and then uses
    them everywhere. Here they go again from every function that does not ask for one itself."""
    code = re.sub(r'"target-features"="[^"]*"', lambda m: PLAIN, code)
    if not NEWER.search(re.sub(r'(?m)^declare [^\n]*', '', code)):
        return code
    group = dict(re.findall(r'(?m)^attributes #(\d+) = (\{[^\n]*\})', code))
    found = {m.group(1): m.group() for m in BODY.finditer(code)}
    need = {n for n, x in found.items() if NEWER.search(x)}
    first = {n: x[:x.index('\n')] for n, x in found.items()}
    number = {n: m.group(1) for n, x in first.items() if (m := re.search(r' #(\d+)(?= |$)', x))}
    always = {n for n in found if re.search(r'\balwaysinline\b', first[n] + group.get(number.get(n), ''))}
    uses = {n: set(re.findall(r'@("[^"\n]*"|[-\w$.]+)\(', x[len(first[n]):])) & always for n, x in found.items()}
    # what goes into its callers whatever they are
    while more := {n for n, x in uses.items() if n not in need and x & need}:
        need |= more
    need &= set(number)
    top = 1 + max(map(int, group))
    code = BODY.sub(
        lambda m: re.sub(
            r' #(\d+)(?= |$)', lambda k: ' #%d' % (top + int(k.group(1))), first[m.group(1)], count=1
        ) + m.group()[len(first[m.group(1)]):] if m.group(1) in need else m.group(),
        code
    )
    more = MORE[:-1] + ',+sse4.1"' if '@llvm.x86.sse41.' in code else MORE
    return (
        code.rstrip('\n') + '\n'
        + ''.join(
            'attributes #%d = %s\n' % (top + int(n), group[n].replace(PLAIN, more))
            for n in sorted({number[n] for n in need})
        )
    )


WHOLE = re.compile(
    r'(?m)^(\s*)(%(?:"[^"\n]*"|[-\w$.]+)) = fpto(?:ui (float|double) (\S+) to i(8|16|32)|si (float|double) (\S+) to i(8|16))(?=,|$)'
)


def whole(m):
    """What a small or unsigned number gets of a float that does not fit is up to the compiler. Visual C++ makes an int
    of it, or 64 bits for an unsigned number, and takes the lowest part."""
    pad, r = m.group(1, 2)
    t, v, n = m.group(3, 4, 5) if m.group(3) else m.group(6, 7, 8)
    w = 'i64' if m.group(3) else 'i32'
    q = '%%f4i.%d' % m.start()
    return '%s%s = fptosi %s %s to %s\n%s%s = trunc %s %s to i%s' % (pad, q, t, v, w, pad, r, w, q, n)


def fast(code, own):
    """/fp:fast: < <= == hold for something that is not a number, where the program branches on them. < and <= that a
    function returns are turned around and do not."""
    import calls
    given = set()
    for m in BODY.finditer(code):
        if calls.bare(m.group(1)) not in own:
            continue
        for b in re.finditer(
            r'(?m)^  (%\S+) = fcmp ol[te] [^\n]*\n((?:  (?!br |switch |%\S+ = fcmp )[^\n]*\n)*?)(?=  ret |  store i8 \S+, ptr %retval\b)([^\n]*)',
            m.group()
        ):
            r = b.group(1)
            z = re.search(r'(?m)^  (%%\S+) = zext i1 %s to i8$' % re.escape(r), b.group(2))
            end = z.group(1) if z else r
            if re.search(r' i[18] %s(?![-\w$.])' % re.escape(end), b.group(3)):
                given.add(m.start() + b.start())
    return ORDER.sub(lambda m: m.group() if m.start() in given else m.group(1) + UNORDERED[m.group(2)], code)


def compared(code):
    """_mm_comilt_ss and the others: with something that is not a number, Visual C++'s < <= == hold and != does not.
    Clang has it the other way around."""

    def one(m):
        pad, r, how, kind, a, b = m.groups()
        t = 'float' if kind == 's' else 'double'
        v = '<4 x float>' if kind == 's' else '<2 x double>'
        n = '%f4o.' + str(m.start())
        order = dict(lt='ult', le='ule', eq='ueq', neq='one')[how]
        return '\n'.join(
            pad + x
            for x in (
                '%s.a = extractelement %s %s, i32 0' % (n, v, a), '%s.b = extractelement %s %s, i32 0' % (n, v, b),
                '%s.c = fcmp %s %s %s.a, %s.b' % (n, order, t, n, n), '%s = zext i1 %s.c to i32' % (r, n)
            )
        )

    return COMPARED.sub(one, code)


def spelled(code, own, symbols):
    """Clang spells the names of some functions differently, such as one with a lambda or a reference among its template
    arguments. Gives them the name that the game's has, where only one function of the file can be meant."""
    import calls

    def key(n):
        return (
            n[:n.find('@') + 1] or n, frozenset(re.findall(r'@(ns_\w+)@@', n + '@')),
            re.sub(r'\?0x\w+|<\w+>', '', n[1:].split('@')[1] if n.count('@') > 1 else '')
        )

    there = {calls.bare(m.group(2)) for m in map(calls.DEFINE.match, code.split('\n')) if m}
    extra = [n for n in there - own if n not in symbols and n[:4] not in ('??_7', '??_R')]
    lost = [n for n in own - there if n[0] == '?' and n[:3] != '??_']
    found = {}
    for n in lost:
        like = [x for x in extra if key(x) == key(n)]
        if len(like) == 1 and sum(key(x) == key(n) for x in lost) == 1:
            found[like[0]] = n
    if not found:
        return code
    return re.sub(r'(?<=[@$])"([^"\n]*)"', lambda m: '"%s"' % found.get(m.group(1), m.group(1)), code)


def inlined(code, names):
    """Intermediate code in which these functions have to go into their callers"""
    import calls

    def one(m):
        return (
            re.sub(r' (?=#\d+)', ' alwaysinline ', m.group(), count=1) if calls.bare(m.group(1)) in names else m.group()
        )

    return re.sub(r'(?m)^define [^\n]*?@("[^"\n]*"|[-\w$.]+)\([^\n]*$', one, code)


def closing(t, i):
    """Where the brace that opens before i closes; t is without comments and strings."""
    depth = 1
    for m in re.compile(r'[{}]').finditer(t, i):
        depth += 1 if m.group() == '{' else -1
        if not depth:
            return m.start()
    return len(t)


SEEN_THROUGH = re.compile(r'\b(?:extern|namespace(?:\s+f4_unnamed)?)\s*$')


def top_level(t):
    """The spans of t that no braces are around, but for those of extern "C" and of unnamed namespaces; t is without comments and strings."""
    out = []
    start = 0
    stack = []
    for m in re.finditer(r'[{}]', t):
        if m.group() == '{':
            linkage = SEEN_THROUGH.search(t[max(0, m.start() - 40):m.start()]) is not None
            if not linkage and all(stack):
                out.append((start, m.end()))
            stack.append(linkage)
        elif stack and not stack.pop() and all(stack):
            start = m.end()
    return out + [(start, len(t))] if all(stack) else out


def based(text, names):
    """Puts the table pointer of these classes into a base class of their own (layouts.py says why). The base declares
    the class's first virtual function, so the order of the table stays as it is. A class that is not in the text is
    passed over. A name without :: is a class outside all namespaces, not one of the same name in some block."""
    for name in names:
        t = HIDE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group()), text)
        *outer, own = name.split('::')
        spans = [(0, len(t))] if outer else top_level(t)
        for x in outer:
            spans = [
                (m.end(), closing(t, m.end())) for a, b in spans
                for m in re.compile(
                    r'\b(?:namespace\s+%s|(?:class|struct)\s+%s%s\b[^;{}()]*?)\s*\{' % (x, ATTR, x)
                ).finditer(t, a, b)
            ]
        find = re.compile(
            r'(?:\btemplate\s*<([^{};]*?)>\s*)?\b(class|struct)\s+%s%s\s*(:(?!:)[^;{}]*)?\{' % (ATTR, re.escape(own))
        )
        edits = []
        for m in {
            m.start(): m for a, b in spans for m in find.finditer(t, a, b)
            if '{' not in t[a:m.start()] or closing(t, a) >= m.start()
        }.values():
            # the class's own declarations, without what is inside braces
            i = m.end()
            end = closing(t, i)
            flat = list(t[i:end])
            depth = 0
            for k, c in enumerate(flat):
                if c == '{':
                    depth += 1
                    flat[k] = ';' if depth == 1 else ' '
                elif c == '}':
                    depth -= 1
                    flat[k] = ' '
                elif depth and c != '\n':
                    flat[k] = ' '
            virtual = [re.sub(r'\s+', ' ', v.group()).strip() for v in re.finditer(r'\bvirtual\b[^;]*', ''.join(flat))]
            if not virtual or 'f4vf_' + own in (m.group(3) or ''):
                continue
            # of several with one name the last comes first
            word = lambda v: (re.search(r'(~?\s*\w+|operator[^\w\s]+|operator \w+[ *]*)\s*\(', v) or [''])[0]
            first = [v for v in virtual if word(v) == word(virtual[0])][-1]
            first = re.sub(r'\s*=\s*0$', '', re.sub(r'\b(?:override|final)\b', '', first)).strip()
            base = 'f4vf_' + own
            args = ''
            if m.group(1):
                args = '<%s>' % ', '.join(
                    re.sub(r'=.*', '', x).split()[-1] for x in TEMPLATE.sub('', m.group(1)).split(',')
                )
            body = 'virtual ~%s() {}' % base if '~' in word(first) else first + ' = 0;'
            head = 'template <%s> ' % re.sub(r'\s+', ' ', re.sub(r'\s*=[^,<>]*', '', m.group(1))) if m.group(1) else ''
            edits.append(
                (
                    m.start(), m.start(),
                    '%s%s %s; %sstruct __declspec(novtable) %s { %s }; ' % (head, m.group(2), own, head, base, body)
                )
            )
            edits.append(
                (m.start(3) + 1, m.start(3) + 1, ' public %s%s,' % (base, args)) if m.group(3)
                else (m.end() - 1, m.end() - 1, ': public %s%s ' % (base, args))
            )
        for a, b, x in sorted(edits, reverse=True):
            text = text[:a] + x + text[b:]
    return text


def text_of(path):
    """A source file with plain line ends, as a checkout on Windows may not have them. Clang counts a \r that something
    was put behind as a line of its own."""
    return path.read_bytes().decode('latin-1').replace('\r\n', '\n')


def before(t, i):
    """Where the expression that ends before i starts: names joined by . -> and ::, with their brackets; None when it
    does not end in a name, an index or a cast to a reference."""
    if not re.search(r'[\w\]]\s*$|\b\w+_cast\s*<[^<>()]*&\s*>\s*\([^()]*\)\s*$', t[max(0, i - 200):i]):
        return None
    while True:
        while t[i - 1].isspace():
            i -= 1
        while t[i - 1] in ')]':   # the brackets, and after them the name in front
            depth = 0
            while True:
                i -= 1
                depth += (t[i] in ')]') - (t[i] in '([')
                if not depth:
                    break
            # in front of these there can be a cast: (float)(a)->b
            if t[i] == '(':
                break
        if t[i - 1] == '>' and t[i - 2] != '-':   # static_cast<A*>(b)
            depth = 0
            while True:
                i -= 1
                depth += (t[i] == '>') - (t[i] == '<')
                if not depth:
                    break
        n = re.search(r'\w*$', t[max(0, i - 200):i]).group()
        i -= len(n)
        if n in ('return', 'if', 'while', 'case', 'else', 'throw'):
            return i + len(n) + (t[i + len(n)] == ' ')
        m = re.search(r'(?:\.|->|::)\s*$', t[max(0, i - 40):i])
        if not m:
            return i
        i -= len(m.group())


def through(text, facts):
    """Calls through the object's own table that Clang would settle by itself (calls.py's through() says why):
    (&(a.b))->f() leaves a.b's class open. facts: {place: [method]}"""
    parts = re.split(r'(?m)^(?=// @f4 0x)', text)
    for k, p in enumerate(parts):
        names = {
            n for place, own in facts.items() if place == '*' or re.search(r'\b%s\b' % place, p) or len(parts) == 1
            for n in own
        }
        if not names:
            continue
        flat = HIDE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group()), p)
        for m in sorted(re.finditer(r'\.\s*(?:%s)\s*\(' % '|'.join(sorted(names)), flat), key=lambda m: -m.start()):
            i = before(flat, m.start())
            if i is not None and i < m.start():
                p = p[:i] + '(&(' + p[i:m.start()] + '))->' + p[m.start() + 1:]
        parts[k] = p
    return ''.join(parts)


def headers(root, inc, system, facts):
    """The headers with what Clang needs, for the Windows target."""
    for p in system:   # Clang makes the common type of two long longs a reference
        if (p / 'type_traits').is_file():
            t = (p / 'type_traits').read_text('latin-1')
            (inc / 'type_traits').parent.mkdir(parents=True, exist_ok=True)
            (inc / 'type_traits').write_text(
                re.sub(
                    r'typedef (decltype\(_Always_false<_Ty0>::value\s*\? declval<_Ty0>\(\) : declval<_Ty1>\(\)\)) type;',
                    r'typedef typename remove_reference<\1>::type type;', t
                ),
                'latin-1'
            )
    for p in system[-1].glob('DirectX*'):
        q = inc / p.name
        q.parent.mkdir(parents=True, exist_ok=True)
        q.write_bytes(directx(p.read_bytes().decode('latin-1')).encode('latin-1'))
    for p in (root / 'include').rglob('*'):
        if p.is_file():
            q = inc / p.relative_to(root / 'include')
            q.parent.mkdir(parents=True, exist_ok=True)
            q.write_bytes(
                adapt(
                    based(text_of(p), facts.get(p.relative_to(root).as_posix(), []))
                ).encode('latin-1')
            )


TOKEN = re.compile(
    r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|\b(?:long\s+long(?:\s+int)?|__int64|long\s+double|long(?:\s+int)?)\b|(?<![\w.])(0[xX][0-9a-fA-F]+|\d+)([uU]?)(i64|I64|ll|LL|l|L)\b',
    re.S
)

WIDE = re.compile(
    r'\b(_Interlocked(?:CompareExchange|Exchange|ExchangeAdd|Increment|Decrement|And|Or|Xor)64|_InterlockedCompareExchange128|_BitScan(?:Forward|Reverse)64|__rdtsc|__u?mulh|_u?mul128|__shift(?:left|right)128|__readgsqword|__(?:stos|movs)q)\b'
)


def widths(t):
    """Windows types for native Linux: long is 4 bytes, long double is double, and __int64 is the type of size_t and
    int64_t (long there)."""

    def one(m):
        w = m.group()
        if m.group(1):
            return m.group(1) + m.group(2) + ('' if m.group(3) in 'lL' else 'L')
        if w[0] in '"\'/':
            return w
        w = w.split()
        new = 'double' if 'double' in w else 'long' if w[0] == '__int64' or w[1:2] == ['long'] else 'int'
        return new + '\n' * m.group().count('\n')

    return WIDE.sub(r'f4\1', TOKEN.sub(one, t))   # clang/linux/wide.h


FORWARD = re.compile(r'\benum\s+(\w+)\s*;')


def enums(t, known=()):
    """Visual C++ gives every enum the type int, so one can be used before its values are known. Say so for those that
    are declared ahead."""
    names = set(FORWARD.findall(t)) | set(known)
    return re.sub(
        r'\benum(\s+)(\w+)(\s*[;{])', lambda m: 'enum%s%s : int%s' % m.groups() if m.group(2) in names else m.group(), t
    )


# Linux puts a derived class's first members into the padding at the end of its base, which Visual C++ leaves alone: the
# padding gets a name
TAIL = [
    (
        'unsigned short m_contactCacheLinearTim;   // 0x60',
        'unsigned short m_contactCacheLinearTim; unsigned char f4_tail[14];'
    ),
    (
        'hkRefCountedProperties* m_properties;   // 0x20',
        'hkRefCountedProperties* m_properties; unsigned char f4_shape_tail[8];'
    ),
    (
        'hkRelArray<hkcdVertex> m_vertices;   // 0x30',
        'hkRelArray<hkcdVertex> m_vertices; unsigned char f4_convex_tail[12];'
    ),
]


def directx(t):
    """DirectXMath gives XMVECTOR operators; to Clang that is a vector type, which has them already and cannot get
    others."""
    return re.sub(
        r'(?ms)^(?:XMVECTOR&?\s+operator[^;{}]*;|inline XMVECTOR&? operator.*?^\})',
        lambda m: '\n' * m.group().count('\n'), adapt(t)
    )


def linux_sdk(kit, vc, to):
    """The Windows SDK's headers with the same types, for the files that include windows.h; still a stand-in: nothing
    implements what they declare."""
    for d in [*kit, vc]:
        for p in d.iterdir():
            if p.suffix.lower() in ('.h', '.inl') and (d != vc or p.name.lower() in ('sal.h', 'concurrencysal.h')):
                q = to / d.name / p.name
                q.parent.mkdir(parents=True, exist_ok=True)
                t = re.sub(r'(?m)^(\s*#\s*define\s+)__null\b', r'\1__sal_null', p.read_bytes().decode('latin-1'))
                # the C library has its own
                if p.name.lower().startswith(('winsock', 'ws2')):
                    t = re.sub(r'\b(u_long|socklen_t|fd_set|timeval|select|gethostname)\b', r'win_\1', t)
                t = re.sub(r'\b__(in|out|inout)\b', r'__sal_\1', t)   # names the Linux C++ library uses
                t = widths(directx(t) if p.name.startswith('DirectX') else t)
                q.write_bytes(('#include "sdk_begin.h"\n%s\n#include "sdk_end.h"\n' % t).encode('latin-1'))
    return [to / d.name for d in [*reversed(kit), vc]]


def absent(ll, u):
    """The functions of a file that Clang left out of its code, save those that it makes by itself"""
    import calls
    code = spelled(ll.read_text(encoding='latin-1'), {f['symbol'] for f in u['functions']}, u['symbols'])
    there = {calls.bare(x) for x in re.findall(r'(?m)^define [^\n]*?@("[^"\n]*"|[-\w$.]+)\(', code)}
    return [
        f['symbol'] for f in u['functions']
        if f['symbol'] not in there and not f['symbol'].startswith(('??_E', '??_G', '??_F'))
    ]


def only(whole, ll, u):
    """Takes out of the code of a whole file what Clang would have left out, save the file's own functions and what they
    need."""
    FUNCTION = re.compile(r'(?ms)^define [^\n]*?@("[^"\n]*"|[-\w$.]+)\(.*?^}\n')
    text = whole.read_text(encoding='latin-1')
    body = {m.group(1): m.group() for m in FUNCTION.finditer(text)}
    import calls
    own = {f['symbol'] for f in u['functions']}
    plain = {
        calls.bare(n)
        for n in re.findall(r'(?m)^define [^\n]*?@("[^"\n]*"|[-\w$.]+)\(', spelled(text, own, u['symbols']))
    } & own
    names = dict(zip(re.findall(r'(?m)^define [^\n]*?@("[^"\n]*"|[-\w$.]+)\(', spelled(text, own, u['symbols'])), body))
    keep = (
        {n for x, n in names.items() if calls.bare(x) in plain}
        | {m.group(1) for m in FUNCTION.finditer(ll.read_text(encoding='latin-1'))} & body.keys()
    )
    todo = [body[n] for n in keep] + [FUNCTION.sub('', text)]
    while todo:
        for n in set(re.findall(r'@("[^"\n]*"|[-\w$.]+)', todo.pop())) & body.keys() - keep:
            keep.add(n)
            todo.append(body[n])
    whole.write_bytes(FUNCTION.sub(lambda m: m.group() if m.group(1) in keep else '', text).encode('latin-1'))


def windows_flags(flags):
    """Clang's fast floating point goes further than Visual C++'s: it takes the processor's approximate square roots,
    which make something else of infinity. What is left of Visual C++'s is how it compares, which mend_code does."""
    return [y for x in flags for y in (['/fp:precise', '/clang:-fno-math-errno'] if x == '/fp:fast' else [x])]


def linux_flags(flags):
    """The unit's Visual C++ options for the ordinary Clang driver. Undefined behaviour the old compiler left alone
    stays defined."""
    out = ['-x', 'c'] if '/TC' in flags else ['-x', 'c++', '-std=c++14']
    level = [f for f in flags if f in ('/O2', '/Ox', '/O1', '/Od')]
    out.append({'/O1': '-Os', '/Od': '-O0'}.get(level[-1], '-O2') if level else '-O0')
    out += ['-D' + f[2:] for f in flags if f.startswith('/D')]
    if '/GR-' in flags:
        out.append('-fno-rtti')
    if '/fp:fast' in flags:
        out.append('-ffp-model=fast')
    return out + ['-fno-strict-aliasing', '-fwrapv', '-fno-delete-null-pointer-checks']


# What Visual C++ 2012 takes and Clang does not, by Clang's message: (message, what to find in the line it points to,
# what to put there)
MEND = [(re.compile(a), re.compile(b), c) for a, b, c in [
    (r"expected '\(' for function-style cast", r'\b((?:un)?signed\s+(?:int|char|short|long|__int64))\s*\(', r'(\1)('),
    (r"expected '\)'", r'\b((?:un)?signed\s+(?:int|char|short|long|__int64))\s*\(', r'(\1)('),
    (r'exception specifications are not allowed', r'\bthrow\s*\([^()]*\)', ''),
    (r"missing 'template' keyword|reference to non-static member function must be called", r'(\.|->)(?!template\b)(\w+)<(?=[\w:, *()]+>\s*\()', r'\1template \2<'),
    (r'ordered comparison between pointer and zero', r'\b(\w+) > 0\b', r'\1 != 0'),
    (r"reinterpret_cast from 'const void \*' to .* casts away", r'\breinterpret_cast<([^<>]+)>\(', r'(\1)('),
    (r'non-const lvalue reference to type .* cannot bind to a temporary', r'\bstatic_cast<([^<>]+&)>\((?!f4_lvalue)', r'static_cast<\1>(f4_lvalue()->*'),
    (r'no matching (?:member )?function for call|non-const lvalue reference to type .* cannot bind to a temporary', r'(?<=[(,])(\s*)(?!f4_lvalue)([A-Z]\w*\(\))(?=\s*[,)])', r'\1f4_lvalue()->*\2'),
    (r"called object type .* is not a function", r'(\([\w:]+\)|\([\w\s*]+\(\*\)\([^()]*\)\))\(((?:[\w.]|->)+(?:\[[^\[\]]*\])?)\)\(', r'(\1(\2))('),
    (r"assigning to 'void \*' from", r'([^=!<>]=\s*)(?=[&"])', r'\1(void *)'),
    (r'C-style cast from rvalue to reference type', r'(\([\w:]+&\))(\w+\()', r'\1f4_lvalue()->*\2'),
    (r"no member named '(.*)::(\w+)' in", r'\bthis->(\w+)::\1\(\)', r'new ((void *)this) \1()'),
    (r'case value is not a constant expression', r'\bcase \(\w+\)(0x[0-9a-fA-F]+):', r'case \1:'),
    (r".*'double \(double\)", r'(?<![\w.>])(y[01n]|j[01n])\b(?!\s*\()', r'this->\1'),
    (r".*member '?(?:named )?'AddRef'", r'\b(\w+\.pObject)->AddRef\(\)', r'f4_added(\1, 0)'),   # copying a smart pointer that is only made in place. If it is copied after all, the name cannot be linked
    (r'explicit specialization of .* after instantiation', r'^\s*template\s*<>\s*__declspec\(dllimport\)[^{}]*;', ''),
    (r'enumeration previously declared with fixed underlying type', r'\benum (\w+)(?=\s*(?:\{|$))', r'enum \1 : int'),
    (r"expected ';' after expression", r'^(\s*)(?=\w+<[\w, ]+>::\w+ \w+;)', r'\1typename '),
    (r"typedef '__m128' cannot be referenced with the 'union' specifier", r'\bunion (?=__m128\b)', ''),
    (r"use of undeclared identifier 'NULL'", r'\bNULL\b', '0'),
    (r'expression is not an integral constant expression', r'\(\(1 << (\w+)\) - 1\) << (\w+)', r'(int)(((1u << \1) - 1) << \2)'),
    (r'definition of variable with array type needs an explicit size', r'^(\s*)(?!extern)(.*\[\]\s*;)', r'\1extern \2'),
]]
ATOMIC = re.compile(
    r'(?:extern\s+"C"\s+)?(?:__declspec\(\w+\)\s+)?([A-Za-z_][\w\s*]*?)\s*(?:\b__cdecl\s+)?\b((?:f4)?_Interlocked(?!\w*Pointer|\w*128)\w+)\s*\(([^(){};]*)\)\s*;'
)
# what the game's global new and delete do
ENGINE = re.compile(r'\bAllocate\(\s*\w+\s*,\s*0\s*,\s*false\s*\)|\bDeallocate\(\s*\w+\s*,\s*false\s*\)')
USES = {'new': re.compile(r'(?<!operator )\bnew\s+(?!\()'), 'delete': re.compile(r'(?<!operator )\bdelete\b')}
# These two wrappers forward to the global operators at 0x1400030d0 and
# 0x140003110. Only accept an unchanged argument and no other statements.
GLOBAL_WRAPPER = {
    'new': re.compile(
        r'operator\s+new\s*\(\s*size_t\s+(\w+)\s*\)\s*\{\s*return\s+AllocateDefaultAlignedBytes\(\1\);\s*\}'
    ),
    'delete': re.compile(
        r'operator\s+delete\s*\(\s*void\s*\*\s*(\w+)\s*\)\s*\{\s*FreeDefaultAlignedAllocation\(\1\);\s*\}'
    ),
}


def errors(text):
    """Clang's errors: file, line, message, column, and the notes that follow."""
    return re.finditer(
        r'(?ms)^([^\n]*?)\((\d+)(?=[,)])(?=(?:,\d+)?\)\s*: (?:fatal )?error: ([^\n]*)$)(?:,(\d+))?\)((?:(?!^[^\n]*\(\d+(?:,\d+)?\)\s*: (?:fatal )?error: |^\d+ errors? generated)[^\n]*\n)*)',
        text
    )


def argument(row, at):
    """The start and end of the function argument (or initializer) that column `at` is in, or None."""
    flat = list(row)
    for _ in range(4):   # template arguments hold commas that separate nothing
        for m in re.finditer(r'(?<=\w)<[\w:,\s*&\0]*>', ''.join(flat)):
            flat[m.start():m.end()] = '\0' * (m.end() - m.start())
    lo = at
    depth = 0
    while lo > 0 and not (depth == 0 and flat[lo - 1] in '(,'):
        depth += {')': 1, ']': 1, '}': 1, '(': -1, '[': -1, '{': -1}.get(flat[lo - 1], 0)
        lo -= 1
    hi = at
    depth = 0
    while hi < len(flat) and not (depth == 0 and flat[hi] in '),;'):
        depth += {'(': 1, '[': 1, '{': 1, ')': -1, ']': -1, '}': -1}.get(flat[hi], 0)
        hi += 1
    return (lo, hi) if 0 < lo < hi < len(flat) else None


def operand(row, end):
    """Where the postfix expression that ends at `end` starts."""
    i = end
    while i > 0:
        c = row[i - 1]
        if c in ')]>' and not row[:i].endswith('->'):
            depth = 0
            while i > 0:
                i -= 1
                depth += {')': 1, ']': 1, '>': 1, '(': -1, '[': -1, '<': -1}.get(row[i], 0)
                if not depth:
                    break
        elif c.isalnum() or c in '_.:' :
            i -= 1
        elif row[:i].endswith('->'):
            i -= 2
        else:
            break
    return i


def outside(rows, k):
    """Takes the declaration around line k out of the namespaces it stands in: they close before it and open again after
    it."""
    a = k
    while a and rows[a - 1].strip() and not re.search(r'[;{}]\s*(//.*)?$|^\s*(//|#)|\*/\s*$', rows[a - 1]):
        a -= 1
    names = []
    bare = lambda x: re.sub(r'//.*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', '', x)
    for x in rows[:a]:
        for m in re.finditer(r'((?:inline )?namespace\s+[\w:]+\s*)?\{|\}', bare(x)):
            if m.group() == '}':
                names and names.pop()
            else:
                names.append(m.group(1))
    if not names or None in names or any('::' in x for x in names):
        return None
    b = a
    depth = 0
    seen = False
    while b < len(rows):
        x = bare(rows[b])
        depth += x.count('{') - x.count('}')
        seen |= '{' in x or ';' in x
        if seen and depth <= 0:
            break
        b += 1
    else:
        return None
    full = '::'.join(re.sub(r'inline |namespace|\s', '', x) for x in names)
    rows[a] = '} ' * len(names) + 'using namespace %s; ' % full + rows[a]
    rows[b] = re.sub(r'\s*//.*', '', rows[b]) + ' ' + ' '.join(x + '{' for x in names)
    return '\n'.join(rows)


LIFTED = re.compile(r'\} using namespace (\S+); ')


def closed(text):
    """The pieces that outside() took out of a namespace, without the using directive in front of them: that one holds to
    the end of the file, for the templates of the headers too. mend() then names the namespace where Clang asks for it."""
    return LIFTED.sub(r'} /*from \1*/ ', text)


def mend(text, k, message, tag, native, col=0, notes=''):
    """A function's text with line k changed so that Clang takes it, or None. Only what the original compiler accepts
    anyway, with the same meaning."""
    rows = text.split('\n')
    if not 0 <= k < len(rows):
        return None
    m = re.match(r"conflicting types for '((?:f4)?_Interlocked\w+)'", message)
    if m:   # an intrinsic declared by hand with other types: a function with those types around it
        d = ATOMIC.search(rows[k])
        if not d or d.group(2) != m.group(1):
            return None
        name = m.group(1)
        word = (
            'long' if native and name.endswith('64') else '__int64' if name.endswith('64') else 'int' if native
            else 'long'
        )
        types = []
        for x in d.group(3).split(','):
            x = x.strip()
            types.append(
                x[:x.rindex('*') + 1] if '*' in x
                else re.sub(r'(?<=[\w ])\s+(?!(?:int|long|char|short|unsigned|signed|volatile|const)$)\w+$', '', x)
            )
        new = 'static __forceinline %s %s__%s(%s) { return (%s)%s(%s); }' % (
            d.group(1), name, tag, ', '.join('%s a%d' % (x, i) for i, x in enumerate(types)), d.group(1), '\0',
            ', '.join('(volatile %s *)a0' % word if not i else '(%s)a%d' % (word, i) for i in range(len(types)))
        )
        rows[k] = rows[k][:d.start()] + '\1' + rows[k][d.end():]
        return re.sub(r'\b%s\b' % name, '%s__%s' % (name, tag), '\n'.join(rows)).replace('\1', new.replace('\0', name))
    m = re.match(r"'operator (new|delete)(\[\])?' cannot be declared inside a namespace", message)
    # the original compiler takes it, and new and delete in that namespace use it. It may go only where that makes no
    # difference
    if m:
        d = re.search(r'\boperator\s+%s\s*(?:\[\])?\s*\(([^()]*)' % m.group(1), rows[k])
        # only declared: means the global one
        if d and re.match(r'[^{]*;', rows[k][d.end():]):
            pass
        elif d and not native and GLOBAL_WRAPPER[m.group(1)].match('\n'.join(rows[k:k + 7]), d.start()):
            pass
        elif (
            not d
            or ',' not in d.group(1) and not ENGINE.search('\n'.join(rows[k:k + 7])) and USES[m.group(1)].search(
                '\n'.join(re.sub(r'//.*', '', x) for x in rows)
            )
        ):
            return None
        rows[k] = re.sub(
            r'\boperator\s+(new|delete)\s*(\[\])?(?=\s*\()',
            lambda d: 'f4_' + d.group(1) + ('_array' if d.group(2) else ''), rows[k]
        )
        return re.sub(r'(?<![\w:*&] )(?<!\w)(?<!::)operator (new|delete)(?=\()', r'f4_\1', '\n'.join(rows))
    # goes to the start of the declaration, which may be lines above
    if message.startswith("template specialization requires 'template<>'"):
        while k and rows[k - 1].strip() and not re.search(r'[;{}]\s*(//.*)?$|^\s*(//|#)|\*/\s*$', rows[k - 1]):
            k -= 1
        if rows[k].lstrip().startswith('template<>'):
            return None
        rows[k] = 'template<> ' + rows[k]
        return '\n'.join(rows)
    m = re.match(r"no template named '(\w+)'", message)
    if m:   # a default nobody uses: the original compiler looks it up only when it is used
        j = next((j for j in range(k, max(-1, k - 12), -1) if re.match(r'\s*template\s*<', rows[j])), None)
        if j is None or 'struct %s;' % m.group(1) in rows[j]:
            return None
        rows[j] = 'template <class...> struct %s; ' % m.group(1) + rows[j]
        return '\n'.join(rows)
    # where the message points to, in the whole text
    at = sum(len(x) + 1 for x in rows[:k]) + col - 1
    wrap = 'f4_lvalue()->*('
    m = re.match(r"reference to '(\w+)' is ambiguous", message)
    d = next(reversed(list(re.finditer(r'\} using namespace (\S+);', text[:at + 1 + len(rows[k])]))), None)
    # taken out of its namespace, where the name meant the namespace's own; a template that is specialized is the global
    # one
    if m and d:
        new = re.sub(r'(?<![\w:.~])%s\b' % m.group(1), '%s::%s' % (d.group(1), m.group(1)), rows[k])
        new = re.sub(r'\b(class|struct) %s::(?=%s\b)' % (re.escape(d.group(1)), m.group(1)), r'\1 ::', new)
        if new != rows[k]:
            rows[k] = new
            return '\n'.join(rows)
    # in a piece that closed() left without its directive
    m = re.match(r"(?:unknown type name|use of undeclared identifier|no template named|undeclared identifier) '(\w+)'", message)
    d = list(re.finditer(r'/\*from (\S+)\*/', '\n'.join(rows[:k + 1]))) if m else None
    if d and not re.search(r'\bnamespace\b', '\n'.join(rows[:k] + [rows[k][:max(col - 1, 0)]])[d[-1].end():]):
        full = d[-1].group(1)
        head, mark, rest = rows[k].rpartition('*/ ') if '/*from ' in rows[k] else ('', '', rows[k])
        rest, tail = re.match(r'(.*?)((?: *namespace [\w:]+ *\{)*)$', rest, re.S).groups()
        new = head + mark + re.sub(r'(?<![\w:.~>])%s\b' % m.group(1), '%s::%s' % (full, m.group(1)), rest) + tail
        if new != rows[k]:
            rows[k] = new
            return '\n'.join(rows)
    # in a template: looked up when used, and it is not used
    if message == 'expected class name' and (d := re.search(r':\s*(?:public|private|protected)\s+(\w+)', rows[k])):
        for j in range(k, max(-1, k - 300), -1):
            if len(rows[j]) - len(rows[j].lstrip()) < len(rows[k]) - len(rows[k].lstrip()) or j >= k - 1:
                if t := re.match(r'\s*template\s*<\s*(class|typename|\w+)\s+(\w+)', rows[j]):
                    rows[k] = (
                        rows[k][:d.start(1)]
                        + (
                            'f4_never<%s>::type' if t.group(1) in ('class', 'typename') else 'f4_number<%s>::type'
                        ) % t.group(2)
                        + rows[k][d.end(1):]
                    )
                    return '\n'.join(rows)
    if re.search('must occur at global scope|not in a namespace enclosing', message):
        return outside(rows, k)
    if (
        re.search(
            'deleted function .* cannot override|no suitable member .operator delete|operator delete.* found in multiple base classes',
            message
        )
        and (not message.startswith('deleted') or "'operator delete'" in notes)
    ):
        # the original compiler picks one on its own. A declaration without a body: whatever really calls it cannot be
        # linked and keeps the game's code
        j = (
            k if re.match(r'\s*(template\s*<.*>\s*)?(class|struct)\b', rows[k])
            else next(
                (
                    j for j in range(k, max(-1, k - 200), -1)
                    if re.match(
                        r'\s{0,8}(template\s*<.*>\s*)?(class|struct)\s+\w[^;]*$', rows[j]
                    ) and len(rows[j]) - len(rows[j].lstrip()) < len(rows[k]) - len(rows[k].lstrip())
                ),
                None
            )
        )
        while j is not None and j < len(rows) and '{' not in rows[j] and ';' not in rows[j]:
            j += 1
        if j is None or j >= len(rows) or '{' not in rows[j]:
            return None
        rows[j] = rows[j].replace(
            '{',
            '{ public: void operator delete(void *); private: ' if re.match(
                r'\s*class\b', rows[k]
            ) else '{ void operator delete(void *); ',
            1
        )
        return '\n'.join(rows)
    span = None   # a temporary where a non-const reference is wanted
    if col and re.search('lvalue reference to type .* cannot bind to a temporary', message):
        span = argument(text, at)
    elif col and message.startswith('no matching'):
        n = re.search(
            r"expects an lvalue for (\d+)\w\w argument|no known conversion from .* to '(?!const )[^']*&' for (\d+)\w\w argument",
            notes
        )
        n = int(n.group(1) or n.group(2)) if n else 0
        if (
            not n
            and (
                v := re.search(
                    r"no known conversion from 'const char ?\[\d+\]' to 'void \*' for (\d+)|(\d+)\w\w argument \('void \*__restrict ?\**'\) would lose restrict",
                    notes
                )
            )
        ):
            n = int(v.group(1) or v.group(2))
            wrap = '(void *)('
        if (
            n and 'constructor' in message
            and (
                d := re.compile(r'\w+\s*=\s*([^;]+);').match(text, at) or re.compile(r'(?<=return )()').match(text, at)
            )
        ):
            e = text.find(';', at)
            span = (d.start(1), e)
        elif n and (d := re.compile(r'(?:[\w:.]|->|<[\w:,\s*&]*>)+\s*\(').match(text, at)):
            lo = d.end()
            for _ in range(n):
                span = argument(text, lo)
                if not span:
                    break
                lo = span[1] + 1
    if span and not re.match(r'\s*(f4_lvalue|\(void \*\)|static_cast<[^<>]+&>)', text[slice(*span)]):
        return text[:span[0]] + wrap + text[slice(*span)] + ')' + text[span[1]:]
    if 'is not a structure or union' in message or 'address of vector element' in message:
        d = re.search(r'(?:\.|->)m128_([fui])(32|8|16|64)\b', rows[k]) or re.search(r'(?<=m_quad)\[(\d)\]', rows[k])
        if d:
            a = operand(rows[k], d.start())
            x = rows[k][a:d.start()]
            t = (
                'float' if d.group(1) not in ('u', 'i')
                else ('unsigned ' if d.group(1) == 'u' else 'signed ') + {
                    '8': 'char', '16': 'short', '32': 'int', '64': '__int64'
                }[d.group(2)]
            )
            if d.group().startswith('['):
                if rows[k][a - 1:a] == '&':
                    rows[k] = '%s((float *)&%s + %s)%s' % (rows[k][:a - 1], x, d.group(1), rows[k][d.end():])
                    return '\n'.join(rows)
            else:
                rows[k] = '%s((%s *)%s%s)%s' % (
                    rows[k][:a], t, '' if d.group().startswith('->') else '&', x, rows[k][d.end():]
                )
                return '\n'.join(rows)
    for a, b, c in MEND:
        if a.match(message):
            new = b.sub(c, rows[k])
            if new != rows[k]:
                rows[k] = new
                return '\n'.join(rows)
    return None


def part(parts):
    """Functions of one file can declare the same C name with different types, which Clang refuses: a later one gets a
    name of its own (name__N)."""
    seen = {}
    out = [parts[0]]
    for i, p in enumerate(parts[1:], 1):
        local = re.findall(r'(?:struct|class|enum)\s+(\w+)', p)
        found = [(m.group(1), m.group(2)) for m in ONE.finditer(p)]
        for b in MANY.findall(p):
            found += [(m.group(1), m.group(2)) for m in EACH.finditer('\n' + b)]
        for d, n in found:
            if SKIP.match(n):
                continue
            d = re.sub(r'\s+', ' ', d)
            mine = any(re.search(r'\b%s\b' % x, d) for x in local)
            if n in seen and (seen[n] != d or mine):
                p = re.sub(r'\b%s\b' % n, '%s__%d' % (n, i), p)
            seen.setdefault(n, d)
        out.append(p)
    return out


def overlay(folders, to):
    """The Windows headers include each other without minding case: on Linux, show Clang their folders as a system that
    does not mind either."""
    roots = [
        dict(
            name=str(d), type='directory',
            contents=[
                {'name': p.name, 'type': 'file', 'external-contents': str(p)} for p in sorted(d.iterdir())
                if p.is_file()
            ]
        )
        for d in folders
    ]
    roots += [
        dict(
            name=str(q), type='directory',
            contents=[
                {'name': p.name, 'type': 'file', 'external-contents': str(p)} for p in sorted(q.iterdir())
                if p.is_file()
            ]
        )
        for d in folders for q in d.iterdir() if q.is_dir()
    ]
    to.write_text(json.dumps({'version': 0, 'case-sensitive': 'false', 'roots': roots}))
    return ['-Xclang', '-ivfsoverlay', '-Xclang', str(to)]


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('--target', choices=('windows', 'linux'), default='windows')
    a.add_argument('--clang', default=CLANG)
    a.add_argument('--only')
    a.add_argument('--sample', type=int)
    a.add_argument('--list', metavar='FILE', help='only the source files named in this file, one a line')
    a.add_argument('--again', metavar='REPORT', help='only the files that had failures in this earlier report')
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    a.add_argument('--out')
    a.add_argument('--source', default=str(ROOT))
    a.add_argument('--report', default='clang.json')
    a.add_argument(
        '--errors', metavar='FILE', help='write all that Clang said about each function that does not compile'
    )
    a.add_argument('--registers', default=str(ROOT / 'clang/registers.json'), help=argparse.SUPPRESS)
    a.add_argument('--tables', default=str(ROOT / 'clang/tables.json'), help=argparse.SUPPRESS)
    a = a.parse_args()
    import bools
    told = {}
    facts = json.loads(Path(a.registers).read_text()) if a.target == 'windows' and Path(a.registers).exists() else {}
    # wide.py: functions whose narrow result has to fill the register
    if a.target == 'windows' and (ROOT / 'clang/wide.json').exists():
        for source, own in json.loads((ROOT / 'clang/wide.json').read_text()).items():
            for x in own:
                facts.setdefault(
                    source, dict(needs={}, calls={}, results={})
                )['results'].setdefault(x, ['ret', 4, None])
    if a.target == 'windows' and Path(a.tables).exists():   # tables.py: arguments of calls through tables
        for source, own in json.loads(Path(a.tables).read_text()).items():
            facts.setdefault(source, dict(needs={}, calls={}, results={}))['tables'] = own
    shapes = json.loads((ROOT / 'clang/layouts.json').read_text()) if (ROOT / 'clang/layouts.json').exists() else {}
    tables = json.loads((ROOT / 'clang/through.json').read_text()) if (ROOT / 'clang/through.json').exists() else {}
    import msvc
    root = Path(a.source).resolve()
    var, folder, _, sdk = msvc.COMPILERS['vs2012']
    native = a.target == 'linux'
    system = []
    ahead = (
        {
            n for p in (root / 'include').rglob('*') if p.is_file()
            for n in FORWARD.findall(p.read_bytes().decode('latin-1'))
        }
        if native else set()
    )

    def tails(t):
        for x, y in TAIL:
            t = t.replace(x, y)
        return t

    fix = (lambda t: enums(widths(adapt(tails(t))), ahead)) if native else adapt
    if os.environ.get(var):
        kit = Path(os.environ[var]).resolve()
        system = [kit / folder / 'VC/include'] + [kit / x for x in sdk]
    elif native:
        print('note: %s is not set, so files that include windows.h will not compile' % var)
    else:
        raise SystemExit('set %s to the folder tools/get_vs2012.py unpacked' % var)
    env = {k: v for k, v in os.environ.items() if k.upper() != 'INCLUDE'}
    units = [
        u for p in sorted((root / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units'] if not a.only or a.only in u['source']
    ]
    # names that only Clang's code has use for: where the game has these functions
    more = ROOT / 'clang/by_hand.json'
    more = json.loads(more.read_text()) if more.exists() else {}
    for u in units:
        u['symbols'].update({k: v for k, v in more.get(u['source'], {}).items() if k not in u['symbols']})
    # names.py: what else is the game's own. Its functions are not taken from the copy a file makes of them
    if not native and (ROOT / 'clang/names.json').exists():
        there = {
            f['address'] for p in (root / 'build/units').glob('*.json')
            for u in json.loads(p.read_text(encoding='utf-8'))['units'] for f in u['functions']
        }
        named = json.loads((ROOT / 'clang/names.json').read_text())
        for u in units:
            u['symbols'] = {**{k: v for k, v in named.get(u['source'], {}).items() if v in there}, **u['symbols']}
    if a.list:
        old = set(Path(a.list).read_text(encoding='utf-8').splitlines())
        units = [u for u in units if u['source'] in old]
    if a.again:
        old = json.loads(Path(a.again).read_text(encoding='utf-8'))['failed']
        units = [u for u in units if u['source'] in old]
    if a.sample:
        random.seed(7)
        units = random.sample(units, min(a.sample, len(units)))
    # the longest first, so that none of them is left to run alone at the end
    units.sort(key=lambda u: -(root / u['source']).stat().st_size)
    t0 = time.time()
    if a.out and Path(a.out).is_dir():   # objects of an earlier run
        mine = {u['source'].replace('/', '__') for u in units}
        for q in Path(a.out).glob('*.obj'):
            if re.sub(r'(\.\d+)?\.obj$', '', q.name) in mine:
                q.unlink()
    with tempfile.TemporaryDirectory() as top:
        top = Path(top)
        inc = top / 'include'
        if native:
            own = ROOT / 'clang/linux'
            sdk = linux_sdk(system[1:], system[0], top / 'sdk') if system else []
            common = ['-include', str(own / 'wide.h'), '-I' + str(own), *overlay([own, *sdk], top / 'case.json')]
            common += [y for x in sdk for y in ('-isystem', str(x))]
        else:
            headers(root, inc, system, shapes)
            common = (
                ['/X', *['/imsvc' + str(x) for x in system]]
                + (overlay(system, top / 'case.json') if os.name != 'nt' else [])
            )
        for p in (root / 'include').rglob('*') if native else ():
            if p.is_file():
                q = inc / p.relative_to(root / 'include')
                q.parent.mkdir(parents=True, exist_ok=True)
                q.write_bytes(fix(text_of(p)).encode('latin-1'))

        def one(u):
            """(functions compiled, {address: first error}) of one file"""
            src = root / u['source']
            source = text_of(src)
            if not native:
                source = based(through(source, tables.get(u['source'], {})), shapes.get(u['source'], []))
            if not native and 'nianimation' in src.parts:
                source = animation_keys(src, source)
            if not native and 'interface' in src.parts and 'DisplayObject' in source:
                # DisplayInfo contains aligned SIMD matrices. Some callers
                # model it as opaque storage, losing alignment and tail padding.
                source = re.sub(r'\b(class|struct) (BSGFxDisplayObjectScopedUpdate|DisplayObjectInit)(?=\s*\{)',
                                r'\1 alignas(16) \2', source)
                # Other callers only declare byte buffers for the same object.
                if '0x14210dbe0' in u['symbols'].values() and src.name.startswith('HUD'):
                    source = re.sub(r'(?m)^([ \t]*)((?:unsigned char|char|uint8_t) \w+\s*\[)(?:0x1c8|0x1d0|464)\];',
                                    r'\1alignas(16) \g<2>0x1d0];', source)
            # a file of one function may do without the comment
            parts = BLOCK.split(fix(source))
            marked = len(parts) > 1
            parts = part(parts if marked else ['', *parts])
            at = (
                {('0x' + re.match(r'// @f4 0x([0-9a-f]+)', p).group(1)): i for i, p in enumerate(parts) if i} if marked
                else {x['address'].lower(): 1 for x in u['functions']}
            )
            fresh = list(parts)
            groups = [set(range(1, len(parts)))]
            missing = {}
            tag = hashlib.md5(u['source'].encode()).hexdigest()
            d = top / tag
            d.mkdir()
            try:
                # the whole file; then each function that failed by itself, where the rest of the file cannot clash with
                # it
                for turn, group in enumerate(groups):
                    parts = list(fresh)
                    lost = {}
                    renamed = set()
                    mended = set()
                    real = header = False
                    for _ in range(40):
                        f = d / src.name
                        live = [
                            p if not i or i in group and i not in lost else '\n' * p.count('\n')
                            for i, p in enumerate(parts)
                        ]
                        text = ''.join(live)
                        plain = LINE.sub('//', text)
                        real = real or plain == text
                        f.write_bytes((text if real else plain).encode('latin-1'))
                        o = d / 'u.obj'
                        inc_dirs = [inc, *[root / x for x in u.get('include', [])], src.parent]
                        if native:
                            c = [
                                a.clang, '--driver-mode=g++', '--target=x86_64-linux-gnu', '-c', *SAFE, '-msse4.1',
                                '-mpopcnt', '-fno-access-control', '-fms-extensions', '-fms-compatibility',
                                '-fms-compatibility-version=19.00', '-fgnuc-version=4.2.1', '-fexceptions',
                                '-fcxx-exceptions', '-fdeclspec', '-fshort-wchar', '-mms-bitfields', '-w',
                                '-Wno-c++11-narrowing', '-D__STDC__=1', '-ferror-limit=0', '-fdiagnostics-format=msvc',
                                '-ffunction-sections', *linux_flags(u['flags']), *common,
                                *['-I' + str(x) for x in inc_dirs], '-o', str(o), str(f)
                            ]
                        else:
                            c = [
                                a.clang, '--driver-mode=cl', '--target=x86_64-pc-windows-msvc', '/c', '/nologo',
                                *['/clang:' + x for x in SAFE], '-msse4.1', '-mpopcnt', '-Xclang',
                                '-fno-access-control', '-fmsc-version=1700', '-Wno-everything', '-ferror-limit=0',
                                '/Gy', '/FI' + str(ROOT / 'clang/windows/first.h'), *windows_flags(u['flags']), *common,
                                *['/I' + str(x) for x in inc_dirs], '/Fo' + str(o), '--', str(f)
                            ]
                        # Fallout's small-block allocator can return 8-byte-aligned
                        # storage for ordinary new (e.g. a 24-byte BSTArray).
                        ll = d / 'u.ll'
                        if not native:
                            c.insert(2, '/clang:-fnew-alignment=8')
                            c[c.index('/Fo' + str(o))] = '/Fo' + str(ll)
                            c[-2:-2] = [
                                '-Xclang', '-emit-llvm', '-Xclang', '-disable-llvm-passes',
                                '/clang:-fno-discard-value-names'
                            ]
                        try:
                            r = subprocess.run(
                                c, env=env, capture_output=True, text=True, errors='replace', timeout=300, cwd=d
                            )
                        except subprocess.TimeoutExpired:
                            lost.update({i: 'timeout' for i in group if i not in lost})
                            break
                        if a.errors and r.returncode and len(group) == 1:
                            spoke[u['source'], min(group)] = r.stderr + r.stdout
                        # #line moves the errors, so it goes back in only when there are none
                        if not r.returncode and not real:
                            real = True
                            continue
                        # an inline function or a template that nothing in the file uses; if all of the file can't be
                        # had, it stays without them
                        if not r.returncode and not native and helpers.submit(absent, ll, u).result():
                            whole = d / 'whole.ll'
                            c[c.index('/Fo' + str(ll))] = '/Fo' + str(whole)
                            if not subprocess.run(
                                c[:-2] + ['-Xclang', '-femit-all-decls'] + c[-2:], env=env, capture_output=True, cwd=d
                            ).returncode:
                                helpers.submit(only, whole, ll, u).result()
                                shutil.copyfile(whole, ll)
                        # the intermediate code: calls without their arguments are mended there
                        if not r.returncode and not native:
                            for _ in range(4):
                                raw = ll.read_bytes()
                                said = helpers.submit(mend_code, ll, u, facts.get(u['source'])).result()
                                inside = {x[1] for x in said if x[0] == 'within'}
                                if not inside:
                                    break
                                # A small function that Visual C++ put into its callers hands on a register that only
                                # they know: put it there too, and look again.
                                kept = ll.read_bytes()
                                flat = d / 'flat.ll'
                                ll.write_bytes(inlined(bools.fix(raw.decode('latin-1')), inside).encode('latin-1'))
                                r = subprocess.run(
                                    [
                                        a.clang, '--driver-mode=gcc', '--target=x86_64-pc-windows-msvc', '-O0', '-S',
                                        '-emit-llvm', '-fno-discard-value-names', '-Wno-everything', '-o', str(flat),
                                        str(ll)
                                    ],
                                    env=env, capture_output=True, text=True, errors='replace', cwd=d
                                )
                                if r.returncode:
                                    ll.write_bytes(kept)
                                    break
                                shutil.copyfile(flat, ll)
                            else:
                                helpers.submit(mend_code, ll, u, facts.get(u['source'])).result()
                            told.setdefault(u['source'], set()).update(said)
                            r = subprocess.run(
                                [
                                    a.clang, '--driver-mode=cl', '--target=x86_64-pc-windows-msvc', '/c', '/nologo',
                                    '-Wno-everything', '/Gy',
                                    *[x for x in windows_flags(u['flags']) if x[:2] in ('/O', '/f', '/c')],
                                    '/Fo' + str(o), '--', str(ll)
                                ],
                                env=env, capture_output=True, text=True, errors='replace', cwd=d
                            )
                            if r.returncode:
                                x = re.search(r'error: ([^\n]*)', r.stderr + r.stdout)
                                lost.update(
                                    {
                                        i: 'calls.py: ' + (x.group(1)[:180] if x else 'failed') for i in group
                                        if i not in lost
                                    }
                                )
                                header = True
                                break
                        if not r.returncode:
                            if a.out:
                                q = Path(a.out) / (
                                    u['source'].replace('/', '__') + ('.%d' % turn if turn else '') + '.obj'
                                )
                                q.parent.mkdir(parents=True, exist_ok=True)
                                shutil.copyfile(o, q)
                            spoke.pop((u['source'], min(group)), None)
                            break
                        ends = []
                        n = 0
                        bad = {}
                        again = set()
                        changed = set()
                        for p in parts:
                            n += p.count('\n')
                            ends.append(n)
                        leak = False
                        for m in errors(r.stderr + r.stdout):
                            if Path(m.group(1)).name.lower() != src.name.lower():
                                leak |= m.group(3).endswith('is ambiguous')
                                continue
                            i = next((i for i, e in enumerate(ends) if int(m.group(2)) <= e), 0)
                            x = CLASH.match(m.group(3))
                            k = int(m.group(2)) - (ends[i - 1] if i else 0) - 1
                            bad.setdefault(
                                i, '%s | %s' % (m.group(3)[:200], ''.join(parts[i].split('\n')[k:k + 1]).strip()[:160])
                            )
                            if i not in lost and (i, k, m.group(3)) not in mended:
                                mended.add((i, k, m.group(3)))
                                new = mend(parts[i], k, m.group(3), str(i), native, int(m.group(4) or 0), m.group(5))
                                if new is not None:
                                    parts[i] = new
                                    changed.add(i)
                                else:
                                    leak |= m.group(3).endswith('is ambiguous')
                            if i and x and not SKIP.match(x.group(1)) and (i, x.group(1)) not in renamed:
                                again.add((i, x.group(1)))
                        if leak and any(LIFTED.search(p) for p in parts):
                            changed |= {i for i, p in enumerate(parts) if LIFTED.search(p)}
                            parts[:] = [closed(p) for p in parts]
                        # the error is in a header: blame the function that made Clang look there
                        if not any(i and i not in lost for i in bad) and not again and not changed:
                            w = ''
                            for m in re.finditer(
                                r'(?m)^(.*?)\((\d+)(?:,\d+)?\)\s*: (?:(?:fatal )?error: (.*)|note: in .*requested here)$',
                                r.stderr + r.stdout
                            ):
                                if m.group(3):
                                    w = m.group(3)[:200]
                                elif Path(m.group(1)).name.lower() == src.name.lower():
                                    bad.setdefault(next((i for i, e in enumerate(ends) if int(m.group(2)) <= e), 0), w)
                        bad = {
                            i: w for i, w in bad.items()
                            if i and i not in lost and i not in {j for j, _ in again} and i not in changed
                        }
                        for i, x in again:
                            parts[i] = re.sub(r'\b%s\b' % x, '%s__%d' % (x, i), parts[i])
                        renamed |= again
                        if again or changed:
                            lost.update(bad)
                            continue
                        if not bad:
                            w = re.search(r'error: (.*)', r.stderr + r.stdout)
                            lost.update({i: w.group(1)[:200] if w else 'failed' for i in group if i not in lost})
                            header = True
                            break
                        lost.update(bad)
                        if len(lost) == len(group):
                            break
                    else:
                        lost.update({i: 'too many tries' for i in group if i not in lost})
                    if not turn:
                        missing = lost
                        groups += [{i} for i in sorted(lost)] if len(group) > 1 and not header else []
                    elif not lost:
                        missing.pop(min(group))
                        spoke.pop((u['source'], min(group)), None)
            finally:
                shutil.rmtree(d, ignore_errors=True)
            e = {
                x['address']: missing[at[x['address'].lower()]] for x in u['functions']
                if at.get(x['address'].lower()) in missing
            }
            return len(u['functions']) - len(e), e

        good = whole = total = 0
        spoke = {}
        failed = {}
        why = collections.Counter()
        with ProcessPoolExecutor(max(1, a.jobs // 2)) as helpers, ThreadPoolExecutor(a.jobs) as pool:
            for n, (u, (g, e)) in enumerate(zip(units, pool.map(one, units)), 1):
                good += g
                total += len(u['functions'])
                whole += not e
                if e:
                    failed[u['source']] = e
                    why.update(re.sub(r"'[^']*'", "'#'", w)[:90] for w in e.values())
                if n % 1000 == 0:
                    print(
                        '%d of %d files, %d of %d functions, %d s' % (n, len(units), good, total, time.time() - t0),
                        flush=True
                    )
    if a.errors:
        Path(a.errors).write_text(
            '\n'.join('===== %s, function %d\n%s' % (*k, v) for k, v in sorted(spoke.items())), encoding='utf-8'
        )
    print(
        '%d of %d functions compile (%.1f%%); %d of %d files compile whole; %d s' % (
            good, total, 100 * good / max(1, total), whole, len(units), time.time() - t0
        )
    )
    for k, v in why.most_common(15):
        print('%6d  %s' % (v, k))
    Path(a.report).write_text(
        json.dumps(
            dict(
                functions=total, compiled=good, files=len(units), whole=whole, failed=failed,
                mended={k: sorted(v, key=str) for k, v in told.items() if v}
            ),
            indent=1
        ),
        encoding='utf-8'
    )


if __name__ == '__main__':
    main()
