#include "f4_common.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

struct DumpFunctor;

namespace BSScript {
class ErrorLogger;
class Object {
private:
    friend struct ::DumpFunctor;
    void DumpVarsPointingAtObjToLog(char const* text, unsigned __int64 value,
                                    ErrorLogger& logger) const;
};
}

struct VirtualMachine {
    char pad0[0x80];
    BSScript::ErrorLogger* rkErrorLogger;
};

struct StringHolder {
    char pad0[0x40];
    char const* text;
};

struct AttachedScriptArray {
    unsigned int size;
    unsigned int pad;
    unsigned long long* data;
};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    void* next;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    char pad0[4];
    unsigned int size;
    char pad1[0x18];
    Entry* table;

    template <class F>
    __forceinline void ForEachImpl(F const& aFunctor) const
    {
        Entry* p = 0;
        Entry* end1 = 0;
        if (table) {
            p = table;
            end1 = table + size;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = table ? table + size : 0;
        if (p != end2) {
            do {
                aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};

struct DumpFunctor {
    unsigned __int64 value;
    VirtualMachine* loggerHolder;
    StringHolder* stringHolder;

    void operator()(unsigned __int64 const&, AttachedScriptArray const& scripts) const
    {
        unsigned int count = scripts.size;
        unsigned __int64 callbackValue = value;
        VirtualMachine* loggerSource = loggerHolder;
        StringHolder* stringSource = stringHolder;
        unsigned long long* data;
        if (count > 1)
            data = scripts.data;
        else
            data = (unsigned long long*)&scripts.data;

        for (unsigned int i = 0; i < scripts.size; ++i) {
            BSScript::Object* object = (BSScript::Object*)(data[i] & ~1ull);
            if (object) {
                char const* text = stringSource->text;
                BSScript::ErrorLogger* logger = loggerSource->rkErrorLogger;
                char const* message = text ? text : "";
                object->DumpVarsPointingAtObjToLog(message, callbackValue, *logger);
            }
        }
    }
};

typedef BSTScatterTableEntry<unsigned __int64, AttachedScriptArray,
                             BSTScatterTableDefaultKVStorage> TargetEntry;
typedef BSTScatterTableTraits<unsigned __int64, AttachedScriptArray,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<TargetEntry>, 8> TargetTraits;
typedef BSTScatterTableBase<TargetTraits> TargetTable;

// src: PC_PDB_2019 0x1427517f0
void BSTScatterTableBase_ForEachImpl_lambda_53908e77(TargetTable const* self, DumpFunctor const& aFunctor)
{
    TargetTable::Entry* p = 0;
    TargetTable::Entry* end1 = 0;
    if (self->table) {
        p = self->table;
        end1 = self->table + self->size;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    TargetTable::Entry* end2 = self->table ? self->table + self->size : 0;
    if (p != end2) {
        do {
            aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
