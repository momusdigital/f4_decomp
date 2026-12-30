#include "f4_common.h"

namespace Scaleform {
typedef unsigned __int64 UPInt;
template <class T, int SID> struct AllocatorGH {};
template <class C, class HashF> class HashsetCachedEntry {};
namespace GFx { namespace AS3 {
class Value {
public:
    struct HashFunctor {
        UPInt operator()(const Value& v) const { return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(v); }
        UPInt Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const;   // Value::HashFunctor::operator()
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
}}
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class CRef>
    void Add(void* pmemAddr, const CRef& key) {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);
public:
    void* pTable;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template <class CRef>
    void Add(const CRef& key) { BaseType::Add(this, key); }
};
}

using namespace Scaleform;
using Scaleform::GFx::AS3::Value;
typedef HashSet<Value, Value::HashFunctor, Value::HashFunctor, AllocatorGH<Value, 2>, HashsetCachedEntry<Value, Value::HashFunctor> > ValueSet;

// src: PC_PDB_2019 0x14215d050
template <>
template <>
void ValueSet::Add<Value>(const Value& key) {
    BaseType::Add(this, key);
}
