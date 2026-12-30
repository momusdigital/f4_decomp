#!/usr/bin/env python3
"""What the functions of the source take from registers beyond what their declarations say. Writes clang/registers.json,
which clang/calls.py uses.

usage: python3 clang/registers.py [--jobs N] [--code FILE]      needs the original compiler (F4_MSVC_ROOT, see
README.md) and `pip install iced-x86`

The source declares in each file anew what it calls, sometimes without arguments that are in their registers anyway, or
as returning nothing where the caller reads a result. The original compiler's code is right all the same. So this
compiles the source with that compiler and reads from its code which argument registers each function reads, what they
hold at each call, and which results are read. No copy of the game is needed. --code keeps the compiled code in a file
for the next run: keep that file private.

registers.json: "needs": {function: {position: bytes}}, "calls": {caller: {function: {position: value}}}, "results":
{function: value}. A position is that of an argument, 0 to 3 in registers and from 4 on the stack, with f for a
floating-point register. A value is ["in", position], ["const", n], ["at", address], ["add", value, n], ["load", value,
bytes], ["zext" or "sext" or "trunc", value, bytes], ["result", [functions]], "any" (nothing in particular), or null
when it can't be said."""
import argparse, collections, json, os, pickle, re, shutil, struct, subprocess, sys, tempfile, time
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path
import iced_x86 as I

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
BASE = 0x140000000
R, M, F, K, A = I.Register, I.Mnemonic, I.FlowControl, I.OpKind, I.OpAccess
full = I.RegisterExt.full_register
width = I.RegisterExt.size
INT = {R.RCX: '0', R.RDX: '1', R.R8: '2', R.R9: '3'}
FLOAT = {R.XMM0: '0f', R.XMM1: '1f', R.XMM2: '2f', R.XMM3: '3f'}
PLACE = {**INT, **FLOAT}
VOLATILE = [*INT, R.RAX, R.R10, R.R11, *(R.XMM0 + i for i in range(6))]
READ = (A.READ, A.READ_WRITE, A.COND_READ, A.READ_COND_WRITE)
WRITE = (A.WRITE, A.READ_WRITE, A.COND_WRITE, A.READ_COND_WRITE)
FOUR = (
    {getattr(M, x + 'SS') for x in 'MOV ADD SUB MUL DIV COMI UCOMI MAX MIN SQRT'.split()}
    | {M.CVTTSS2SI, M.CVTSS2SI, M.CVTSS2SD}
)
EIGHT = (
    {getattr(M, x + 'SD') for x in 'MOV ADD SUB MUL DIV COMI UCOMI MAX MIN SQRT'.split()}
    | {M.CVTTSD2SI, M.CVTSD2SI, M.CVTSD2SS}
)
# these leave the upper part of the register they write as it was, which nobody looks at
MERGE = {M.CVTSI2SS, M.CVTSI2SD, M.CVTSS2SD, M.CVTSD2SS, M.SQRTSS, M.SQRTSD, M.RCPSS, M.RSQRTSS, M.MOVSS, M.MOVSD}
# with one register twice: what it held does not matter
SAME = {M.XOR, M.SUB, M.XORPS, M.PXOR, M.XORPD, M.SBB, M.PCMPEQB, M.PCMPEQW, M.PCMPEQD, M.PSUBB, M.PSUBD}
# read by hand: no caller uses what it finds in the register after these (a table of jumps hides that it is set again)
NOTHING = {0x141b12e50, 0x141a02c90, 0x1402a2c30, 0x1405b4790, 0x1407296f0, 0x140aa1640, 0x14000ac90}
EXTEND = {M.MOVZX: 'zext', M.MOVSX: 'sext', M.MOVSXD: 'sext'}


def whole(r):
    f = full(r)
    return R.XMM0 + f - R.YMM0 if R.YMM0 <= f <= R.YMM15 else R.XMM0 + f - R.ZMM0 if R.ZMM0 <= f <= R.ZMM31 else f


def signed(n):
    return n - (1 << 64) if n >> 63 else n


def split(e):
    return (e[1], e[2]) if e and e[0] == 'add' else (e, 0)


# the arguments of functions made with another compiler that are called without them
OTHER = {0x141b029b0: 5, 0x141b016c4: 2, 0x14245fb00: 2, 0x14247a9a0: 3, 0x14247aa60: 3}
# inflate(stream, flush): its name does not say how many arguments it has, and a table of jumps hides that it sets a
# place on the stack
COUNTS = {0x141b56d40: 2}
# what these change, of the registers that matter
QUIET = {}
HELPERS = {'__chkstk': [], '_alloca_probe': [], '__security_check_cookie': [R.RCX]}


def function(at, code):
    """One function: ({position: bytes read}, {address of a call or a jump out: (where to, what every position holds)},
    [what is in rax and xmm0 at each return], {(kind, call): bytes of its result that are read}). A value is a tuple as
    in registers.json, but ('ret', address of the call); ('sp', n) is the stack."""
    ins = {}
    for i in I.Decoder(64, code, ip=at):
        if i.is_invalid:
            break
        ins[i.ip] = i
    end = at + len(code)
    info = I.InstructionInfoFactory()
    heads = {at}
    for i in ins.values():
        if i.flow_control in (F.CONDITIONAL_BRANCH, F.UNCONDITIONAL_BRANCH):
            heads |= {i.near_branch_target, i.next_ip}
        elif i.flow_control in (F.RETURN, F.INDIRECT_BRANCH, F.INTERRUPT, F.EXCEPTION):
            heads.add(i.next_ip)
    first = {r: ('in', p) for r, p in PLACE.items()}
    first[R.RSP] = ('sp', 0)
    state = {at: first}
    todo = [at]
    turns = collections.Counter()
    reads, sites, rets, used = {}, {}, {}, {}

    def note(v, n):
        if v and v[0] == 'in':
            reads[v[1]] = max(n if v[1][-1] == 'f' else min(n, 8), reads.get(v[1], 0))
        elif v and v[0] in ('ret', 'fret'):
            used[v] = max(n, used.get(v, 0))

    while todo:
        ip = todo.pop()
        turns[ip] += 1
        if turns[ip] > 12:
            continue
        st = dict(state[ip])

        def go(t):
            old = state.get(t)
            if old is None:
                state[t] = dict(st)
                todo.append(t)
                return
            new = {k: v if v is None or st[k] == v else ('phi', t, k) for k, v in old.items() if k in st}
            new.update({k: None for k in PLACE if (k in old) != (k in st)})
            known = {x for s in (old, st) for x in s.get('known', ())}
            if known:
                new['known'] = ('known', *sorted(x for x in known if x != 'known'))
            if new != old:
                state[t] = new
                todo.append(t)

        def place(i):   # the address a memory operand means
            # what compiled() has no address for seems to lie here
            if i.memory_base == R.RIP:
                return None if at <= i.ip_rel_memory_address < end + 16 else ('at', i.ip_rel_memory_address)
            if i.memory_index or i.segment_prefix:
                return None
            if not i.memory_base:
                return None
            v = st.get(whole(i.memory_base))
            d = signed(i.memory_displacement)
            return (
                None if not v else (v[0], v[1] + d) if v[0] in ('sp', 'at') else ('add', split(v)[0], split(v)[1] + d)
                if split(v)[1] + d else split(v)[0]
            )

        def value(e, n):   # what is there
            if not e:
                return None
            if e[0] == 'sp':
                return (
                    st[e] if e in st else ('in', str(4 + (e[1] - 0x28) // 8)) if 0x28 <= e[1] < 0x80 and not e[1] & 7
                    else None
                )
            return ('load', e, n)

        # variables on the stack whose address others have: any call can change what is there. How long they are is not
        # known; what the function was given lies elsewhere
        def known(*vs):
            old = set(st.get('known', ())) - {'known'}
            now = old | {v[1] for v in vs if v and v[0] == 'sp'}
            if now != old:
                st['known'] = ('known', *sorted(now))
            return now

        def leave(ip, to, jump):
            # (): left over from a call, so nobody means it; None: a value that can't be said
            sp = st.get(R.RSP)
            held = {p: st.get(r, ()) for r, p in PLACE.items()}
            if sp and sp[0] == 'sp':
                for k in range(8):
                    held[str(4 + k)] = (
                        value(('sp', sp[1] + (0x28 if jump else 0x20) + 8 * k), 8) if jump
                        else st.get(('sp', sp[1] + 0x20 + 8 * k))
                    )
            if to is None and (d := slot(ins[ip])) is not None:
                held['slot'] = ('slot', d)
                held['table'] = (
                    st.get(whole(ins[ip].memory_base)) if ins[ip].op0_kind == K.MEMORY
                    else split(st[ins[ip].op0_register][1])[0]
                )
            sites[ip] = (to, held)

        def slot(i):   # the place in its table of what a call through one leads to
            if i.op0_kind == K.MEMORY:
                return (
                    None if i.memory_base in (R.RIP, R.NONE) or i.memory_index or i.segment_prefix
                    else signed(i.memory_displacement)
                )
            v = st.get(i.op0_register) if i.op0_kind == K.REGISTER else None
            return split(v[1])[1] if v and v[0] == 'load' and v[2] == 8 and split(v[1])[0][0] != 'at' else None

        while ip in ins:
            i = ins[ip]
            m = i.mnemonic
            kind = i.flow_control
            uses = info.info(i).used_registers()
            same = i.op_count >= 2 and i.op0_kind == i.op1_kind == K.REGISTER and i.op0_register == i.op1_register
            # or r8d, -1: a short way to set it, what was there does not matter
            fill = (
                m == M.OR and i.op0_kind == K.REGISTER and i.op1_kind not in (K.REGISTER, K.MEMORY)
                and signed(i.immediate(1)) == -1
            )
            clear = fill or same and m in SAME
            merge = (
                whole(i.op0_register)
                if m in MERGE and i.op0_kind == K.REGISTER and not (
                    i.op1_kind == K.REGISTER and whole(i.op1_register) == whole(i.op0_register)
                )
                else None
            )
            memory = next((k for k in range(i.op_count) if i.op_kind(k) == K.MEMORY), None)
            e = place(i) if memory is not None and m not in (M.LEA, M.NOP) else None
            if (
                m == M.MOV and e and memory == 0 and i.op1_kind == K.REGISTER and i.op1_register in INT
                and e == ('sp', 8 * int(INT[i.op1_register]) + 8)
                and st.get(i.op1_register) == ('in', INT[i.op1_register])
            ):
                # put in its place on the stack: read only if that is, which a function with `...` does with all
                reads['home' + INT[i.op1_register]] = 8
            elif not clear and m not in (M.PUSH, M.NOP):
                for u in uses:
                    r = whole(u.register)
                    v = st.get(r)
                    if u.access in READ and r != merge and (r not in INT or kind != F.CALL):
                        note(
                            v,
                            width(
                                u.register
                            ) if r < R.XMM0 or r > R.ZMM31 else 4 if m in FOUR else 8 if m in EIGHT else 16
                        )
                if (
                    e and e[0] == 'sp' and e[1] >= 0x28
                    and (memory or m in (M.CMP, M.TEST, M.ADD, M.SUB, M.INC, M.DEC, M.AND, M.OR, M.PUSH))
                ):
                    note(value(e, 0), min(8, I.MemorySizeExt.size(i.memory_size)))
            if kind in (F.CALL, F.INDIRECT_CALL):
                if kind == F.CALL and i.near_branch_target in QUIET:
                    for r in QUIET[i.near_branch_target]:
                        st.pop(r, None)
                    ip = i.next_ip
                    continue
                leave(ip, i.near_branch_target if kind == F.CALL and i.op0_kind == K.NEAR_BRANCH64 else None, False)
                for r in VOLATILE:
                    st.pop(r, None)
                for k in [k for k, v in st.items() if stale(v, None)]:
                    st[k] = None
                near = known(*(v for p, v in sites[ip][1].items() if p not in ('slot', 'table')))
                for k in [
                    k for k, v in st.items()
                    if isinstance(k, tuple) and v and not given(v) and any(x <= k[1] < x + 0x100 for x in near)
                ]:
                    st[k] = None
                st[R.RAX] = ('ret', ip)
                st[R.XMM0] = ('fret', ip)
            elif kind == F.RETURN:
                rets[ip] = (st.get(R.RAX), st.get(R.XMM0))
                break
            elif kind in (F.CONDITIONAL_BRANCH, F.UNCONDITIONAL_BRANCH):
                t = i.near_branch_target
                if t in ins:
                    go(t)
                else:
                    leave(ip, t, True)
                    rets[ip] = (('ret', ip), ('fret', ip))
                if kind == F.UNCONDITIONAL_BRANCH:
                    break
            elif kind == F.INDIRECT_BRANCH:
                leave(ip, None, True)
                rets[ip] = (('ret', ip), ('fret', ip))
                if i.op0_kind == K.REGISTER:   # maybe a jump table: any block can follow
                    for t in heads:
                        if t in ins and t not in state:
                            go(t)
                break
            elif kind in (F.INTERRUPT, F.EXCEPTION):
                break
            else:
                to = whole(i.op0_register) if i.op_count and i.op0_kind == K.REGISTER else None
                n = width(i.op0_register) if to else 0
                new = None
                source = st.get(whole(i.op1_register)) if i.op_count > 1 and i.op1_kind == K.REGISTER else None
                skip = False
                immediate = i.op_count == 2 and i.op1_kind not in (K.REGISTER, K.MEMORY)
                if clear:
                    new = (
                        ('const', (1 << 8 * min(n, 8)) - 1) if fill else ('const', 0)
                        if m in (M.XOR, M.SUB, M.XORPS, M.PXOR, M.XORPD, M.PSUBB, M.PSUBD) else None
                    )
                elif m == M.PUSH:
                    sp = st.get(R.RSP)
                    st[R.RSP] = None
                    if sp and sp[0] == 'sp':
                        st[R.RSP] = ('sp', sp[1] - 8)
                        st['sp', sp[1] - 8] = st.get(whole(i.op0_register)) if i.op0_kind == K.REGISTER else None
                    skip = True
                elif m == M.POP and to:
                    sp = st.get(R.RSP)
                    st[to] = None
                    if sp and sp[0] == 'sp':
                        st[to] = st.get(sp)
                        st[R.RSP] = ('sp', sp[1] + 8)
                    skip = True
                elif not to:
                    pass
                elif m == M.MOV:
                    new = (
                        (source if n == 8 or not source else ('trunc', source, n)) if i.op1_kind == K.REGISTER
                        else (value(e, n) if n >= 4 else None) if e else ('const', i.immediate(1) & (1 << 8 * n) - 1)
                        if immediate and n >= 4 else None
                    )
                elif m == M.LEA:
                    new = place(i)
                elif m in EXTEND:
                    new = (
                        source and (EXTEND[m], source, width(i.op1_register)) if i.op1_kind == K.REGISTER
                        else e and (
                            v := value(e, I.MemorySizeExt.size(i.memory_size))
                        ) and (EXTEND[m], v, I.MemorySizeExt.size(i.memory_size))
                    )
                elif m in (M.MOVAPS, M.MOVUPS, M.MOVDQA) and i.op1_kind == K.REGISTER:
                    new = source
                elif m in (M.MOVSS, M.MOVSD) and e:
                    new = value(e, 4 if m == M.MOVSS else 8)
                elif m in (M.ADD, M.SUB) and immediate and n == 8 and st.get(to):
                    v = st[to]
                    d = signed(i.immediate(1)) * (1 if m == M.ADD else -1)
                    new = (
                        (v[0], v[1] + d) if v[0] in ('sp', 'at') else ('add', split(v)[0], split(v)[1] + d)
                        if split(v)[1] + d else split(v)[0]
                    )
                if not skip:
                    if memory == 0 and m == M.MOV and source:
                        known(source)
                    if (
                        memory == 0 and m not in (M.CMP, M.TEST, M.COMISS, M.UCOMISS, M.COMISD, M.UCOMISD)
                        and not (m == M.BT)
                    ):
                        if e and e[0] == 'sp':
                            st[e] = (
                                source if m == M.MOV and i.op1_kind == K.REGISTER and width(i.op1_register) == 8
                                else ('trunc', source, width(i.op1_register))
                                if m == M.MOV and source and width(i.op1_register) >= 4 else ('const', i.immediate(1))
                                if m == M.MOV and immediate else None
                            )
                        else:
                            for k in [
                                k for k, v in st.items()
                                if stale(v, e and (*split(e), I.MemorySizeExt.size(i.memory_size)))
                            ]:
                                st[k] = None
                    for u in uses:
                        if u.access in WRITE:
                            r = whole(u.register)
                            if r != R.RSP or r == to:
                                st[r] = None
                    if to and any(u.access in WRITE and whole(u.register) == to for u in uses):
                        st[to] = new
            ip = i.next_ip
            if ip in heads:
                if ip in ins:
                    go(ip)
                break
    return reads, sites, rets, used


def given(v):
    """Whether a value is an argument, or a part of one: it is kept on the stack by the compiler, not in a variable."""
    while v and v[0] in ('zext', 'sext', 'trunc'):
        v = v[1]
    return bool(v) and v[0] == 'in'


def stale(v, to):
    """Whether a value depends on memory that a write to (address, offset, size), or a call (None), can change."""
    while v and v[0] in ('add', 'zext', 'sext', 'trunc', 'load'):
        if v[0] == 'load':
            base, d = split(v[1])
            if (
                not to or base != to[0] and not (base[0] == to[0][0] == 'at')
                or base[0] == 'at' and base[1] < to[0][1] + to[2] and to[0][1] < base[1] + v[2]
                or base[0] != 'at' and d < to[1] + to[2] and to[1] < d + v[2]
            ):
                return True
        v = v[1]
    return False


def many(todo):
    quiet, todo = todo
    QUIET.update(quiet)
    out = {}
    for a, c in todo:
        try:
            out[a] = function(a, c)
        except Exception as e:
            out[a] = '%s at %#x: %s' % (type(e).__name__, a, e)
    return out


def compiled(units, jobs):
    """{address: code} of the source's functions as the original compiler makes them, with every reference filled in"""
    import build_and_match as B, msvc
    ready = {c: msvc.prepare(c) for c in sorted({u['compiler'] for u in units})}
    out = {}

    def one(u):
        o, log = B.compile_unit(u, ROOT, ready[u['compiler']])
        if not o:
            raise SystemExit('%s does not compile:\n%s' % (u['source'], log[-800:]))
        own = {f['symbol']: f['address'] for f in u['functions']}
        for f in u['functions']:
            at, size = int(f['address'], 16), f['size']
            here = [x for x in o.by_name.get(f['symbol'], []) if x[1] > 0]
            if len(here) != 1:
                continue
            start, sec = here[0]
            data, rels = o.sections[sec]
            c = bytearray(data[start:start + size])
            for off, sym, kind in rels:
                q = off - start
                name, value, section, _ = o.symbols[sym]
                w = own.get(name, u['symbols'].get(name))
                w = w[0] if isinstance(w, list) and w else w
                if not 0 <= q < size or section != sec and not w:
                    continue
                to = at + value - start if section == sec else int(w, 16)
                if kind == 1:
                    struct.pack_into('<Q', c, q, to + struct.unpack_from('<q', c, q)[0] & (1 << 64) - 1)
                elif kind == 3:
                    struct.pack_into('<I', c, q, to - BASE + struct.unpack_from('<i', c, q)[0] & 0xffffffff)
                elif 4 <= kind <= 9:
                    struct.pack_into('<I', c, q, to - at - q - kind + struct.unpack_from('<i', c, q)[0] & 0xffffffff)
            out[at] = bytes(c)

    with ThreadPoolExecutor(jobs) as pool:
        list(pool.map(one, units))
    return out


def plain(v, sites):
    """A value for registers.json, or None"""
    # () is nothing in particular
    if not v:
        return None
    # the start of a table, less its first index
    if v[0] == 'at' and not 0x1000 <= v[1] - BASE < 0x7000000:
        return None
    if v[0] in ('in', 'const', 'at'):
        return [*v]
    if v[0] in ('ret', 'fret'):
        return ['result', [hex(sites[v[1]][0])]] if v[1] in sites and sites[v[1]][0] else None
    # nothing lies there
    if v[0] == 'load' and split(v[1])[0][0] == 'const':
        return None
    if v[0] in ('add', 'load', 'zext', 'sext', 'trunc'):
        x = plain(v[1], sites)
        return x and [v[0], x, v[2]]
    return None


def declared(names):
    """{function: how many arguments its own source gives it}, for the ones whose name says it"""
    if sys.platform == 'win32':
        import ctypes
        f = ctypes.WinDLL('dbghelp').UnDecorateSymbolName
        f.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32]
        b = ctypes.create_string_buffer(16384)
        text = {n: b.value.decode('latin-1') for n in names.values() if n[0] == '?' and f(n.encode(), b, len(b), 0)}
    else:
        tool = next(
            filter(None, map(shutil.which, ('llvm-undname', *('llvm-undname-%d' % i for i in range(30, 13, -1))))), None
        )
        if not tool:
            raise SystemExit('llvm-undname is needed')
        text = dict(
            re.findall(
                r'(?m)^(\?\S*)\n(.+)$',
                subprocess.run(
                    [tool], input='\n'.join(n for n in names.values() if n[0] == '?') + '\n', capture_output=True,
                    text=True
                ).stdout
            )
        )
    out = {}
    kinds = {}
    for a, n in names.items():
        t = text.get(n, '')
        depth = 0
        i = len(t)
        m = re.search(r'\)(?:const |const|volatile |volatile| ?__ptr64)*$', t)
        static = t.startswith(('public: static', 'protected: static', 'private: static'))
        member = t.startswith(('public: ', 'protected: ', 'private: ')) and not static
        if not m or '__cdecl' not in t or '`' in t:
            continue
        parts = 1
        cut = [m.start()]
        for i in range(m.start(), -1, -1):
            depth += (t[i] in ')>]') - (t[i] in '(<[')
            if depth == 0:
                break
            if t[i] == ',' and depth == 1:
                parts += 1
                cut.append(i)
        inside = t[i + 1:m.start()].strip()
        before = t[:i]
        while (x := re.sub(r'<[^<>]*>', '', before)) != before:
            before = x
        # it returns a pointer to a function
        if '...' in inside or t[i:i + 1] != '(' or '(' in before:
            continue
        result, _, name = before.partition('__cdecl')
        hidden = (
            member and ' operator' in name
            or not re.sub(r'\b(?:public|protected|private|virtual|static|:)\W*', '', result).strip()
            or re.search(r'\b(?:class|struct|union) [^*&]*$', result)
        )
        # one more: the place for a structure, or whether a constructor makes the virtual bases
        out[a] = (0 if inside in ('void', '') else parts) + member + bool(hidden)
        cut = [i, *reversed(cut)]
        types = [t[x + 1:y].strip() for x, y in zip(cut, cut[1:])]
        kinds[a] = [None] * bool(hidden) + ['pointer'] * member + types if inside not in ('void', '') else []
    return out, kinds


def table(O, variable, count={}, kinds={}):
    O = {**{t: ({str(k): 8 for k in range(n)}, {}, {}, {}) for t, n in OTHER.items() if t not in O}, **O}
    needs = {
        a: {p.removeprefix('home'): n for p, n in v[0].items() if p[0] != 'h' or a not in variable}
        for a, v in O.items()
    }
    for a, v in O.items():
        needs[a].update({p: n for p, n in v[0].items() if p[0] != 'h'})
    # This very source gave this code: what it reads beyond its own arguments is a leftover, such as a variable without
    # a value
    for a, n in count.items():
        if a in needs:
            needs[a] = {p: b for p, b in needs[a].items() if int(p.rstrip('f')) < n}
    # a table of jumps can hide that a register is set before it is read: what holds a pointer or a number does not come
    # in the other kind of register
    for a, k in kinds.items():
        if a in needs:
            needs[a] = {
                p: b for p, b in needs[a].items()
                if int(p.rstrip('f')) >= min(len(k), 4) or (
                    t := k[int(p.rstrip('f'))]
                ) is None or p[-1] != 'f' or re.search(r'\b(?:float|double)$', t) or not re.search(
                    r'[*&]$|^(?:unsigned |signed )?(?:int|char|short|long|__int64|bool)$|^pointer$|^enum ',
                    re.sub(r'(?: ?const| ?__ptr64)+$', '', t)
                )
            }
    up = collections.defaultdict(list)
    results = collections.defaultdict(dict)
    down = collections.defaultdict(set)
    for a, (_, sites, _, _) in O.items():   # a function reads what a function it passes its own arguments on to reads
        for to, held in sites.values():
            if to in O:
                up[to].append((a, {p for p, v in held.items() if v == ('in', p)}))
    todo = list(O)
    while todo:
        t = todo.pop()
        for a, s in up[t]:
            more = {p: n for p, n in needs[t].items() if p in s and needs[a].get(p, 0) < n}
            if more:
                needs[a].update(more)
                todo.append(a)

    def read(t, kind, n):
        if results[t].get(kind, 0) < n:
            results[t][kind] = n
            return True

    for a, (_, sites, rets, used) in O.items():
        for (kind, ip), n in used.items():
            if sites[ip][0] in O:
                read(sites[ip][0], kind, n)
        for to, held in sites.values():
            for p, v in held.items():
                # an argument comes in one kind of register: the other one held something left over
                if (p.removesuffix('f') if p.endswith('f') else p + 'f') in needs.get(to, ()):
                    continue
                if v and v[0] in ('ret', 'fret') and p in needs.get(to, ()) and sites[v[1]][0] in O:
                    read(sites[v[1]][0], v[0], needs[to][p])
        for pair in rets.values():
            for v in pair:
                if v and v[0] in ('ret', 'fret') and sites[v[1]][0] in O:
                    down[a].add((v[0], sites[v[1]][0]))
    todo = list(results)
    while todo:
        a = todo.pop()
        for kind, t in down[a]:
            if results[a].get(kind) and read(t, kind, results[a][kind]):
                todo.append(t)
    calls = {}
    for a, (_, sites, _, _) in O.items():
        by = collections.defaultdict(list)
        for to, held in sites.values():
            if to in O:
                by[to].append(held)
        for to, held in by.items():
            row = {}
            for p in needs[to]:
                v = [
                    plain(
                        h.get(p), sites
                    ) if h.get(p) else 'any' if h.get(p) == () or to in variable and int(p.rstrip('f')) > 3 else None
                    for h in held
                ]
                real = [x for x in v if x != 'any']
                row[p] = 'any' if not real else real[0] if all(x == real[0] for x in real) else None
            if row:
                calls.setdefault(a, {})[to] = row
    out = {}
    for a, q in results.items():
        if a in NOTHING:
            continue
        r = O[a][2].values()
        kind, i = ('ret', 0) if q.get('ret') else ('fret', 1)
        v = [x[i] for x in r]
        # 'through': of a call through a pointer or a table
        if v and all(x and x[0] == kind for x in v):
            out[a] = [kind, q[kind], sorted({hex(t) if (t := sites_to(O[a][1], x)) else 'through' for x in v})]
        else:
            out[a] = [kind, q[kind], None]
    return needs, calls, out


def sites_to(sites, x):
    return sites[x[1]][0]


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    a.add_argument('--code')
    a.add_argument('--out', default=str(ROOT / 'clang/registers.json'))
    a.add_argument('--objects', help='keep the object files here')
    a.add_argument('--report', help='the report of clang/build.py')
    a.add_argument('--again', metavar='REPORT', help='use what --report kept, instead of compiling everything again')
    a.add_argument('--full', metavar='FILE', help='write everything here and stop')
    a = a.parse_args()
    t0 = time.time()
    every = [
        u for p in sorted((ROOT / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units']
    ]
    units = [u for u in every if u['compiler'] == 'vs2012']
    if a.code and Path(a.code).exists():
        code = pickle.loads(Path(a.code).read_bytes())
    else:
        code = compiled(units, a.jobs)
        if a.code:
            Path(a.code).write_bytes(pickle.dumps(code))
    quiet = {
        int(v, 16): HELPERS[k] for u in units
        for k, v in [*u['symbols'].items(), *((f['symbol'], f['address']) for f in u['functions'])]
        if k in HELPERS and isinstance(v, str)
    }
    print(len(quiet), 'helpers')
    todo = sorted(code.items())
    O = {}
    with ProcessPoolExecutor(a.jobs) as pool:
        for r in pool.map(many, [(quiet, todo[i:i + 400]) for i in range(0, len(todo), 400)]):
            O.update(r)
    bad = [v for v in O.values() if isinstance(v, str)]
    O = {k: v for k, v in O.items() if not isinstance(v, str)}
    if bad:
        print(len(bad), 'functions could not be read:', bad[:3])
    # functions with `...`
    variable = {int(f['address'], 16) for u in units for f in u['functions'] if f['symbol'].endswith('ZZ')}
    for u in units:
        plain = [f for f in u['functions'] if f['symbol'][0] != '?']
        if plain:
            text = (ROOT / u['source']).read_text(encoding='latin-1')
            variable |= {
                int(f['address'], 16) for f in plain
                if re.search(r'\b%s\s*\([^(){};]*\.\.\.\s*\)' % re.escape(f['symbol']), text)
            }
    count, kinds = declared({int(f['address'], 16): f['symbol'] for u in units for f in u['functions']})
    needs, calls, results = table(O, variable, {**count, **COUNTS}, kinds)
    print('%d functions, %d s' % (len(O), time.time() - t0))
    # only what Clang's code for a file lacks is worth keeping: compile everything with all there is, and see
    needs.update({x: {str(k): 8 for k in range(n)} for x, n in OTHER.items() if x not in needs})
    everything = {}
    row = lambda x: {p: x[p] for p in sorted(x)}
    for u in every:
        own = [int(f['address'], 16) for f in u['functions']]
        near = (
            set(own) | {int(x, 16) for v in u['symbols'].values() for x in ([v] if isinstance(v, str) else v)}
            | {t for x in own for t in calls.get(x, ())}
        )
        everything[u['source']] = dict(
            needs={hex(t): row(needs[t]) for t in sorted(near) if needs.get(t)},
            calls={hex(x): {hex(t): row(q) for t, q in sorted(calls[x].items())} for x in own if x in calls},
            results={hex(x): results[x] for x in own if x in results}
        )
    if a.full:
        Path(a.full).write_text(json.dumps(everything))
        return
    with tempfile.TemporaryDirectory() as t:
        if a.again:
            report = Path(a.again)
        else:
            full = Path(t) / 'full.json'
            report = Path(t) / 'report.json'
            full.write_text(json.dumps(everything))
            r = subprocess.run(
                [
                    sys.executable, str(ROOT / 'clang/build.py'), '--registers', str(full), '--report', str(report),
                    '--jobs', str(a.jobs), *(['--out', a.objects] if a.objects else [])
                ]
            )
            if r.returncode:
                raise SystemExit('clang/build.py stopped')
        mended = json.loads(report.read_text())['mended']
        a.report and not a.again and Path(a.report).write_bytes(report.read_bytes())
    out = {}
    for source, said in sorted(mended.items()):
        f = everything[source]
        o = out[source] = dict(needs={}, calls={}, results={})
        for what, x, t in said:
            if what == 'bad':
                continue
            if what == 'result':
                if x in f['results']:
                    o['results'][x] = f['results'][x]
                continue
            if what not in ('call',):
                continue
            # with --again: an older report
            if t not in f['needs']:
                continue
            o['needs'][t] = f['needs'][t]
            if x and t in f['calls'].get(x, ()):
                o['calls'].setdefault(x, {})[t] = f['calls'][x][t]
    Path(a.out).write_text(
        '{\n' + ',\n'.join('%s: %s' % (json.dumps(k), json.dumps(v, separators=(',', ':'))) for k, v in out.items())
        + '\n}\n'
    )
    print(len(out), 'files,', Path(a.out).stat().st_size, 'bytes,', int(time.time() - t0), 's')


if __name__ == '__main__':
    main()
