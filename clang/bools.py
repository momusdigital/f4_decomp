"""Makes a bool in Clang's intermediate code what it is to Visual C++: a byte, true when it is not 0.

Clang takes it to be 0 or 1 everywhere. It looks at the lowest bit, or compares with 1, and what it copies, passes on or
returns is 0 or 1 as well. Visual C++ compares with 0 and moves the byte as it is. The source calls bytes bool that hold
more in the game: the first letter of a name, the key of a table. Used by build.py, before calls.py."""
import re

NAME = r'%(?:"[^"]*"|[-\w$.]+)'
VALUE = r'(?:%s|true|false|undef|poison)' % NAME
LOAD = re.compile(r'^(\s*(%s) = load (?:atomic )?(?:volatile )?i8, .*?)(?:, !range !\d+)?(?:, !noundef !\d+)?$' % NAME)
TRUNC = re.compile(r'^\s*(%%loadedv\d*) = trunc (?:nuw )?i8 (%s) to i1$' % NAME)
ZEXT = re.compile(r'^(\s*%s = )zext i1 (%s) to (i\d+)(.*)$' % (NAME, NAME))
FLOAT = re.compile(r'^(\s*%s = uitofp (?:nneg )?)i1 (%s)( to .*)$' % (NAME, NAME))
# what ?: gives; that of && and || has no name, and is 0 or 1 to Visual C++ as well
EITHER = re.compile(r'^\s*(%%cond(?:-lvalue)?\d*) = (?:phi i1 (\[.*\])|select i1 (%s), i1 (%s), i1 (%s))(?:, ![^\[\]]*)?$' % (VALUE, VALUE, VALUE))
FROM = re.compile(r'\[ (%s), (%s) \]' % (VALUE, NAME))
ARG = re.compile(r'\bi1 ((?:(?:noundef|inreg|returned) )*zeroext(?: (?:noundef|returned))*) (%s)(?=[,)])' % VALUE)
GIVES = re.compile(r'\bzeroext i1 (?=[@%])')
CALL = re.compile(r'^\s*(?:(%s) = )?((?:tail |notail |musttail )?)(call|invoke) ' % NAME)
TO = re.compile(r'\bto label (%s) unwind ' % NAME)
VARIADIC = re.compile(r' \([^()@%]*, \.\.\.\) (?=[@%])')
LABEL = re.compile(r'^("[^"]*"|[-\w$.]+):')


def raw(name):
    return '%"f4b.' + name[2:] if name[1] == '"' else '%f4b.' + name[1:]


def function(lines):
    head = lines[0]
    gives = bool(GIVES.search(head.split('@', 1)[0] + '@'))
    byte = {}
    top = []
    count = [0]

    def parameter(m):
        byte[m.group(2)] = raw(m.group(2))
        top.append('  %s = icmp ne i8 %s, 0' % (m.group(2), byte[m.group(2)]))
        return 'i8 %s %s' % (m.group(1), byte[m.group(2)])

    at = head.index('@')
    head = GIVES.sub('zeroext i8 ', head[:at] + '@') [:-1] + ARG.sub(parameter, head[at:])
    out = [head]
    later = {}
    for x in lines[1:]:   # which bytes are known, wherever they are used
        if m := TRUNC.match(x):
            byte[m.group(1)] = m.group(2)
        elif (m := CALL.match(x)) and m.group(1) and GIVES.search(x):
            byte[m.group(1)] = raw(m.group(1))
        elif gives and (m := re.match(r'\s*(%s) = load i1, ptr %%retval\b' % NAME, x)):
            byte[m.group(1)] = raw(m.group(1))
    known = lambda v: v[0] != '%' or v in byte
    more = [m for x in lines[1:] if (m := EITHER.match(x))]
    while more:   # one may be a side of another
        now = [
            m for m in more
            if all(map(known, [v for v, _ in FROM.findall(m.group(2))] if m.group(2) else m.group(4, 5)))
        ]
        if not now:
            break
        for m in now:
            byte[m.group(1)] = raw(m.group(1))
        more = [m for m in more if m not in now]

    def value(v, before):
        if v[0] != '%':
            return {'true': '1', 'false': '0'}.get(v, v)
        if v in byte:
            return byte[v]
        count[0] += 1
        n = '%%f4b%d' % count[0]
        before.append('  %s = zext i1 %s to i8' % (n, v))
        return n

    k = 1
    first = True
    while k < len(lines):
        x = lines[k]
        k += 1
        if first and x.strip():
            first = False
            if LABEL.match(x):
                out += [x, *top]
                continue
            out += top
        if (m := LABEL.match(x)) and '%' + m.group(1) in later:
            out += [x, *later.pop('%' + m.group(1))]
            continue
        if m := LOAD.match(x):
            if k < len(lines) and (t := TRUNC.match(lines[k])) and t.group(2) == m.group(2):
                x = m.group(1)
            out.append(x)
            continue
        if m := TRUNC.match(x):
            out.append('  %s = icmp ne i8 %s, 0' % m.groups())
            continue
        if (m := ZEXT.match(x)) and m.group(2) in byte:
            out.append(
                '%sor i8 %s, 0' % (m.group(1), byte[m.group(2)]) if m.group(3) == 'i8'
                else '%szext i8 %s to %s%s' % (m.group(1), byte[m.group(2)], m.group(3), m.group(4))
            )
            continue
        if (m := FLOAT.match(x)) and m.group(2) in byte:
            out.append('%si8 %s%s' % (m.group(1), byte[m.group(2)], m.group(3)))
            continue
        if (m := EITHER.match(x)) and m.group(1) in byte:
            v = m.group(1)
            if m.group(2):
                sides = ', '.join('[ %s, %s ]' % (value(a, out), b) for a, b in FROM.findall(m.group(2)))
                out.append('  %s = phi i8 %s' % (byte[v], sides))
            else:
                out.append('  %s = select i1 %s, i8 %s, i8 %s' % (
                    byte[v], m.group(3), value(m.group(4), out), value(m.group(5), out)
                ))
            out.append('  %s = icmp ne i8 %s, 0' % (v, byte[v]))
            continue
        if m := CALL.match(x):
            before = []
            x = ARG.sub(lambda a: 'i8 %s %s' % (a.group(1), value(a.group(2), before)), x)
            x = VARIADIC.sub(lambda t: re.sub(r'\bi1\b', 'i8', t.group()), x, count=1)
            if GIVES.search(x):
                x = GIVES.sub('zeroext i8 ', x, count=1)
                v = m.group(1)
                if v:
                    x = x.replace(v + ' = ', byte[v] + ' = ', 1)
                    after = '  %s = icmp ne i8 %s, 0' % (v, byte[v])
                    if m.group(3) == 'invoke':
                        out += before + [x]
                        x = lines[k] if not TO.search(x) else x
                        later.setdefault(TO.search(x).group(1), []).append(after)
                        if out[-1] is not x:
                            out.append(x)
                            k += 1
                        continue
                    out += before + [x] + ([after] if m.group(2) != 'musttail ' else [])
                    continue
            out += before + [x]
            continue
        if gives:
            before = []
            if re.match(r'\s*%retval = alloca i1\b', x):
                x = x.replace('alloca i1', 'alloca i8', 1)
            elif m := re.match(r'(\s*store )i1 (%s)(, ptr %%retval\b.*)$' % VALUE, x):
                x = '%si8 %s%s' % (m.group(1), value(m.group(2), before), m.group(3))
            elif m := re.match(r'(\s*)(%s) = load i1(, ptr %%retval\b.*)$' % NAME, x):
                out += [
                    '%s%s = load i8%s' % (m.group(1), byte[m.group(2)], m.group(3)),
                    '%s%s = icmp ne i8 %s, 0' % (m.group(1), m.group(2), byte[m.group(2)])
                ]
                continue
            elif m := re.match(r'(\s*ret )i1 (%s)(.*)$' % VALUE, x):
                x = '%si8 %s%s' % (m.group(1), value(m.group(2), before), m.group(3))
            out += before
        out.append(x)
    if later:
        raise ValueError('an invoke whose block does not follow: %s' % list(later))
    # numbered values have to come in order, and these are now set later
    moved = {v: '%f4c.' + v[1:] for v in byte if v[1:].isdigit()}
    return [re.sub(r'%\d+\b', lambda m: moved.get(m.group(), m.group()), x) for x in out] if moved else out


def fix(code):
    lines = code.split('\n')
    out = []
    i = 0
    while i < len(lines):
        x = lines[i]
        if x.startswith('define '):
            j = i
            while lines[j] != '}':
                j += 1
            out += function(lines[i:j])
            i = j
            continue
        if x.startswith('declare '):
            x = re.sub(r'\bi1 ((?:noundef )?zeroext)(?=[ ,)])', r'i8 \1', GIVES.sub('zeroext i8 ', x))
        out.append(x)
        i += 1
    return '\n'.join(out)
