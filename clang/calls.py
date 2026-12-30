"""Gives calls the arguments and results that the source's declarations leave out (registers.py says how that comes
about), in the text of LLVM's intermediate code.

fix() changes one file's code, taken before any optimization. What a function called needs and does not get is added to
the call: what the caller got itself in that place, a constant, a value loaded from memory, or the result of an earlier
call. The call then goes to f4fit$NAME, which stands for NAME. Where that is not possible it goes to f4bad$NAME, and a
function whose result can't be given is itself called f4bad$NAME: a linker must leave those out (f4_decomp_exe keeps the
game's code there)."""
import re

NAME = r'(?:"(?:[^"\\]|\\.)*"|[-\w$.]+)'
CALL = re.compile(r'^(\s*(?:%s = )?)((?:tail |notail |musttail )?)(call|invoke) (.*?)@(%s)\(' % ('%' + NAME, NAME))
THROUGH = re.compile(
    r'^(\s*(?:%s = )?)((?:tail |notail |musttail )?)(call|invoke) ([^@]*?)(%s)\(' % ('%' + NAME, '%' + NAME)
)
ENTRY = re.compile(
    r'^\s*(%s) = (?:load ptr, ptr (%s)|getelementptr (?:inbounds )?(?:nuw )?(ptr|i8), ptr (%s), i64 (\d+))(?=,|$)' % (
        ('%' + NAME,) * 3
    )
)
DEFINE = re.compile(r'^define (.*?)@(%s)\(' % NAME)
VIRTUAL = re.compile(r'\?\w+@.*?@@[EFMNUV]E[A-D]')
RENAMED = re.compile(r'(?:__\d+)+(?=@|$)')
ATTRIBUTE = re.compile(r'"[^"]*"(?:="[^"]*")?|\w+\([^()]*(?:\([^()]*\)[^()]*)*\)|align \d+')


def bare(n):
    n = n[1:-1] if n[0] == '"' else n
    return RENAMED.sub('', n.replace('\\01', '')).replace('f4_unnamed@', '?A0x@')


def close(t, i):
    """The end of the parenthesis that opens before i."""
    depth = 1
    quoted = False
    while depth:
        c = t[i]
        i += 1
        if c == '"':
            quoted = not quoted
        elif not quoted:
            depth += (c in '([{<') - (c in ')]}>')
    return i - 1


def pieces(t):
    out, depth, last, quoted = [], 0, 0, False
    for i, c in enumerate(t):
        if c == '"':
            quoted = not quoted
        elif quoted:
            pass
        elif c == ',' and not depth:
            out.append(t[last:i].strip())
            last = i + 1
        else:
            depth += (c in '([{<') - (c in ')]}>')
    return [x for x in out + [t[last:].strip()] if x]


def bits(t):
    """The bits of a type, negative for floating point; 64 for what is no plain number"""
    return (
        -32 if t == 'float' else -64 if t == 'double' else int(t[1:]) if re.fullmatch(r'i\d+', t) else 0 if t == 'void'
        else 64
    )


def result(t):
    """The type a call or function returns, from the text before its name"""
    t = ATTRIBUTE.sub('', t).strip()
    return t if t[-1:] in '}]>' and ' ' not in t else t.split()[-1] if t else 'void'


def whole(returns, b):
    """Whether a call of a type of b bits can be asked for all of rax: the source may call a bool what is an address,
    and the original passes that on as it is"""
    return 0 < b < 64 and not returns.rstrip().endswith(')') and 'cc ' not in returns


class Bad(Exception):
    pass


def function(lines, at, facts, names, told, quiet=frozenset(), defined=frozenset()):
    """One function, with its own address or None. quiet: the functions of leaves(). defined: those of its file. Returns
    its new lines and the names it uses that need a declaration."""
    head = lines[0]
    m = DEFINE.match(head)
    end = close(head, m.end())
    params = pieces(head[m.end():end])
    entry, slots, wide, extra = [], {}, {}, {}
    new = {}
    swap = {}
    declare = {}
    count = [0]
    rows = (facts['calls'].get(at) or {}) if at else {}
    kinds = [bits(p.split()[0]) for p in params]
    values = [p.split()[-1] for p in params]
    declared = [p.split()[0] for p in params]
    varargs = '...' in params

    def name():
        count[0] += 1
        return '%%f4v%d' % count[0]

    def incoming(p, n):
        """The function's own argument in a position, as 64 bits"""
        k = int(p.rstrip('f'))
        f = p.endswith('f')
        if varargs:
            raise Bad('varargs')
        if (k, f) not in new:
            if (extra.get(k) == 'double') == (not f) and k in extra:
                raise Bad('one of its arguments is of another kind')
            if k >= len(params):
                extra[k] = 'double' if f else 'i64'
                new[k, f] = ('%%f4p%d' % k, -64 if f else 64)
            elif (kinds[k] < 0) != f and k < 4:
                # the source only passes it on, so nobody noticed that it comes in a register of the other kind
                if (
                    swap.get(k, f) != f or (k, not f) in new or k in wide
                    or not re.fullmatch(r'ptr|i\d+|float|double', params[k].split()[0])
                ):
                    raise Bad('one of its arguments is of another kind')
                swap[k] = f
                new[k, f] = ('%%f4p%d' % k, -64 if f else 64)
            else:
                new[k, f] = (values[k], kinds[k])
        elif k in swap and swap[k] != f or k in extra and (extra[k] == 'double') != f:
            raise Bad('one of its arguments is of another kind')
        if k in extra and (extra[k] == 'double') != f and k < 4:
            raise Bad('one of its arguments is of another kind')
        v, b = new[k, f]
        to = '%%f4e%d%s' % (k, 'f' if f else '')
        if k < len(params) and k not in swap and 0 < b and max(b, 8) < 8 * n:
            wide[k] = b
        if (k, f) not in incoming.done:
            incoming.done.add((k, f))
            t = 'ptr' if k < len(params) and k not in swap and params[k].split()[0] == 'ptr' else None
            if k < len(params) and k not in swap and b == 64 and t is None and params[k].split()[0] != 'i64':
                raise Bad('an argument of an unusual type')
            entry.append((k, f, to, b, t))
        return to

    incoming.done = set()

    def value(v, n, f, out):
        """Puts instructions that make a value into out; returns its name, as 64 bits."""
        if v == 'any':
            return 'undef'
        if not v:
            raise Bad('a value that is not known')
        k = v[0]
        if k == 'in':
            return incoming(v[1], n)
        if k == 'const':
            return str(v[1] - (1 << 64) if v[1] >> 63 else v[1])
        if k == 'at':
            s = 'f4at$%x' % v[1]
            declare[s] = '@"%s" = external global i8' % s
            return 'ptrtoint (ptr @"%s" to i64)' % s
        if k == 'result':
            if len(v[1]) != 1:
                raise Bad('a result of several functions')
            s = slots.setdefault((v[1][0], f), '%%f4s%d' % len(slots))
            r = name()
            out.append('  %s = load i64, ptr %s' % (r, s))
            return r
        x = value(v[1], 8 if k in ('add', 'load') else v[2], f and k != 'load', out)
        r = name()
        if k == 'add':
            out.append('  %s = add i64 %s, %d' % (r, x, v[2]))
            return r
        t = 'i%d' % (8 * v[2])
        if k == 'load':
            if v[2] > 8 or not v[2]:
                raise Bad('a value of an unusual size')
            out += ['  %s.p = inttoptr i64 %s to ptr' % (r, x), '  %s.n = load %s, ptr %s.p, align 1' % (r, t, r)]
        elif v[2] >= 8:
            return x
        else:
            out.append('  %s.n = trunc i64 %s to %s' % (r, x, t))
        if v[2] == 8:
            return r + '.n'
        out.append('  %s = %s %s %s.n to i64' % (r, 'sext' if k == 'sext' else 'zext', t, r))
        return r

    pointers = {
        m.group(1): m.group(2)
        for m in (re.match(r'\s*(%%%s) = ptrtoint ptr (%%%s) to i(?:8|16|32)$' % (NAME, NAME), x) for x in lines) if m
    }
    cut = {
        m.group(1)
        for m in (
            re.match(r'\s*(%%%s) = trunc (?:nuw |nsw )*i64 %%%s to i(?:8|16|32)$' % (NAME, NAME), x) for x in lines
        )
        if m
    }

    def arguments(args, need, row, out):
        """The arguments of a call with what is missing"""
        args = list(args)
        missing = {}
        changed = False
        for p, n in need.items():
            k = int(p.rstrip('f'))
            f = p.endswith('f')
            b = bits(args[k].split()[0]) if k < len(args) else 0
            v = (row or {}).get(p, None if row is None or p not in row else 'any')
            if k < len(args) and ((b < 0) == f or k > 3):
                if b < 0 or max(b, 8) >= 8 * n:
                    continue
                # an address that the source calls a byte or an int: Visual C++ leaves it whole in the register
                if n == 8 and (q := pointers.get(args[k].split()[-1])):
                    changed = True
                    r = name()
                    out.append('  %s = ptrtoint ptr %s to i64' % (r, q))
                    args[k] = 'i64 ' + r
                    continue
                changed = True
                r = name()
                v = row and row.get(p)
                if (
                    v and v[0] == 'in' and k < len(params)
                    and kinds[int(v[1].rstrip('f'))if int(v[1].rstrip('f')) < len(params) else 0] == b
                ):
                    try:
                        args[k] = 'i64 ' + incoming(v[1], n)
                        continue
                    except Bad:
                        pass
                # the callee reads more than the source passes, and what the original has there is not known
                if n == 8 and args[k].split()[-1] in cut:
                    told('cut', at, '%s %d %s' % (args[k], k, v))
                out.append(
                    '  %s = %s i%d %s to i64' % (
                        r, 'sext' if ' signext ' in args[k] else 'zext', b, args[k].split()[-1]
                    )
                )
                args[k] = 'i64 ' + r
            elif k < len(args) and str(k) in need and str(k) + 'f' in need:
                # Windows x64 uses one argument position for either register bank.
                # A forwarded XMM value must not replace an explicit pointer
                # (or vice versa) when analysis reports both as live.
                continue
            elif v != 'any' or k not in missing and k >= len(args):
                missing[k] = missing.get(k, []) + [(p, n, f, v)]
        for k in sorted(missing):
            real = [x for x in missing[k] if x[3] != 'any'] or missing[k][:1]
            if len(real) > 1:
                raise Bad('two kinds of argument in one place')
            p, n, f, v = real[0]
            x = value(v, n, f, out)
            changed = True
            if f and k < 4 and x != 'undef':
                r = name()
                out.append('  %s = bitcast i64 %s to double' % (r, x))
                x = r
            while len(args) <= k:
                args.append('i64 undef')
            args[k] = ('double ' if f and k < 4 else 'i64 ') + x
        return args if changed else None

    body = []
    calls = []
    mended = False
    tables = facts.get('tables', {}).get(at) if at else None
    entries = {}
    if tables:   # tables.py: what the original has in the registers at calls through a table
        for x in lines[1:]:
            if d := ENTRY.match(x):
                entries[d.group(1)] = d.groups()[1:]
        through = [c.group(5) for x in lines[1:] if (c := THROUGH.match(x))]

    def place(callee):
        """The place in its table, in bytes, of what is called"""
        d = entries.get(callee)
        g = entries.get(d[0]) if d and d[0] else None
        if g and g[1]:
            return str(int(g[3]) * (8 if g[1] == 'ptr' else 1))
        return next(iter(tables)) if len(through) == len(tables) == 1 else None

    def state():
        return dict(extra), dict(new), dict(wide), dict(slots), dict(swap), list(entry), set(incoming.done)

    def back(saved):
        for x, y in zip((extra, new, wide, slots, swap), saved):
            x.clear()
            x.update(y)
        entry[:] = saved[5]
        incoming.done = saved[6]

    # it returns what a call through a pointer or a table gave it
    late = bool(at and 'through' in ((facts['results'].get(at) or [0, 0, None])[2] or ()))
    for line in lines[1:]:
        c = CALL.match(line) if '@' in line else None
        if tables and not c and (c := THROUGH.match(line)):
            row = tables.get(place(c.group(5)), {})
            e = close(line, c.end())
            args = pieces(line[c.end():e])
            if not c.group(4).rstrip().endswith(')') and '...' not in args:
                for p, v in sorted(row.items()):   # each by itself: one that can't be had does not matter to the others
                    k = int(p.rstrip('f'))
                    if k < len(args):
                        continue
                    own = int(v[1].rstrip('f')) if v[0] == 'in' else len(params)
                    saved = state()
                    out = []
                    try:
                        more = arguments(args, {p: 4 if own < len(params) and 0 < kinds[own] <= 32 else 8}, {p: v}, out)
                    except Bad:
                        back(saved)
                        continue
                    # these registers may hold anything: no reason to doubt the declaration
                    if len(swap) > len(saved[4]):
                        back(saved)
                        continue
                    args = more
                    body += out
                    mended = True
                    told('table', at, place(c.group(5)))
                line = '%s%s%s %s%s(%s%s' % (
                    c.group(1), c.group(2).replace('musttail', 'tail'), c.group(3), c.group(4), c.group(5),
                    ', '.join(args), line[e:]
                )
        if late and (not c or c.re is THROUGH) and (c := THROUGH.match(line)):
            body.append(None)
            calls.append((len(body) - 1, line, c, close(line, c.end()), ['through']))
            continue
        if c and c.re is THROUGH:
            body.append(line)
            continue
        if not c or c.group(5).startswith('llvm.') or ' asm ' in c.group(4):
            body.append(line)
            continue
        e = close(line, c.end())
        to = names.get(bare(c.group(5))) or []
        body.append(None)
        calls.append((len(body) - 1, line, c, e, to))
    same = unchanged(lines, values, declared) if at and not varargs else {}
    for i, line, c, e, to in calls:   # the arguments
        need = next((facts['needs'][t] for t in to if t in facts['needs']), None)
        out = []
        args = pieces(line[c.end():e])
        t = next((t for t in to if t in rows), to[0] if to else None)
        body[i] = [out, line, c, e, args, t, None]
        if '...' in args or c.group(4).rstrip().endswith(')'):
            continue
        # an argument passed on as it came, in the same place, keeps its register: the source may take a pointer for a
        # number, and Visual C++ never touched it. In another place it was moved, which clears the upper half
        if same and to and bare(c.group(5)) not in defined:
            for k, v in enumerate(args):
                if v.startswith('i32 ') and (p := same.get(v.split()[-1])) is not None and str(p) == str(k):
                    saved = state()
                    try:
                        args[k] = 'i64 ' + incoming(str(p), 8)
                        body[i][6] = args
                    except Bad:
                        back(saved)
        if not need:
            continue
        saved = state()
        held = body[i][6]
        try:
            body[i][6] = arguments(args, need, rows.get(t) if at else None, out)
        except Bad as x:
            out.clear()
            body[i][6] = x
            back(saved)
        if body[i][6] is not None:
            told('call', at, t)
        elif held:
            body[i][6] = held
        if isinstance(body[i][6], Bad):
            told(
                'bad', at, '%s: %s %s' % (body[i][6], t, [(p, n, (rows.get(t) or {}).get(p)) for p, n in need.items()])
            )
    # the function's own result
    want = facts['results'].get(at) if at else None
    mine = result(m.group(1))
    gives = None
    wrong = None
    if want and not any(' sret(' in p for p in params):
        kind, n, source = want
        b = bits(mine)
        f = kind == 'fret'
        if f and b < 0 or not f and b and max(b, 8) >= 8 * n:
            want = None
        elif source and (b or source != ['through']):
            gives = (
                'double' if f else 'i64', [slots.setdefault((s, f), '%%f4s%d' % len(slots)) for s in source], source
            )
        elif not f and b > 0:
            gives = ('i64', None, None)
        elif not f and not b:
            # the source has it return nothing; its callers get what its last call left in rax
            gives = ('i64', ['%f4last'], None)
        else:
            wrong = 'a result it does not return'
        # all of xmm0
        if want and f and mine.endswith('>'):
            want = wrong = gives = None
        if want:
            told('result', at, None)
    if gives and gives[2] and len(gives[2]) > 1:   # the last call counts, whichever it was
        first = gives[1][0]
        for s in gives[2]:
            slots[s, gives[0] == 'double'] = first
    done = set()
    out = [head]
    changed = bool(gives) or mended
    for x in body:
        if not isinstance(x, list):
            out.append(x)
            continue
        before, line, c, e, args, t, fixed = x
        callee = c.group(5)
        plain = callee.strip('"')
        tail = line[e:]
        start = c.group(1)
        returns = c.group(4)
        keep = [(s, f) for (s, f) in slots if t == s]
        after = []
        if keep:
            if len(keep) > 1 or c.group(3) == 'invoke':
                wrong = 'a result it does not return'
                out.append(line)
                continue
            (s, f) = keep[0]
            done.add((s, f))
            r = result(returns)
            b = bits(r)
            if b == 0:
                start = '  %s = ' % (v := name())
                returns = 'double ' if f else 'i64 '
                r = returns.strip()
                b = -64 if f else 64
            else:
                v = start.strip().removesuffix(' =') or name()
                start = '  %s = ' % v
            if (b < 0) != f or r[:1] in '{[<%':
                wrong = 'a result it does not return'
                out.append(line)
                continue
            if whole(returns, b):
                q = name()
                start = '  %s = ' % q
                returns = 'i64 '
                after = ['  store i64 %s, ptr %s' % (q, slots[s, f]), '  %s = trunc i64 %s to %s' % (v, q, r)]
            elif b in (-64, 64):
                after = ['  store %s %s, ptr %s' % (r, v, slots[s, f])]
            else:
                q = name()
                after = (
                    ['  %s.i = bitcast float %s to i32' % (q, v)] * (b < 0)
                    + [
                        '  %s = zext i%d %s to i64' % (q, abs(b), q + '.i' if b < 0 else v),
                        '  store i64 %s, ptr %s' % (q, slots[s, f])
                    ]
                )
        if fixed is None and not keep:
            out.append(line)
            continue
        to = ('f4bad$' if isinstance(fixed, Bad) else 'f4fit$') + plain
        declare[to] = 'declare void @"%s"()' % to
        use = args if fixed is None or isinstance(fixed, Bad) else fixed
        if t == 'through':
            del declare[to]
        out += (
            before
            + [
                '%s%s%s %s%s(%s%s' % (
                    start, c.group(2).replace('musttail', 'tail'), c.group(3), returns,
                    callee if t == 'through' else '@"%s"' % to, ', '.join(use), tail
                )
            ]
            + after
        )
        changed = True
    if not changed and not entry and not wrong:
        return lines, declare
    if any(k not in done for k in slots) and not wrong:
        wrong = 'a result it does not return'
    top = (
        ['  %s = alloca i64, align 8' % s for s in sorted(set(slots.values()))]
        + ['  store i64 undef, ptr %s' % s for s in sorted(set(slots.values()))]
    )
    rename = {}
    if gives and gives[1] == ['%f4last']:
        # 0: what it found where it calls nothing, such as no function in a pointer
        top += ['  %f4last = alloca i64, align 8', '  store i64 0, ptr %f4last']
        again = [head]
        for x in out[1:]:
            c = (CALL.match(x) if '@' in x else None) or THROUGH.match(x)
            if not c or c.group(3) == 'invoke' or c.group(5).startswith(('llvm.', '"llvm.')) or ' asm ' in c.group(4):
                again.append(x)
                continue
            t = result(c.group(4))
            b = bits(t)
            callee = c.group(5)
            v = c.group(1).strip().removesuffix(' =').strip()
            if b < 0 or t[:1] in '{[<%' or bare(callee) in quiet:
                again.append(x)
                continue
            if not b:
                v = name()
                plain = callee.strip('"')
                if callee[0] != '%' and not plain.startswith(('f4fit$', 'f4bad$')):
                    callee = '"f4fit$%s"' % plain
                    declare['f4fit$' + plain] = 'declare void @%s()' % callee
                x = '  %s = %s%s i64 %s%s(%s' % (
                    v, c.group(2).replace('musttail', 'tail'), c.group(3), '' if callee[0] == '%' else '@', callee,
                    x[c.end():]
                )
            elif whole(c.group(4), b) and 8 * want[1] > max(b, 8):
                # a call of a type that is smaller than what the callers get
                q = name()
                plain = callee.strip('"')
                if callee[0] != '%' and not plain.startswith(('f4fit$', 'f4bad$')):
                    callee = '"f4fit$%s"' % plain
                    declare['f4fit$' + plain] = 'declare void @%s()' % callee
                again += (
                    [
                        '  %s = %s%s i64 %s%s(%s' % (
                            q, c.group(2).replace('musttail', 'tail'), c.group(3), '' if callee[0] == '%' else '@',
                            callee, x[c.end():]
                        ),
                        '  store i64 %s, ptr %%f4last' % q
                    ]
                    + ['  %s = trunc i64 %s to %s' % (v, q, t)] * bool(v)
                )
                continue
            elif not v:
                v = name()
                x = '  %s = %s' % (v, x.strip())
            again.append(x)
            if t == 'ptr':
                q = name()
                again += ['  %s = ptrtoint ptr %s to i64' % (q, v), '  store i64 %s, ptr %%f4last' % q]
            elif b in (0, 64):
                again.append('  store i64 %s, ptr %%f4last' % v)
            else:
                q = name()
                again += ['  %s = zext i%d %s to i64' % (q, b, v), '  store i64 %s, ptr %%f4last' % q]
        out = again
    for k in wide:   # a wider argument than the source says; the source's part of it is cut out
        v = values[k]
        params[k] = 'i64 ' + v
        rename[v] = '%%f4w%d' % k
        top.append('  %%f4w%d = trunc i64 %s to i%d' % (k, v, wide[k]))
    for k, f in swap.items():
        v = rename[values[k]] = '%%f4s%dc' % k
        q = '%%f4s%dw' % k
        params[k] = '%s %%f4p%d' % ('double' if f else 'i64', k)
        top.append('  %s = %s' % (q, 'bitcast double %%f4p%d to i64' % k if f else 'add i64 %%f4p%d, 0' % k))
        old = declared[k]
        if old == 'ptr':
            top.append('  %s = inttoptr i64 %s to ptr' % (v, q))
        elif old == 'float':
            top += ['  %s.n = trunc i64 %s to i32' % (q, q), '  %s = bitcast i32 %s.n to float' % (v, q)]
        elif old in ('double', 'i64'):
            top.append('  %s = bitcast i64 %s to %s' % (v, q, old))
        else:
            top.append('  %s = trunc i64 %s to %s' % (v, q, old))
    text = out[1:]
    if rename:
        r = re.compile(r'(?:%s)(?![-\w$.])' % '|'.join(re.escape(v) for v in rename))
        text = [r.sub(lambda x: rename[x.group()], x) for x in text]
    for k, f, to, b, t in entry:
        v = values[k] if k < len(params) and k not in extra and k not in swap else '%%f4p%d' % k
        if t == 'ptr':
            top.append('  %s = ptrtoint ptr %s to i64' % (to, v))
        elif k in wide or b == 64:
            top.append('  %s = add i64 %s, 0' % (to, v))
        elif b == -64:
            top.append('  %s = bitcast double %s to i64' % (to, v))
        elif b == -32:
            top += ['  %s.i = bitcast float %s to i32' % (to, v), '  %s = zext i32 %s.i to i64' % (to, to)]
        else:
            top.append('  %s = zext i%d %s to i64' % (to, b, v))
    for k in range(len(params), max(extra, default=-1) + 1):
        params.append('%s %%f4p%d' % (extra.get(k, 'i64'), k))
    before = head[:m.end()]
    if gives:
        i = before.rindex(mine, 0, m.start(2))
        sign = ' signext ' in before
        before = re.sub(r'\b(?:noundef|zeroext|signext) ', '', before[:i]) + gives[0] + before[i + len(mine):]
        again = []
        for x in text:
            r = re.match(r'(\s*)ret (\S+)(?: ([^,\s]+))?(.*)$', x)
            if not r:
                again.append(x)
                continue
            v = name()
            if gives[1]:
                again += [
                    '  %s = load %s, ptr %s' % (v, gives[0], gives[1][0]), '  ret %s %s%s' % (gives[0], v, r.group(4))
                ]
            else:
                again += [
                    '  %s = %s %s %s to i64' % (v, 'sext' if sign else 'zext', r.group(2), r.group(3)),
                    '  ret i64 %s%s' % (v, r.group(4))
                ]
        text = again
    head = before + ', '.join(params) + head[end:]
    if wrong:   # not this function, then
        told('bad', at, wrong)
        n = m.group(2).strip('"')
        head = re.sub(
            r'\b(?:linkonce_odr|weak_odr|linkonce|weak|internal) ', '', head
        ).replace(m.group(2) + '(', '"f4bad$%s"(' % n, 1)
        head = re.sub(r' comdat(?:\(\$?%s\))?(?= )' % NAME, '', head)
        declare[n] = 'declare void @%s()' % m.group(2)
    label = 1 if text and re.match(r'(?:%s):' % NAME, text[0]) else 0
    return [head] + text[:label] + top + text[label:], declare


def unchanged(lines, values, declared):
    """{value: position} of what a function reads of its own 32-bit arguments in registers, where it never changes
    them"""
    home = {}
    out = {}
    for x in lines[1:]:
        if (m := re.match(r'\s*store i32 (%s), ptr (%s)(?=,|$)' % (('%' + NAME,) * 2), x)) and m.group(1) in values[:4]:
            home[m.group(2)] = values.index(m.group(1))
    if not home:
        return out
    uses = {h: 0 for h in home}
    for x in lines[1:]:
        for h in home:
            if (
                h not in x or not re.search(re.escape(h) + r'(?![-\w$.])', x)
                or re.match(r'\s*(?:%s = alloca|call void @llvm\.(?:lifetime|dbg))' % re.escape(h), x)
            ):
                continue
            if m := re.match(r'\s*(%s) = load i32, ptr %s(?=,|$)' % ('%' + NAME, re.escape(h)), x):
                out[m.group(1)] = home[h]
            else:
                # the store itself, or something that may change it
                uses[h] += 1
    return {v: k for v, k in out.items() if all(uses[h] == 1 for h, p in home.items() if p == k)}


def leaves(lines, names):
    """The functions of a file that call nothing and have no address in the game: Visual C++ always put them into their
    callers, so what they return never was the result of a call"""
    calls = {}
    at = None
    for x in lines:
        if m := DEFINE.match(x):
            at = calls.setdefault(bare(m.group(2)), set())
        elif x == '}':
            at = None
        elif (
            at is not None and (c := (CALL.match(x) if '@' in x else None) or THROUGH.match(x))
            and not c.group(5).startswith(('llvm.', '"llvm.')) and ' asm ' not in c.group(4)
        ):
            at.add(bare(c.group(5)))
    out = {n for n in calls if n not in names}
    while less := {n for n in out if calls[n] - out}:
        out -= less
    return out


def through(lines, unit, own, defined):
    """[place, method] of the virtual functions that Clang calls directly in a function and Visual C++ through the
    object's table: its object file never names them. Clang takes a member that is an object to be of exactly its
    declared class; the source often declares a base there. The place is the namespace around the function called, the
    caller's address, or *."""
    text = {}
    out = []
    for x in lines[1:]:
        m = re.match(r'\s*(%%%s) = (\w+)' % NAME, x)
        if m:
            text[m.group(1)] = m.group(2)
        c = CALL.match(x) if '@"?' in x else None
        n = bare(c.group(5)) if c else ''
        if not c or not VIRTUAL.match(n) or n in unit['symbols'] or n in own:
            continue
        args = pieces(x[c.end():close(x, c.end())])
        # what a class calls of its own bases
        if n in defined and not any(text.get(a.split()[-1]) == 'getelementptr' for a in args[:2]):
            continue
        ns = re.search(r'@(ns_\w+)@', n)
        out.append(
            (
                ns.group(1) if ns else own.get(bare(DEFINE.match(lines[0]).group(2)), '*'),
                re.match(r'\?(\w+)@', n).group(1)
            )
        )
    return out


def outside(head):
    """The declaration for a function's definition, from the definition's first line."""
    m = DEFINE.match(head)
    end = close(head, m.end()) + 1
    before = re.sub(r'\b(?:linkonce_odr|weak_odr|linkonce|weak|internal|private|available_externally) ', '', head[:end])
    group = re.search(
        r' (#\d+)',
        re.sub(NAME, lambda q: q.group() if q.group()[0] != '"' else '"' + 'x' * (len(q.group()) - 2) + '"', head[end:])
    )
    return re.sub(r'^define', 'declare', before) + (' ' + group.group(1) if group else '')


def clear(ir):
    """Clears the upper half of a register that carries a 32-bit argument. Clang leaves there what it finds, as it may,
    and Visual C++ does in effect clear it whenever it moves the number. That matters where the source takes an argument
    for smaller than it is, such as the length memset is called with."""
    lines = ir.split('\n')
    defined = {m.group(2) for m in map(DEFINE.match, lines) if m}
    out = []
    for x in lines:
        c = CALL.match(x) or THROUGH.match(x) if 'i32 ' in x and '(' in x else None
        if (
            c and c.group(2) != 'musttail ' and '...' not in c.group(4) and c.group(5) not in defined
            and not c.group(5).startswith('llvm.')
        ):
            a, z = c.end(), close(x, c.end())
            args = pieces(x[a:z])
            changed = False
            for n, v in enumerate(args[:4]):
                m = re.match(r'i32 ((?:noundef )?)(%%%s)$' % NAME, v)
                if m:
                    new = '%%f4z.%d' % len(out)
                    out.append('  %s = zext i32 %s to i64' % (new, m.group(2)))
                    args[n] = 'i64 ' + m.group(1) + new
                    changed = True
            if changed:
                x = x[:a] + ', '.join(args) + x[z:]
        out.append(x)
    return '\n'.join(out)


def unwinding(ir, unit, found, told):
    """Leaves out calls in the clean-up after an exception that the original compiler's code does not have: it saw that
    nothing there can throw. names.py follows its clean-up code and knows the address of whatever that calls; found:
    what it says of this file."""
    known = {*unit['symbols'], *(f['symbol'] for f in unit['functions']), *found}
    there = {bare(m.group(2)) for m in map(DEFINE.match, ir.split('\n')) if m}

    def drop(m):
        n = bare(m.group('name'))
        if n in known or n in there or n.startswith(('llvm.', '__')):
            return m.group()
        told('unwinding', None, n)
        return m.group('pad') + 'br label ' + m.group('to') if m.group('to') else ''

    return re.sub(
        r'(?m)^(?P<pad>[ \t]*)(?:call|invoke) void @(?P<name>%s)\([^\n]*\[ "funclet"\(token [^\n]*?\) \](?:, ![^\n]*|\n\s*to label (?P<to>%%%s) unwind label [^\n]*)?$' % (
            NAME, NAME
        ),
        drop, ir
    )


def fix(ir, unit, facts, told=lambda *x: None):
    """The code of one file with its calls mended. facts: this file's part of registers.json, and of tables.json as
    'tables'. told(what, function, called) hears about every place that needed it."""
    names = {k: ([v] if isinstance(v, str) else v) for k, v in unit['symbols'].items()}
    names.update({f['symbol']: [f['address']] for f in unit['functions']})
    own = {f['symbol']: f['address'] for f in unit['functions']}
    lines = ir.split('\n')
    out = []
    declare = {}
    i = 0
    moved = set()
    quiet = leaves(lines, names)
    defined = {bare(m.group(2)) for m in map(DEFINE.match, lines) if m}
    while i < len(lines):
        m = DEFINE.match(lines[i])
        if not m:
            out.append(lines[i])
            i += 1
            continue
        j = i
        while lines[j] != '}':
            j += 1
        n = bare(m.group(2))
        # Visual C++ calls this one where the game has it, so nobody ever compared the body the source gives it
        if n not in own and isinstance(unit['symbols'].get(n), str) and n[:4] not in ('??_7', '??_R'):
            out.append(outside(lines[i]))
            told('outside', n, None)
            i = j + 1
            continue
        for x in through(lines[i:j], unit, own, defined):
            told('through', *x)

        def hear(what, at, about):
            told(what, at, about)
            # build.py puts this one into its callers, whose registers are known
            if what == 'bad' and at is None:
                told('within', n, about)

        new, more = function(lines[i:j], own.get(n), facts, names, hear, quiet, defined)
        declare.update(more)
        if new is not lines and new[0] != lines[i]:
            moved.add(m.group(2))
        out += new
        i = j
    if moved:   # a function that takes or returns more than before is called from its own file like any other
        for i, x in enumerate(out):
            c = CALL.match(x) if '@' in x else None
            if c and c.group(5) in moved:
                n = 'f4fit$' + c.group(5).strip('"')
                declare[n] = 'declare void @"%s"()' % n
                out[i] = x[:c.start(5)] + '"%s"' % n + x[c.end(5):]
    return clear('\n'.join(out + [''] + list(declare.values()) + ['']))
