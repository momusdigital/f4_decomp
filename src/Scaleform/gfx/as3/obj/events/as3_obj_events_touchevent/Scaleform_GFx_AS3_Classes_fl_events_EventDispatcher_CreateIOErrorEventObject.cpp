#include "f4_common.h"
#include <string.h>

// src: PC_PDB_2019 0x14221f600 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateStringNode, CreateConstString, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* str);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, strlen(str), 0)); }
            ASString CreateString(const char* str) { return ASString(CreateStringNode(str)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (enum)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, KindType, constructors, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kBoolean = 1,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                explicit Value(const ASString& v);
                explicit Value(bool v) : Flags(kBoolean), Bonus() { value.VS._1.VBool = v; }
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
                uint8_t unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (base, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class IOErrorEvent;
                }
            }

            // src: PDB 1.10.155 (member, constructor)
            template <>
            class SPtr<Instances::fl_events::IOErrorEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_events::IOErrorEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateIOErrorEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::IOErrorEvent> CreateIOErrorEventObject(const char* errText);
                    };

                    // an "ioError" event (not bubbling, not cancelable) carrying the given text
                    SPtr<Instances::fl_events::IOErrorEvent> EventDispatcher::CreateIOErrorEventObject(const char* errText)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<Instances::fl_events::IOErrorEvent> errorEvent;
                        Value params[] = { Value(vm.GetStringManager().CreateConstString("ioError")), Value(false),
                                           Value(false), Value(vm.GetStringManager().CreateString(errText)) };
                        Class* eventClass = GetVM().GetClass("flash.events.IOErrorEvent", GetVM().GetCurrentAppDomain());
                        vm.ConstructInstance(errorEvent, eventClass, 4, params);
                        return errorEvent;
                    }
                }
            }
        }
    }
}
