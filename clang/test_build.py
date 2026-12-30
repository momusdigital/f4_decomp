"""Regression tests for source adaptation in the Windows Clang build."""
import tempfile
import unittest
from pathlib import Path

import build
import bools


class StreamerKeys(unittest.TestCase):
    def test_key_lifetime(self):
        self.assertEqual(build.adapt('static const StreamRequestKey& GetKey(StreamRequest* apReq)'),
                         'static StreamRequestKey GetKey(StreamRequest* apReq)')


class NamespaceOperators(unittest.TestCase):
    def repair(self, op, body, native=False):
        signature, use = {
            'new': ('void* operator new(size_t size)', 'return new int;'),
            'delete': ('void operator delete(void* p)', 'delete p;'),
        }[op]
        source = f'namespace N {{\n{signature} {{ {body} }}\n{use}\n}}'
        message = f"'operator {op}' cannot be declared inside a namespace"
        return build.mend(source, 1, message, '1', native)

    def test_global_heap(self):
        self.assertIn('f4_new', self.repair('new', 'return AllocateDefaultAlignedBytes(size);'))
        self.assertIn('f4_delete', self.repair('delete', 'FreeDefaultAlignedAllocation(p);'))

    def test_custom_heap_or_size(self):
        self.assertIsNone(self.repair('new', 'return AllocateDefaultAlignedBytes(size + 8);'))
        self.assertIsNone(self.repair('delete', 'FreeDefaultAlignedAllocation(p); count++;'))
        self.assertIsNone(self.repair('delete', 'FreeDefaultAlignedAllocation(other);'))

    def test_windows_only(self):
        self.assertIsNone(self.repair('delete', 'FreeDefaultAlignedAllocation(p);', native=True))


class ArrayCounts(unittest.TestCase):
    def test_count_is_an_int(self):
        code = '  %1 = getelementptr inbounds i8, ptr %0, i64 -8\n  %2 = load i64, ptr %1, align 8\n  %delete.end = getelementptr inbounds %T, ptr %0, i64 %2\n'
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / 'u.ll'
            f.write_bytes(code.encode())
            build.mend_code(f, dict(functions=[], symbols={}), None)
            new = f.read_text()
        self.assertIn('load i32, ptr %1, align 4', new)
        self.assertIn('%2 = sext i32 %f4n.2 to i64', new)

    def test_a_bool_is_a_byte(self):
        code = 'define dso_local noundef zeroext i1 @f(ptr %a, i1 noundef zeroext %x) {\nentry:\n  %0 = load i8, ptr %a, align 1, !range !10, !noundef !11\n  %loadedv = trunc i8 %0 to i1\n' \
               '  %storedv = zext i1 %loadedv to i8\n  store i8 %storedv, ptr %a, align 1\n  %call = call noundef zeroext i1 @g(i1 noundef zeroext %x, i1 noundef zeroext true)\n  br i1 %call, label %t, label %e\nt:\n  ret i1 %call\ne:\n  ret i1 false\n}\n'
        new = bools.fix(code)
        for x in (
            'zeroext i8 @f(ptr %a, i8 noundef zeroext %f4b.x)',
            'entry:\n  %x = icmp ne i8 %f4b.x, 0\n  %0 = load i8, ptr %a, align 1\n  %loadedv = icmp ne i8 %0, 0',
            '%storedv = or i8 %0, 0',
            '%f4b.call = call noundef zeroext i8 @g(i8 noundef zeroext %f4b.x, i8 noundef zeroext 1)\n  %call = icmp ne i8 %f4b.call, 0\n  br i1 %call',
            'ret i8 %f4b.call', 'ret i8 0'
        ):
            self.assertIn(x, new)

    def test_a_bool_is_a_byte_as_a_float_and_out_of_a_choice(self):
        code = 'define dso_local float @f(ptr %a, i1 noundef zeroext %x) {\nentry:\n  br i1 %x, label %t, label %e\nt:\n  %call = call noundef zeroext i1 @g()\n  br label %cond.end\ne:\n' \
               '  br label %cond.end\ncond.end:\n  %cond = phi i1 [ %call, %t ], [ false, %e ]\n  %cond4 = select i1 %x, i1 %cond, i1 true\n  %conv = uitofp i1 %cond4 to float\n' \
               '  %is = icmp eq ptr %a, null\n  %conv5 = uitofp i1 %is to float\n  %0 = phi i1 [ %call, %t ], [ false, %e ]\n  ret float %conv\n}\n'
        new = bools.fix(code)
        for x in (
            '%f4b.cond = phi i8 [ %f4b.call, %t ], [ 0, %e ]\n  %cond = icmp ne i8 %f4b.cond, 0',
            '%f4b.cond4 = select i1 %x, i8 %f4b.cond, i8 1\n', '%conv = uitofp i8 %f4b.cond4 to float',
            '%conv5 = uitofp i1 %is to float', '%0 = phi i1 [ %call, %t ], [ false, %e ]'
        ):
            self.assertIn(x, new)


class Layouts(unittest.TestCase):
    def test_an_array_is_not_taken_to_be_aligned(self):
        code = build.unaligned(
            '@a = external dso_local thread_local global [24 x i8], align 16\n@m = external global <4 x float>, align 16\n'
            '  %1 = call align 16 ptr @llvm.threadlocal.address.p0(ptr align 16 @a)\n  store i8 3, ptr @a, align 16\n'
            '  store i32 3, ptr getelementptr inbounds ([24 x i8], ptr @a, i64 0, i64 16), align 16\n'
            '  store <4 x float> %2, ptr @m, align 16\n'
        )
        self.assertEqual(code.count('align 16'), 2)
        self.assertEqual(code.count('align 8'), 5)

    def test_a_constructor_is_not_preceded_by_zeroing(self):
        zero = '  call void @llvm.memset.p0.i64(ptr align 8 %3, i8 0, i64 40, i1 false)\n'
        make = '  %4 = call noundef ptr @"??0V@@QEAA@XZ"(ptr noundef nonnull align 8 dereferenceable(40) %3) #11\n'
        self.assertEqual(build.ZERO.sub('', zero + make), make)
        for other in (
            make.replace('%3', '%5'), make.replace('??0V@@QEAA@XZ', 'f'),
            make.replace('V@@QEAA@XZ"(', 'V@@QEAA@H@Z"(ptr %1, ')
        ):
            self.assertEqual(build.ZERO.sub('', zero + other), zero + other)

    def test_an_empty_destructor_sets_the_table(self):
        self.assertEqual(build.adapt('virtual ~A() {}'), 'virtual ~A() { (void)0; }')
        self.assertEqual(build.adapt('A::~A() throw() { }'), 'A::~A() throw() { (void)0; }')
        self.assertEqual(build.adapt('a = ~f() + g; if (x) {}'), 'a = ~f() + g; if (x) {}')

    def test_fast_comparisons_with_what_is_no_number(self):
        def one(kind, of='float'):
            return build.ORDER.sub(
                lambda m: m.group(1) + build.UNORDERED[m.group(2)], '  %%3 = fcmp %s %s %%1, %%2' % (kind, of)
            ).split()[3]

        self.assertEqual(
            [one(x) for x in ('olt', 'ole', 'oeq', 'une', 'ogt', 'oge')], ['ult', 'ule', 'ueq', 'one', 'ogt', 'oge']
        )
        self.assertEqual(one('olt', '<4 x float>'), 'olt')
        self.assertNotIn('/fp:fast', build.windows_flags(['/O2', '/fp:fast']))

    def test_table_pointer_goes_to_a_base(self):
        fixed = build.based(
            'struct A : P { int r; virtual void g(int); virtual ~A(); virtual void g(float) const; V v; };', ['A']
        )
        # of two with one name the last has the first place
        self.assertIn('struct __declspec(novtable) f4vf_A { virtual void g(float) const = 0; };', fixed)
        self.assertIn('struct A : public f4vf_A, P {', fixed)
        self.assertEqual(build.based(fixed, ['A']), fixed)
        self.assertEqual(build.based('struct B { int r; };', ['A', 'B']), 'struct B { int r; };')

    def test_the_table_pointer_goes_to_the_class_that_is_named(self):
        inner = 'namespace ns_one { struct A { virtual void f(); V v; }; }'
        plain = 'extern "C" { struct A { virtual void g(); V v; }; }'
        # a plain name is the class outside all namespaces only
        self.assertEqual(build.based(inner, ['A']), inner)
        fixed = build.based(inner + plain, ['A'])
        self.assertTrue(fixed.startswith(inner))
        self.assertIn('{ virtual void g() = 0; }', fixed)
        fixed = build.based(inner + plain, ['ns_one::A'])
        self.assertIn('{ virtual void f() = 0; }', fixed)
        self.assertTrue(fixed.endswith(plain))

    def test_room_on_the_stack(self):
        fix = lambda x: build.LOCAL.sub(build.locals_, x)
        self.assertEqual(fix('  %a = alloca [48 x i8], align 1'), '  %a = alloca { [48 x i8], [32 x i8] }, align 16')
        self.assertEqual(fix('  %"b c" = alloca i8, align 1'), '  %"b c" = alloca { i8, [8 x i8] }, align 8')
        self.assertEqual(
            fix('  %c = alloca <4 x float>, align 16'), '  %c = alloca { <4 x float>, [8 x i8] }, align 16'
        )
        self.assertEqual(fix('  %d = alloca i8, i64 %n, align 16'), '  %d = alloca i8, i64 %n, align 16')

    def test_call_on_a_member_goes_through_the_table(self):
        text = """// @f4 0x1
namespace ns_one { float one(A* a) { return (float)((B*)a->p)->owner.Get(1) + a->list[2].Get(3) + make(a).Get(4); } }
// @f4 0x2
namespace ns_two { float two(A* a) { return a->owner.Get(1) + static_cast<C&>(x).Get(2); } }
"""
        new = build.through(text, {"ns_one": ["Get"]})
        self.assertIn("(float)(&(((B*)a->p)->owner))->Get(1) + (&(a->list[2]))->Get(3) + make(a).Get(4)", new)
        self.assertIn("return a->owner.Get(1)", new)
        self.assertIn("(&(a->owner))->Get(1) + (&(static_cast<C&>(x)))->Get(2)", build.through(text, {"0x2": ["Get"]}))


class Processors(unittest.TestCase):
    CODE = """define void @plain(ptr %p) #0 {
  ret void
}
define internal <16 x i8> @wrapper(<16 x i8> %x) #1 {
  %r = call <16 x i8> @llvm.x86.ssse3.pshuf.b.128(<16 x i8> %x, <16 x i8> %x)
  ret <16 x i8> %r
}
define <16 x i8> @asks(<16 x i8> %x) #0 {
  %r = call <16 x i8> @wrapper(<16 x i8> %x)
  ret <16 x i8> %r
}
define <16 x i8> @calls(<16 x i8> %x) #0 {
  %r = call <16 x i8> @asks(<16 x i8> %x)
  ret <16 x i8> %r
}
declare <16 x i8> @llvm.x86.ssse3.pshuf.b.128(<16 x i8>, <16 x i8>)
attributes #0 = { nounwind "target-features"="+cmov,+popcnt,+sse4.1,+ssse3" }
attributes #1 = { alwaysinline nounwind "target-features"="+cmov,+popcnt,+sse4.1,+ssse3" }
"""

    def test_newer_instructions_only_where_the_source_asks(self):
        new = build.processors(self.CODE)
        # calls it, and does not take it in
        self.assertIn('@plain(ptr %p) #0 {', new)
        self.assertIn('@calls(<16 x i8> %x) #0 {', new)
        self.assertIn('@wrapper(<16 x i8> %x) #3 {', new)
        self.assertIn('@asks(<16 x i8> %x) #2 {', new)
        for n, more in ((0, False), (1, False), (2, True), (3, True)):
            self.assertEqual('+ssse3' in new.split('attributes #%d = ' % n)[1].split('\n')[0], more)
        self.assertNotIn('sse4.1', new)   # nothing here is of that kind

    def test_file_without_any(self):
        new = build.processors(
            'define void @f() #0 {\n  ret void\n}\nattributes #0 = { "target-features"="+sse4.1,+sse2" }\n'
        )
        self.assertIn(build.PLAIN, new)
        self.assertNotIn('sse4', new)


class NotANumber(unittest.TestCase):
    def test_intrinsics(self):
        new = build.compared(
            '  %4 = call i32 @llvm.x86.sse.comilt.ss(<4 x float> %a, <4 x float> %b) #7\n  %5 = call i32 @llvm.x86.sse.comigt.ss(<4 x float> %a, <4 x float> %b)\n'
        )
        self.assertRegex(new, r'fcmp ult float')
        self.assertRegex(new, r'  %4 = zext i1 \S+ to i32\n')
        self.assertIn('comigt', new)
        self.assertRegex(
            build.compared('  %4 = call i32 @llvm.x86.sse2.ucomineq.sd(<2 x double> %a, <2 x double> %b)\n'),
            'fcmp one double'
        )

    def test_returned_and_branched(self):
        code = 'define zeroext i8 @own(float %a) #0 {\nentry:\n  %c = fcmp olt float %a, 1.0\n  br i1 %c, label %x, label %x\n\nx:\n  %d = fcmp olt float %a, 2.0\n  %e = zext i1 %d to i8\n  ret i8 %e\n}\n'
        new = build.fast(code, {'own'})
        self.assertIn('%c = fcmp ult', new)
        self.assertIn('%d = fcmp olt', new)
        self.assertIn('%d = fcmp ult', build.fast(code, set()))   # goes into its callers, which branch

    def test_reference_is_no_promise(self):
        self.assertEqual(
            build.PROMISE.sub('', 'define void @f(ptr noundef nonnull align 4 dereferenceable(16) %p)'),
            'define void @f(ptr noundef align 4 %p)'
        )

    def test_only_what_is_on_the_stack_is_taken_to_be_aligned(self):
        for x, y in (
            ('  store ptr null, ptr %head, align 16', '  store ptr null, ptr %head, align 8'),
            ('  %a = load i64, ptr %p, align 32, !tbaa !1', '  %a = load i64, ptr %p, align 8, !tbaa !1'),
            ('define void @f(ptr noundef align 16 %p) #0 {', 'define void @f(ptr noundef align 8 %p) #0 {'),
            ('  store <4 x float> %v, ptr %p, align 16', '  store <4 x float> %v, ptr %p, align 8'),
            ('  %v = load <4 x float>, ptr %p, align 16', '  %v = load <4 x float>, ptr %p, align 8'),
            (
                '  %a = load ptr, ptr %p.addr, align 8, !nonnull !3, !align !17',
                '  %a = load ptr, ptr %p.addr, align 8, !nonnull !3'
            ),
            (
                '  call void @llvm.memcpy.p0.p0.i64(ptr align 16 %a, ptr align 16 %b, i64 64, i1 false)',
                '  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %a, ptr align 8 %b, i64 64, i1 false)'
            )
        ):
            self.assertEqual(build.lower(x), y)
        for x in (
            '  store <4 x float> %v, ptr %p, align 16, !nontemporal !5', '  %v = alloca %class.V, align 16',
            '@v = global [4 x i32] zeroinitializer, align 16',
            '  %x = cmpxchg volatile ptr %p, i128 %a, i128 %b seq_cst seq_cst, align 16',
            '  store i32 0, ptr %p, align 4'
        ):
            self.assertEqual(build.lower(x), x)

    def test_pointers_that_are_no_whole_number_of_elements_apart(self):
        for x, y in (
            ('  %d = sdiv exact i64 %s, 8', '  %d = ashr i64 %s, 3'),
            ('  %d = sdiv exact i64 %s, 56, !dbg !1', '  %d = sdiv i64 %s, 56, !dbg !1'),
            ('  %d = sdiv exact i64 %s, 1', '  %d = ashr i64 %s, 0'), ('  %d = sdiv i64 %s, 8', '  %d = sdiv i64 %s, 8')
        ):
            self.assertEqual(build.EXACT.sub(build.divided, x), y)

    def test_a_float_that_does_not_fit_leaves_its_lowest_part(self):
        self.assertEqual(
            build.WHOLE.sub(build.whole, '  %a = fptoui float %x to i8'),
            '  %f4i.0 = fptosi float %x to i64\n  %a = trunc i64 %f4i.0 to i8'
        )
        self.assertEqual(
            build.WHOLE.sub(build.whole, '  %a = fptosi double %x to i16, !dbg !1'),
            '  %f4i.0 = fptosi double %x to i32\n  %a = trunc i32 %f4i.0 to i16, !dbg !1'
        )
        for same in ('  %a = fptosi float %x to i32', '  %a = fptoui float %x to i64'):
            self.assertEqual(build.WHOLE.sub(build.whole, same), same)


if __name__ == '__main__':
    unittest.main()
