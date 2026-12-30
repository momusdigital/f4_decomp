"""Check regressions in a full Windows image linked with Clang 21."""
from pathlib import Path
import re
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from build_and_match import Image


class WindowsImage(unittest.TestCase):
    image = None

    def setUp(self):
        if self.image is None:
            self.skipTest("Run test_windows_image.py with the linked executable path")

    def target(self, address):
        jump = self.image.read(address, 5)
        self.assertEqual(jump[0], 0xe9, hex(address))
        target = address + 5 + struct.unpack('<i', jump[1:])[0]
        self.assertGreaterEqual(target, self.image.base + 0x6000000)
        return target

    def body(self, address):
        target = self.target(address)
        self.assertIn(target, self.image.unwind)
        return self.image.read(target, self.image.unwind[target][0])

    def frame(self, body):
        """How much stack a function takes below the registers it saves"""
        found = re.search(rb'\x48(?:\x83\xec(.)|\x81\xec(.{4}))', body, re.S)
        self.assertIsNotNone(found)
        return int.from_bytes(found[1] or found[2], 'little')

    def test_json_heap_wrappers(self):
        # Namespace-local allocation wrappers used to exclude these functions.
        for address in (0x1414844d0, 0x14148b810, 0x141493070, 0x141493a30,
                        0x141496090, 0x141499140, 0x141499340, 0x14149d7d0,
                        0x14149dd20, 0x14149ed30, 0x14149f160, 0x14149f430):
            with self.subTest(address=hex(address)):
                self.target(address)

    def test_position(self):
        self.assertIn(struct.pack('<I', 0x470), self.body(0x141dcb240))

    def test_init(self):
        body = self.body(0x141dca7d0)
        for offset in (0x1d0, 0x460):
            self.assertIn(struct.pack('<I', offset), body)

    def test_texture_pointer(self):
        body = self.body(0x141d0fdf0)
        self.assertNotRegex(body, re.compile(rb'\xe8....(?:\x89\xc0|\x8b\xc0)', re.S))

    def test_linear_rotation_key_cookie(self):
        # CreateFromStream and CreateArray return the allocation plus four.
        for address in (0x141c4f8b0, 0x141c4fa50):
            with self.subTest(address=hex(address)):
                self.assertRegex(self.body(address), rb'\x48\x8d[\x70\x78]\x04')
        self.assertIn(b'\x48\x83\xc6\xfc', self.body(0x141c4fb20))

    def test_actor_position(self):
        body = self.body(0x140dbd2f0)
        for offset in (0xb8, 0xd0, 0x100, 0x130):
            self.assertIn(struct.pack('<I', offset), body)

    def test_movement_load(self):
        body = self.body(0x1425527e0)
        # State and flag precede the controller pointer at +0x80.
        self.assertIn(b'\x48\x83\xc1\x30', body)
        self.assertIn(b'\x89\x46\x70', body)
        self.assertIn(b'\x48\x8d\x56\x74', body)

    def test_post_update_load(self):
        body = self.body(0x1425397e0)
        self.assertIn(b'\x48\x8d\x51\x30', body)
        self.assertIn(b'\x48\x8d\x97\x9c\x00\x00\x00', body)

    def test_path_tangent(self):
        body = self.body(0x142502ca0)
        output = re.search(rb'\x48\x8d\x54\x24(.)\x48\x89\xc1\x41\xff\x90\xd0\x00\x00\x00', body, re.S)
        self.assertIsNotNone(output)
        self.assertEqual(output[1][0] % 16, 0)

    def test_navmesh_actor_process(self):
        body = self.body(0x140dc85a0)
        self.assertIn(b'\x48\x8b\x89\x00\x03\x00\x00', body[:96])

    def test_character_position_alignment(self):
        # Win64 entry RSP is 8 mod 16. This leaf wrapper allocates its
        # frame without pushes and passes the four-float vector in RDX.
        body = self.body(0x141d985e0)
        frame = re.match(rb'\x48\x83\xec(.)', body, re.S)
        vector = re.search(rb'\x48\x8d\x54\x24(.)', body, re.S)
        self.assertIsNotNone(frame)
        self.assertIsNotNone(vector)
        self.assertEqual((8 - frame[1][0] + vector[1][0]) % 16, 0)
        self.assertGreaterEqual(frame[1][0] - vector[1][0], 16)

    def test_rigid_body_move_finish(self):
        body = self.body(0x141dca1a0)
        self.assertIn(b'\x48\x8d\x4f\x30', body)   # event source in RCX
        for offset in (0x190, 0x302, 0x470):
            self.assertIn(struct.pack('<I', offset), body)

    def test_planner_angle_buffer(self):
        body = self.body(0x142550c80)
        frame = re.search(rb'\x48\x83\xec(.)', body, re.S)
        output = re.search(rb'\x48\x8d\x54\x24(.)', body, re.S)
        self.assertIsNotNone(frame)
        self.assertIsNotNone(output)
        self.assertGreaterEqual(frame[1][0] - output[1][0], 12)

    def test_ragdoll_node(self):
        body = self.body(0x1401e3b10)
        for offset in (0x109, 0x128, 0x132):
            self.assertIn(struct.pack('<I', offset), body)

    def test_relay_load_uses_shared_table_operations(self):
        for loader, insert in ((0x142795800, 0x142797870), (0x141314390, 0x141317c50)):
            with self.subTest(loader=hex(loader)):
                start = self.target(loader)
                body = self.body(loader)
                calls = {start + i + 5 + struct.unpack_from('<i', body, i + 1)[0]
                         for i in range(len(body) - 4) if body[i] == 0xe8}
                for function in (insert, 0x141303820):
                    self.assertTrue({function, self.target(function)} & calls, hex(function))

    def test_pick_node_camera(self):
        body = self.body(0x140d87fe0)[:0x110]
        for offset in (0x132, 0x128, 0xa0):
            self.assertIn(struct.pack('<I', offset), body)

    def test_pick_node_children(self):
        body = self.body(0x140dd5cc0)
        for offset in (0x132, 0x128):
            self.assertIn(struct.pack('<I', offset), body)

    def test_occlusion_box_rotation(self):
        body = self.body(0x1401bc9d0)
        self.assertGreaterEqual(self.frame(body), 0x20 + 48)
        self.assertIn(b'\x48\x8d\x4c\x24\x20', body)
        self.assertIn(b'\x4c\x8d\x4c\x24\x20', body)

    def test_papyrus_object_returns(self):
        from audit_windows import CS, narrowed_handle
        self.target(0x1412c8030)   # Naming-rules wrapper must also stay linked.
        for address in (0x14139fd10, 0x1413fa200, 0x14143b490):
            with self.subTest(address=hex(address)):
                body = self.body(address)
                self.assertIsNone(narrowed_handle(body, 0))
                ops = [(op, v) for _, _, op, v in CS.disasm_lite(body, 0)]
                slot = ops.index(('mov', 'rax, qword ptr [rax + 0x60]'))
                self.assertIn(('jmp', 'rax'), ops[slot + 1:slot + 8])

    def test_cut_callback_centers(self):
        from audit_windows import CS, MEM
        address = 0x1402b14b0
        callback = self.target(0x1402b4b90)
        pointers, captures = {}, {}
        for _, _, op, v in CS.disasm_lite(self.body(address), self.target(address)):
            dst, _, src = v.partition(', ')
            if op == 'lea' and (m := MEM.fullmatch(src)) and m[1] == 'rsp':
                pointers[dst] = int(m[2] or '0', 0)
            if op == 'mov' and (m := MEM.search(dst)) and m[1] == 'rsp':
                captures[int(m[2] or '0', 0)] = pointers.get(src)
            elif op == 'mov':
                pointers[dst] = pointers.get(src)
            if op == 'call' and v == hex(callback):
                break
        else:
            self.fail('missing BuildContext call')
        # The callback stores &stumpCenter, &input, &limbCenter together.
        base = pointers['rcx']
        a, b = captures[base], captures[base + 16]
        self.assertNotEqual(a, b)
        self.assertEqual((a % 16, b % 16), (0, 0))

    def test_streamer_first_request(self):
        from audit_windows import CS
        for address, cursor in (
                (0x142119f60, 0x710), (0x1407c0650, 0x13490),
                (0x1407c06e0, 0x13490), (0x1407b7c00, 0x22490),
                (0x1407aedc0, 0x14490), (0x140370030, 0x710),
                (0x140006c70, 0x240490), (0x140006d00, 0x22490),
                (0x14010d2d0, 0x100490), (0x1400f30d0, 0x90490),
                (0x1400f3160, 0x11490), (0x1400f31f0, 0x22490),
                (0x14000f080, 0x88490)):
            with self.subTest(address=hex(address)):
                stores = [v.partition(',')[0] for _, _, op, v in CS.disasm_lite(self.body(address), 0)
                          if op == 'mov' and v.startswith('qword ptr [')]
                self.assertTrue(any(s.endswith(f' + {cursor:#x}]') for s in stores), stores)

    def test_havok_shared_readers(self):
        from audit_windows import CS
        for caller, targets in ((0x1417e5e90, (0x1417e47f0,)),
                                (0x1419398b0, (0x141938f10, 0x14193b2f0))):
            calls = {int(v, 16) for _, _, op, v in CS.disasm_lite(self.body(caller), self.target(caller))
                     if op in ('call', 'jmp') and v.startswith('0x')}
            for target in targets:
                with self.subTest(caller=hex(caller), callee=hex(target)):
                    self.assertIn(self.target(target), calls)

    def test_simd_stack_arguments(self):
        from audit_windows import trace
        for caller, callee, args, count in (
                (0x141e168d0, 0x141654140, ('rdx',), 4),
                (0x142502960, 0x142502fa0, ('rdx', 'r8'), 1),
                (0x140f9ac50, 0x140834350, ('rdx',), 1),
                (0x14135b6d0, 0x140105f20, ('rcx',), 1),
                (0x141bce670, 0x1401a0d00, ('rdx',), 1),
                (0x141dde340, 0x1416542e0, ('rdx',), 1),
                (0x14198b590, 0x141507a10, ('rdx', 'r8'), 1)):
            calls, _ = trace(self.body(caller), self.target(caller))
            dest = self.target(callee) if self.image.read(callee, 1) == b'\xe9' else callee
            for arg in args:
                with self.subTest(caller=hex(caller), arg=arg):
                    slots = [slot for _, t, r, slot in calls if t == dest and r == arg]
                    self.assertEqual(len(slots), count)
                    self.assertTrue(all(slot % 16 == 0 for slot in slots), slots)

    def test_field_layouts(self):
        from audit_windows import trace
        for address, expected in (
                (0x140eba5f0, {0xd0, 0xb80, 0xb88}),
                (0x1410b02e0, {0xd0, 0x18c, 0x220, 0x224}),
                (0x1402519d0, {0x90, 0x98, 0xac, 0xad, 0xae}),
                (0x141dc5720, {0x1a0, 0x1d0, 0x450, 0x470}),
                (0x141db3e60, {0x10, 0x38, 0x50, 0x68, 0x80, 0x110}),
                (0x141d9ce30, {0x2a0, 0x300, 0x370, 0x424, 0x428, 0x430}),
                (0x141cc81d0, {0x50, 0xd0, 0x1fc, 0x21c}),
                (0x1412990f0, {0x60, 0x64, 0x68, 0xa0, 0xa4, 0xbc}),
                (0x1400c1da0, {0x60, 0x68, 0x6c}),
                (0x141cca4e0, {0x10, 0x60, 0x64, 0xd8, 0x108})):
            with self.subTest(address=hex(address)):
                fields = set()
                trace(self.body(address), self.target(address), fields)
                self.assertFalse(expected - fields, list(map(hex, expected - fields)))

    def test_camera_rotation_storage(self):
        for address in (0x141243ad0, 0x141245560):
            with self.subTest(address=hex(address)):
                body = self.body(address)
                matrix = re.search(rb'\x48\x8d\x7c\x24(.)', body, re.S)
                self.assertIsNotNone(matrix)
                self.assertGreaterEqual(self.frame(body) - matrix[1][0], 48)

    def test_compound_collector(self):
        body = self.body(0x141571d30)
        self.assertIn(b'\x48\x8b\x41\x40', body)   # transform at +0x40

    def test_speed_contour_record(self):
        body = self.body(0x14161c410)
        # Clang 21 puts the record at +0x20, its string at +0x28 and
        # its active flag at +0x30. All must fit below the saved registers.
        self.assertGreater(self.frame(body), 0x30)
        self.assertIn(b'\x4c\x8d\x7c\x24\x20', body)
        self.assertIn(b'\x48\x8d\x74\x24\x28', body)
        for flag in (0, 1):
            self.assertIn(b'\xc6\x44\x24\x30' + bytes([flag]), body)

    def test_binding_member_type_output(self):
        body = self.body(0x1419b6660)
        enum = re.search(rb'\x4c\x8d\x44\x24(.)', body, re.S)
        array = re.search(rb'\x48\x8d\x44\x24(.)\x48\x89\x44\x24\x28', body, re.S)
        self.assertIsNotNone(enum)
        self.assertIsNotNone(array)
        self.assertGreaterEqual(abs(enum[1][0] - array[1][0]), 8)

    def test_mask_lookup(self):
        start = self.target(0x1422065a0)
        lookup = self.target(0x1420a1f10)
        body = self.body(0x1422065a0)
        # Both mask paths should use TreeContainer::GetAt.
        calls = [i for i in range(len(body) - 4) if body[i] == 0xe8
                 and start + i + 5 + struct.unpack_from('<i', body, i + 1)[0] == lookup]
        self.assertEqual(len(calls), 2)


if __name__ == '__main__':
    WindowsImage.image = Image(sys.argv.pop(1))
    unittest.main()
