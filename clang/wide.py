#!/usr/bin/env python3
"""Finds the functions in tables whose one- or two-byte result fills the whole of eax in the game's code. Writes
clang/wide.json, which clang/build.py uses.

usage: python3 clang/wide.py <Fallout4.exe> [--out clang/wide.json]      needs `pip install capstone`

Visual C++ clears eax before it sets al (xor eax, eax / setcc al), so a function that the source declares as returning a
bool also gives a right int. Some callers through a table read an int: what they call is an int in the original source,
and the declaration in the function's own file says bool. Clang only sets al, and such a caller reads what was in the
rest of eax. registers.py sees this for direct calls only. build.py lets the functions listed here return all of the
register. wide.json: {source file: [function]}; addresses only."""
import argparse, collections, json, re, struct, sys
from pathlib import Path
import capstone as C
from capstone import x86 as X

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from build_and_match import Image
MD = C.Cs(C.CS_ARCH_X86, C.CS_MODE_64)
MD.detail = True
RAX = {X.X86_REG_AL: 1, X.X86_REG_AH: 1, X.X86_REG_AX: 2, X.X86_REG_EAX: 4, X.X86_REG_RAX: 8}
# a member or other function that returns bool, char or short
NARROW = re.compile(r'@@(?:[A-Z]E[ABCD]|[YSCK])A(?:_N|[CDEFG])(?=[A-Z@_?])')


def body(image, x):
    """The instructions of a function; one without unwind data ends at the last return its jumps lead to"""
    if x in image.unwind:
        return list(MD.disasm(image.read(x, image.unwind[x][0]), x))
    out = []
    far = x
    for i in MD.disasm(image.read(x, 400), x):
        out.append(i)
        if i.group(C.CS_GRP_JUMP) and i.operands[0].type == X.X86_OP_IMM and x < i.operands[0].imm < x + 400:
            far = max(far, i.operands[0].imm)
        if (i.group(C.CS_GRP_RET) or i.id == X.X86_INS_JMP) and i.address >= far:
            break
    return out


def whole(ins):
    """Whether every way to a return sets all of eax. A result that comes from a call or a jump out may be more than
    eax, so that does not count."""
    at = {i.address: k for k, i in enumerate(ins)}
    before = collections.defaultdict(list)
    ends = []
    found = False
    for k, i in enumerate(ins):
        if i.group(C.CS_GRP_RET):
            ends.append(k)
            continue
        if i.id == X.X86_INS_JMP and not (i.operands[0].type == X.X86_OP_IMM and i.operands[0].imm in at):
            return False
        jump = i.group(C.CS_GRP_JUMP)
        to = i.operands[0].imm if jump and i.operands[0].type == X.X86_OP_IMM else None
        if to in at:
            before[at[to]].append(k)
        if i.id not in (X.X86_INS_JMP, X.X86_INS_INT3):
            before[k + 1].append(k)
    for k in ends:
        todo = [(p, False) for p in before[k]]
        seen = set()
        if not todo:
            return False
        while todo:
            if todo[-1] in seen:
                todo.pop()
                continue
            k, low = todo.pop()
            seen.add((k, low))
            i = ins[k]
            if i.group(C.CS_GRP_CALL):
                return False
            n = max([RAX.get(r, 0) for r in i.regs_access()[1]], default=0)
            if n >= 4:
                found = True
                continue
            if not before[k]:
                return False
            todo += [(p, low or n > 0) for p in before[k]]
    return found


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('image')
    a.add_argument('--out', default=str(ROOT / 'clang/wide.json'))
    a = a.parse_args()
    image = Image(a.image)
    own = {
        int(f['address'], 16): u['source'] for p in sorted((ROOT / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units'] if u['compiler'] == 'vs2012' for f in u['functions']
        if NARROW.search(f['symbol'])
    }
    table = set()
    for va, n, raw in image.sections:   # any pointer to it counts
        data = image.data[raw:raw + n]
        table.update(own.keys() & set(struct.unpack('<%dQ' % (len(data) // 8), data[:len(data) // 8 * 8])))
    out = collections.defaultdict(list)
    for x in sorted(table):
        if whole(body(image, x)):
            out[own[x]].append(hex(x))
    Path(a.out).write_bytes(
        (
            '{\n' + ',\n'.join('%s: %s' % (json.dumps(k), json.dumps(v)) for k, v in sorted(out.items())) + '\n}\n'
        ).encode()
    )
    print(
        '%d functions with a narrow result, %d in tables, %d fill eax, in %d files' % (
            len(own), len(table), sum(map(len, out.values())), len(out)
        )
    )


if __name__ == '__main__':
    main()
