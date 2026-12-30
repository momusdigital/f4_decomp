"""Regression tests for argument repair in the Windows Clang build."""
import unittest

import calls


class ArgumentRepair(unittest.TestCase):
    def test_explicit_register_bank_wins(self):
        unit = {"functions": [{"address": "1", "symbol": "caller"}],
                "symbols": {"test_type": "2"}}
        for kind, other in (("ptr", "1f"), ("double", "1")):
            with self.subTest(kind=kind):
                ir = f"""define void @caller(ptr %vm) {{
  %value = load {kind}, ptr %vm
  call void @test_type(ptr %vm, {kind} %value)
  ret void
}}"""
                facts = {"needs": {"2": {"0": 8, "1": 8, "1f": 8}},
                         "calls": {"1": {"2": {other: ["in", other]}}},
                         "results": {}}
                self.assertIn(f"call void @test_type(ptr %vm, {kind} %value)",
                              calls.fix(ir, unit, facts))

    def test_argument_that_comes_in_the_other_kind_of_register(self):
        unit = {"functions": [{"address": "1", "symbol": "caller"}], "symbols": {"called": "2"}}
        ir = """define void @caller(ptr %this, ptr %speed) {
  call void @called(ptr %this, ptr %speed)
  ret void
}"""
        facts = {
            "needs": {"2": {"0": 8, "1f": 16}}, "calls": {"1": {"2": {"0": ["in", "0"], "1f": ["in", "1f"]}}},
            "results": {}
        }
        fixed = calls.fix(ir, unit, facts)
        self.assertRegex(fixed, r"define void @caller\(ptr %this, double %f4p1\)")
        self.assertRegex(fixed, r'@"f4fit\$called"\(ptr %this, double %f4v\d+\)')

    def test_result_that_the_source_leaves_out(self):
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {"try": "2", "split": "3"}}
        ir = """define void @own(ptr %p) {
entry:
  %r = call zeroext i8 @try(ptr %p)
  %t = icmp ne i8 %r, 0
  br i1 %t, label %end, label %more
more:
  call void @split(ptr %p)
  br label %end
end:
  ret void
}"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {"1": ["ret", 1, None]}})
        self.assertRegex(fixed, r"define i64 @own")
        self.assertRegex(fixed, r'%f4v\d+ = zext i8 %r to i64\n  store i64 %f4v\d+, ptr %f4last')
        self.assertRegex(fixed, r'%(f4v\d+) = call i64 @"f4fit\$split"\(ptr %p\)\n  store i64 %\1, ptr %f4last')
        self.assertRegex(fixed, r"= load i64, ptr %f4last\n  ret i64")

    def test_address_that_the_source_calls_a_bool_is_passed_on_whole(self):
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {}}
        ir = """define void @own(ptr %p) {
  %r = call noundef zeroext i8 %p(ptr %p, i64 1)
  %t = icmp ne i8 %r, 0
  ret void
}"""
        for source in (["through"], None):
            fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {"1": ["ret", 8, source]}})
            self.assertRegex(
                fixed,
                r"%(f4v\d+) = call i64 %p\(ptr %p, i64 1\)\n  store i64 %\1, ptr %f4\w+\n  %r = trunc i64 %\1 to i8"
            )

    def test_result_of_an_inlined_function_is_not_the_last_calls(self):
        unit = {"functions": [{"address": "1", "symbol": "caller"}], "symbols": {}}
        ir = """define void @caller(ptr %factory) {
  %made = call ptr %factory()
  %actor = call i1 @is_actor(ptr %made)
  ret void
}
define i1 @is_actor(ptr %this) {
  ret i1 true
}"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {"1": ["ret", 8, ["through"]]}})
        self.assertIn("ptrtoint ptr %made to i64", fixed)
        self.assertNotIn("zext i1 %actor", fixed)

    def test_argument_passed_on_keeps_its_register(self):
        unit = {"functions": [{"address": "1", "symbol": "caller"}], "symbols": {"copy": "2"}}
        ir = """define void @caller(ptr %to, i32 noundef %from, i32 noundef %count) {
  %from.addr = alloca i32, align 4
  %count.addr = alloca i32, align 4
  store i32 %from, ptr %from.addr, align 4
  store i32 %count, ptr %count.addr, align 4
  %0 = load i32, ptr %from.addr, align 4
  store i32 7, ptr %count.addr, align 4
  %1 = load i32, ptr %count.addr, align 4
  call void @copy(ptr %to, i32 noundef %0, i32 noundef %1)
  ret void
}"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {}})
        self.assertRegex(fixed, r"define void @caller\(ptr %to, i64 %from, i32 noundef %count\)")
        self.assertRegex(fixed, r'call void @"f4fit\$copy"\(ptr %to, i64 %f4e1, i64 noundef %f4z')

    def test_clean_up_that_the_original_does_not_have(self):
        ir = """define void @f(ptr %this) {
  %1 = cleanuppad within none []
  call void @base(ptr %this) #7 [ "funclet"(token %1) ]
  call void @known(ptr %this) #7 [ "funclet"(token %1) ]
  invoke void @other(ptr %this) [ "funclet"(token %1) ]
          to label %next unwind label %bad
  call void @base(ptr %this)
}"""
        fixed = calls.unwinding(ir, {"functions": [], "symbols": {"known": "2"}}, {}, lambda *x: None)
        self.assertEqual(fixed.count("@base"), 1)
        self.assertIn("@known", fixed)
        self.assertNotIn("@other", fixed)
        self.assertIn("  br label %next", fixed)

    def test_narrow_result_fills_the_register(self):
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {}}
        ir = """define zeroext i1 @own(ptr %p) {
  %value = icmp eq ptr %p, null
  ret i1 %value
}"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {"1": ["ret", 4, None]}})
        self.assertRegex(fixed, r"define i64 @own")
        self.assertRegex(fixed, r"zext i1 %value to i64\n  ret i64")

    def test_call_through_a_table_gets_its_argument(self):
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {}}
        ir = """define i32 @own(ptr %this) {
  %vtable = load ptr, ptr %this, align 8
  %vfn = getelementptr inbounds ptr, ptr %vtable, i64 4
  %f = load ptr, ptr %vfn, align 8
  %r = call i32 %f(ptr %this)
  ret i32 %r
}"""
        facts = {
            "needs": {}, "calls": {}, "results": {},
            "tables": {"1": {"32": {"1": ["load", ["add", ["in", "0"], 96], 4]}}}
        }
        fixed = calls.fix(ir, unit, facts)
        self.assertRegex(fixed, r"call i32 %f\(ptr %this, i64 %f4v\d+\)")
        self.assertIn("load i32, ptr", fixed)
        facts["tables"]["1"] = {"40": {"1": ["const", 7]}, "48": {"1": ["const", 7]}}   # other places: nothing to do
        self.assertIn("call i32 %f(ptr %this)", calls.fix(ir, unit, facts))

    def test_call_through_a_table_does_not_move_an_argument(self):
        """What the original happens to have in a register there says nothing about the function's own declaration."""
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {}}
        ir = """define i32 @own(ptr %this, ptr %id) {
  %vtable = load ptr, ptr %this, align 8
  %vfn = getelementptr inbounds ptr, ptr %vtable, i64 1
  %f = load ptr, ptr %vfn, align 8
  %r = call i32 %f(ptr %this)
  ret i32 %r
}"""
        facts = {"needs": {}, "calls": {}, "results": {}, "tables": {"1": {"8": {"1f": ["in", "1f"]}}}}
        self.assertIn("define i32 @own(ptr %this, ptr %id)", calls.fix(ir, unit, facts))

    def test_the_upper_half_of_a_number_is_cleared(self):
        ir = """define void @caller(ptr %a, i32 %n) {
  call void @memset_2(ptr %a, i32 0, i32 noundef %n) #1
  call void @here(i32 %n)
  musttail call void @last(i32 %n)
  call void %a(i32 %n)
  call void (i32, ...) @print(i32 %n, i32 %n)
  ret void
}
define void @here(i32 %n) {
  ret void
}"""
        rows = calls.clear(ir).split("\n")
        self.assertEqual(
            rows[1:4],
            [
                "  %f4z.1 = zext i32 %n to i64", "  call void @memset_2(ptr %a, i32 0, i64 noundef %f4z.1) #1",
                "  call void @here(i32 %n)"
            ]
        )
        self.assertIn("  musttail call void @last(i32 %n)", rows)
        self.assertIn("  call void (i32, ...) @print(i32 %n, i32 %n)", rows)
        self.assertRegex("\n".join(rows), r"call void %a\(i64 %f4z\.\d+\)")

    def test_body_nobody_compared_is_left_out(self):
        """A function that the game calls at an address of its own is declared, whatever body the source gives it."""
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {"?get@@YAPEAXPEAX@Z": "0x2"}}
        ir = """define ptr @own(ptr %p) {
  %r = call ptr @"?get@@YAPEAXPEAX@Z"(ptr %p)
  ret ptr %r
}
define linkonce_odr dso_local noundef ptr @"?get@@YAPEAXPEAX@Z"(ptr noundef %p) #0 comdat personality ptr @own {
  ret ptr %p
}
define linkonce_odr ptr @other(ptr %p) {
  ret ptr %p
}
attributes #0 = { nounwind }"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {}})
        self.assertIn('declare dso_local noundef ptr @"?get@@YAPEAXPEAX@Z"(ptr noundef %p) #0\n', fixed)
        self.assertIn("define linkonce_odr ptr @other", fixed)


if __name__ == "__main__":
    unittest.main()
