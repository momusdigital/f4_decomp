import sys, unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
try:
    import registers
except ImportError:
    # needs iced-x86
    registers = None


@unittest.skipUnless(registers, 'iced-x86 is not here')
class Registers(unittest.TestCase):
    def test_what_is_not_known_is_not_the_same_as_what_was_left_over(self):
        call = b'\xe8' + bytes(4)
        at = 0x140002000
        # f(&x); f(x); f with what the last call left in rcx
        code = (
            b'\x48\x83\xec\x28' + b'\x48\x8d\x4c\x24\x20' + call + b'\x48\x8b\x4c\x24\x20' + call + call
            + b'\x48\x83\xc4\x28\xc3'
        )
        held = [h for _, (_, h) in sorted(registers.function(at, code)[1].items())]
        self.assertEqual(held[0]['0'], ('sp', -8))
        self.assertIsNone(held[1]['0'])
        self.assertEqual(held[2]['0'], ())

    def test_a_pointer_does_not_come_in_a_floating_point_register(self):
        O = {1: ({'0': 8, '1': 8, '1f': 8, '2f': 4}, {}, {}, {})}
        self.assertEqual(
            registers.table(O, set(), {}, {1: ['pointer', 'struct A const & __ptr64', 'float']})[0][1],
            {'0': 8, '1': 8, '2f': 4}
        )

    def test_declared(self):
        count, kinds = registers.declared({1: '?f@A@@QEAAXAEBUB@@M@Z', 2: '?g@@YAXXZ'})
        self.assertEqual((count[1], count[2]), (3, 0))
        self.assertEqual(kinds[1][2], 'float')
        self.assertEqual(kinds[2], [])


if __name__ == '__main__':
    unittest.main()
