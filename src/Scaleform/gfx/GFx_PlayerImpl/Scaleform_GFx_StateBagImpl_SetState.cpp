#include "f4_common.h"
#include <windows.h>

// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* imp_EnterCriticalSection)(CRITICAL_SECTION*);
extern "C" void(__stdcall* imp_LeaveCriticalSection)(CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef() throw();
        void Release() throw();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr<C>& operator=(const Ptr<C>& src) { return (*this = src.pObject); }
        Ptr<C>& operator=(C* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        void DoLock() { imp_EnterCriticalSection(&cs); }
        void Unlock() { imp_LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock)
            {
                pLock = plock;
                pLock->DoLock();
            }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const
        {
            (void)maskValue;
            return HashValue;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        template <class CRef>
        void Set(void* pmemAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
            {
                SPInt naturalIndex = hashValue & pTable->SizeMask;
                index = findIndexCore(key, naturalIndex);
            }

            if (index >= 0)
                E(index).Value = key;
            else
                add(pmemAddr, key, hashValue);
        }

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key) throw();

    protected:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

    private:
        template <class CRef>
        __declspec(noalias) void add(void* pmemAddr, const CRef& key, UPInt hashValue) throw();

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
    {
    public:
        typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

        void Set(const C& key) { BaseType::Set(this, key); }
    };

    namespace GFx
    {
        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_None
            };

            StateType SType;
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void SetState(State::StateType state, State* pstate);
        };

        template <class Derived>
        class LogBase
        {
        public:
            virtual void vf00();
        };

        // stand-in for RefCountBase<StateBagImpl,2>
        class StateBagImplBase
        {
        public:
            virtual ~StateBagImplBase();

            int RefCount;
        };

        class StateBagImpl : public StateBagImplBase, public StateBag, public LogBase<StateBagImpl>
        {
        public:
            struct StatePtr : public Ptr<State>
            {
                StatePtr() {}
                StatePtr(State* pstate) : Ptr<State>(pstate) {}
                StatePtr(const StatePtr& other) : Ptr<State>(other) {}

                bool operator==(const StatePtr& other) const { return pObject->SType == other.pObject->SType; }
                bool operator==(State::StateType stype) const { return pObject->SType == stype; }
            };

            struct StatePtrHashOp
            {
                UPInt operator()(const StatePtr& pstate) { return (UPInt)pstate->SType; }
                UPInt operator()(const State::StateType& stype) { return (UPInt)stype; }
            };

            typedef HashSet<StatePtr, StatePtrHashOp, StatePtrHashOp, AllocatorGH<StatePtr, 2>, HashsetCachedEntry<StatePtr, StatePtrHashOp> > StateHash;

            virtual void SetState(State::StateType state, State* pstate);

            Ptr<StateBagImpl> pDelegate;
            StateHash States;
            Lock StateLock;
        };

        // src: PC_PDB_2019 0x142109ff0
        void StateBagImpl::SetState(State::StateType state, State* pstate)
        {
            Lock::Locker guard(&StateLock);
            if (pstate)
                States.Set(pstate);
            else
                States.RemoveAlt(state);
        }
    }
}
