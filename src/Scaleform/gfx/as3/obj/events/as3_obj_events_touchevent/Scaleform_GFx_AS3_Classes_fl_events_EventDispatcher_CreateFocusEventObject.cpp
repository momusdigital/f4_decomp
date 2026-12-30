#include "f4_common.h"

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class Object;

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                }

                namespace fl_events
                {
                    // stand-in: the controller index is at 0x70
                    class FocusEvent
                    {
                    public:
                        void* unk00[14];
                        UInt32 ControllerIdx;
                    };
                }
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* operator->() const { return pObject; }

                T* pObject;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kUInt = 3
                };

                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(0) { value.VBool = v; }
                Value(UInt32 v) : Flags(kUInt), Bonus(0) { value.VUInt = v; }
                // Value(Object*): unnamed in the symbol map
                static Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                bool IsRefCounted() const { return (int)(Flags & 0x1F) > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                union VU
                {
                    bool VBool;
                    UInt32 VUInt;
                    void* VPtr[2];
                } value;
            };

            // stand-in: only the fields reached here
            class ASVM
            {
            public:
                bool ExtensionsEnabled() const { return Extensions; }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);

            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                void* unk00[103];
                SPtr<Object> FocusEventClass;
                SPtr<Object> FocusEventExClass;
                void* unk348[15];
                bool Extensions;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    ASVM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    ASVM* pVM;
                };
            }

            class Class
            {
            public:
                ASVM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::FocusEvent> CreateFocusEventObject(const ASString& type, Instances::fl_display::DisplayObject* relatedObj, unsigned controllerIdx, bool shiftKey, unsigned keyCode);
                    };

                    // src: PC_PDB_2019 0x14221f1f0
                    SPtr<Instances::fl_events::FocusEvent> EventDispatcher::CreateFocusEventObject(const ASString& type, Instances::fl_display::DisplayObject* relatedObj, unsigned controllerIdx, bool shiftKey, unsigned keyCode)
                    {
                        ASVM& vm = GetVM();
                        SPtr<Instances::fl_events::FocusEvent> result;
                        Value params[] = {
                            Value(type),
                            Value(true),
                            Value(false),
                            Value::Scaleform_GFx_AS3_Value_ctor_Object(reinterpret_cast<Object*>(relatedObj)),
                            Value(shiftKey),
                            Value((UInt32)keyCode)
                        };
                        vm.ConstructInstance(result, (vm.ExtensionsEnabled() ? vm.FocusEventExClass : vm.FocusEventClass).pObject, 6, params);
                        if (vm.ExtensionsEnabled())
                            result->ControllerIdx = controllerIdx;
                        return result;
                    }
                }
            }
        }
    }
}
