#include "f4_common.h"

// src: PC_PDB_2019 0x1422a0be0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::CreateTimerEventObject (Scaleform/GFx/AS3/Obj/Utils/AS3_Obj_Utils_All.cpp):
// constructs a flash.events.TimerEvent(type, bubbles = false, cancelable = false) through the VM.

namespace Scaleform
{
namespace GFx
{
    // src: PC_PDB_2019 (Scaleform::GFx::ASString: one node pointer)
    class ASString
    {
    public:
        void* pNode;
    };

namespace AS3
{
    class Object;
    class VM;
    namespace Instances { namespace fl_utils { class Timer; } }
    class ASVM;

    // src: Scaleform SDK (AS3::Value: kind in the low 5 bits of Flags, weak-reference bit 9, bonus, value storage)
    class Value
    {
    public:
        Value(const ASString& v);
        Value(bool v) : Flags(1 /* kBoolean */), Bonus(0) { value.VBool = v; }
        ~Value() throw()
        {
            if (IsRefCounted())
            {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    ReleaseInternal();
            }
        }

    private:
        // Kinds above kThunkFunction (9) hold a counted reference.
        bool IsRefCounted() const { return (int)kind > 9; }
        bool IsWeakRef() const { return weakRef != 0; }
        void ReleaseWeakRef() throw();
        void ReleaseInternal() throw() { ReleaseInternal(this); }
        static void ReleaseInternal(Value* v) throw();

        union
        {
            unsigned Flags;                  // 00
            struct
            {
                unsigned kind : 5;
                unsigned flagBits : 4;
                unsigned weakRef : 1;
            };
        };
        void* Bonus;         // 08 WeakProxy*
        union
        {
            bool VBool;
            void* VPtr[2];
        } value;             // 10
    };

    // src: Scaleform SDK (AS3::SPtr<T>)
    template <class T>
    class SPtr
    {
    public:
        SPtr() : pObject(0) {}

        T* pObject;
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Traits, reduced)
    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char TraitsData[0x80];
        VM* pVM;             // 80
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        char ObjectData[0x28];
        Traits* pTraits;     // 28
    };

    class VM
    {
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::ASVM, reduced)
    class ASVM : public VM
    {
        friend class Instances::fl_utils::Timer;

    private:
        bool _constructInstance(SPtr<Object>& obj, Object* _class, unsigned argc, const Value* argv);

    public:
        char VMData[0x358];
        Object* TimerEventClass;   // 358
    };

namespace Instances
{
namespace fl_events
{
    class TimerEvent;

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher, reduced)
    class EventDispatcher : public Object
    {
    };
}

namespace fl_utils
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::Timer, reduced)
    class Timer : public fl_events::EventDispatcher
    {
    protected:
        SPtr<fl_events::TimerEvent> CreateTimerEventObject(const ASString& type);
    };

    SPtr<fl_events::TimerEvent> Timer::CreateTimerEventObject(const ASString& type)
    {
        ASVM& asvm = static_cast<ASVM&>(GetVM());
        SPtr<fl_events::TimerEvent> result;
        Value params[] = {Value(type), Value(false), Value(false)};
        asvm._constructInstance(reinterpret_cast<SPtr<Object>&>(result), asvm.TimerEventClass, 3, params);
        return result;
    }
}
}
}
}
}
