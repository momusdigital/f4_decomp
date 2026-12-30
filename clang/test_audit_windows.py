import unittest

from audit_windows import direct_calls, narrowed_handle, shifts, trace


class WindowsAudit(unittest.TestCase):
    def test_direct_calls(self):
        # Include direct tail jumps and ignore indirect calls.
        code = bytes.fromhex('e800000000 ffd0 e900000000')
        self.assertEqual(direct_calls(code, 0x100), {0x105, 0x10c})

    def test_handle_pointer(self):
        self.assertEqual(narrowed_handle(bytes.fromhex('ff5060 89c0 c3'), 0), 3)
        self.assertIsNone(narrowed_handle(bytes.fromhex('ff6060'), 0))
        self.assertIsNone(narrowed_handle(bytes.fromhex('ff5060 4889c3 c3'), 0))

    def test_saved_register_across_call(self):
        # lea rsi,[rsp+38h] / call / mov rdx,rsi / call
        code = bytes.fromhex('488d742438 e800000000 4889f2 e800000000')
        self.assertEqual(trace(code, 0)[0], [(13, 18, 'rdx', 0x38)])

    def test_volatile_and_branch(self):
        for barrier in ('e800000000', '7501', '31d2'):
            code = bytes.fromhex('488d542428 ' + barrier + ' e800000000')
            self.assertFalse(any(pc > 5 for pc, *_ in trace(code, 0)[0]))

    def test_vector_operand(self):
        # movaps xmm0,[rdx+10h] requires alignment. movups does not.
        self.assertEqual(trace(bytes.fromhex('0f284210'), 0)[1], {'rdx': 0})
        self.assertEqual(trace(bytes.fromhex('0f104210'), 0)[1], {})

    def test_pathing_copy(self):
        # BSPathingSolution::CopyTo advances rdx before three stores.
        fields = set()
        trace(bytes.fromhex('4883c208 898280000000 898284000000 8882a4000000'), 0, fields)
        self.assertEqual(fields, {0x88, 0x8c, 0xac})

    def test_shift(self):
        self.assertEqual(list(shifts({0xd0, 0xb80, 0xb88}, {0xe0, 0xb90, 0xb98})),
                         [(16, [0xd0, 0xb80, 0xb88])])


if __name__ == '__main__':
    unittest.main()
