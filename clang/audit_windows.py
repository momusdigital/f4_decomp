"""Screen Windows x64 builds for lost SIMD alignment and shifted fields."""
import argparse
import json
import re
import struct
import sys
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from build_and_match import Image

ARGS = ('rcx', 'rdx', 'r8', 'r9')
MEM = re.compile(r'\[(r\w+)(?: \+ (0x[0-9a-f]+|\d+))?\]$')
SIMD = {'movaps', 'movapd', 'movdqa', 'mulps', 'addps', 'subps', 'divps',
        'andps', 'xorps', 'orps', 'maxps', 'minps'}
CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def trace(code, address, fields=None):
    # MSVC 2012 c2 StkSetStackAlignment and stackpack allow different frame
    # layouts. Compare residues at calls, never absolute slots across builds.
    aliases = {reg: (reg, 0) for reg in ARGS}
    calls, aligned = [], {}
    for pc, _, op, operands in CS.disasm_lite(code, address):
        dst, _, src = operands.partition(', ')
        if fields is not None and op != 'call' and '[' in operands:
            m = MEM.search(dst) or MEM.search(src)
            if m and m[1] not in ('rsp', 'rbp', 'rip'):
                base, bias = aliases.get(m[1], (m[1], 0))
                offset = bias + int(m[2] or '0', 0)
                if base != 'rsp' and offset >= 8:
                    fields.add(offset)
        if op == 'call':
            if dst.startswith('0x'):
                for reg in ARGS:
                    base, offset = aliases.get(reg, (None, 0))
                    if base == 'rsp':
                        calls.append((pc, int(dst, 16), reg, offset))
            for reg in (*ARGS, 'rax', 'r10', 'r11'):
                aliases.pop(reg, None)
            continue
        if op.startswith(('j', 'ret')) or op == 'int3':
            aliases.clear()
            continue
        if op in SIMD and 'xmmword ptr' in operands:
            m = MEM.search(dst) or MEM.search(src)
            if m and m[1] in aliases:
                base, offset = aliases[m[1]]
                if base in ARGS and (offset + int(m[2] or '0', 0)) % 16 == 0:
                    aligned[base] = pc
        if op in ('cmp', 'test', 'push') or not dst.startswith(('r', 'e')):
            continue
        key = 'r' + dst[1:] if dst.startswith('e') else dst.removesuffix('d')
        value = None
        if op == 'lea' and (m := MEM.fullmatch(src)):
            base, off = aliases.get(m[1], (m[1], 0))
            if m[1] == 'rsp' or m[1] in aliases:
                value = base, off + int(m[2] or '0', 0)
        elif op == 'mov':
            value = aliases.get(src)
        elif op in ('add', 'sub') and re.fullmatch(r'0x[0-9a-f]+|\d+', src):
            base, bias = aliases.get(dst, (dst, 0))
            if base != 'rsp':
                value = base, bias + int(src, 0) * (1 if op == 'add' else -1)
        aliases.pop(key, None)
        if value:
            aliases[key] = value
    return calls, aligned


def functions(image):
    for path in sorted((ROOT / 'build/units').glob('*.json')):
        for unit in json.loads(path.read_text(encoding='utf8'))['units']:
            for f in unit['functions']:
                addr = int(f['address'], 16)
                j = image.read(addr, 5)
                target = addr
                if j[:1] == b'\xe9':
                    dest = addr + 5 + struct.unpack('<i', j[1:])[0]
                    if dest >= image.base + 0x6000000:
                        target = dest
                yield addr, target, f['size'], unit['source']


def shifts(before, after):
    # A shortlist for review. Loop unrolling and later pointer arithmetic can
    # also change displacements without changing any effective address.
    lost, added = before - after, after - before
    for delta in (8, 16):
        moved = sorted(x for x in lost if x + delta in added)
        if len(moved) >= 3 and len(moved) * 2 > len(lost):
            yield delta, moved


def narrowed_handle(code, address):
    # A write to EAX clears the upper half of the object pointer in RAX.
    previous = None
    for pc, _, op, operands in CS.disasm_lite(code, address):
        if previous and op == 'mov' and operands == 'eax, eax':
            return pc
        previous = op == 'call' and operands.endswith(' + 0x60]')
    return None


def direct_calls(code, address):
    return {int(v, 16) for _, _, op, v in CS.disasm_lite(code, address)
            if op in ('call', 'jmp') and v.startswith('0x')}


def audit(original, image, fields=False, helpers=False):
    rows = list(functions(image))
    reverse = {dest: addr for addr, dest, _, _ in rows}
    sizes = {addr: size for addr, _, size, _ in rows}
    required = {}
    review = {}
    count = 0
    for addr, dest, size, source in rows:
        if addr == dest or dest not in image.unwind:
            continue
        count += 1
        body = image.read(dest, image.unwind[dest][0])
        if helpers:
            if source not in review:
                path = ROOT / source
                review[source] = path.is_file() and b'stand-in body' in path.read_bytes()
            if review[source]:
                previous = direct_calls(original.read(addr, size), addr)
                current = {reverse.get(t, t) for t in direct_calls(body, dest)}
                for t in sorted((previous - current) & sizes.keys()):
                    print(hex(addr), source, 'missing direct call', hex(t), flush=True)
        if 'script/bindings/' in source.lower():
            pc = narrowed_handle(body, dest)
            if pc and any(op == 'jmp' and v.endswith(' + 0x60]')
                          for _, _, op, v in CS.disasm_lite(original.read(addr, size), addr)):
                print(hex(addr), source, 'narrowed handle result', hex(pc), flush=True)
        if not fields and (b'\x8d' not in body or b'\xe8' not in body):
            continue
        before = None
        old_fields, new_fields = set(), set()
        calls = trace(body, dest, new_fields if fields else None)[0]
        if fields and len(new_fields) >= 3:
            before = trace(original.read(addr, size), addr, old_fields)[0]
            for delta, moved in shifts(old_fields, new_fields):
                print(hex(addr), source, 'shift', delta, *map(hex, moved), flush=True)
        for pc, callee, reg, offset in calls:
            if offset % 16 == 0:
                continue
            old = reverse.get(callee, callee)
            if old not in sizes:
                continue
            if old not in required:
                required[old] = trace(original.read(old, sizes[old]), old)[1]
            if reg not in required[old]:
                continue
            if before is None:
                before = trace(original.read(addr, size), addr)[0]
            slots = [slot for _, target, r, slot in before if target == old and r == reg]
            if slots and all(slot % 16 == 0 for slot in slots):
                print(hex(addr), source, hex(pc), hex(old), reg, hex(offset),
                      hex(required[old][reg]), flush=True)
    print('Scanned', count, 'redirected functions with unwind records', file=sys.stderr)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('original')
    parser.add_argument('linked')
    parser.add_argument('--fields', action='store_true', help='also screen field displacements')
    parser.add_argument('--helpers', action='store_true', help='review calls in units with stand-in bodies')
    args = parser.parse_args()
    audit(Image(args.original), Image(args.linked), args.fields, args.helpers)
