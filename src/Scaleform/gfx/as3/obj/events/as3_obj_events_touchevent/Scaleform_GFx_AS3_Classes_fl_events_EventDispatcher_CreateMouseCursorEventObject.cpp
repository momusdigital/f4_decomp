#include "f4_common.h"
#include <string.h>

// src: PC_PDB_2019 0x14221f920 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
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

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            void operator=(const ASString& source) { AssignNode(source.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        class ASStringManager;

        // src: PDB 1.10.155 (members, GetBuiltinNodeHolder, GetBuiltin)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Kind type) const { return Builtins[type]; }
            const ASString& GetBuiltin(Kind type) const { return (const ASString&)GetBuiltinNodeHolder(type); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (enum value)
            enum BuiltinType
            {
                AS3Builtin_mouseCursorChange = 0x2e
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

            // src: PDB 1.10.155 (members, KindType, constructors, release helpers)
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
                Value(bool v) : Flags(kBoolean), Bonus() { value.VS._1.VBool = v; }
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

            // src: PDB 1.10.155 (members, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                uint8_t unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (member, GetBuiltinsMgr)
            class MovieRoot
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                uint8_t unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetBuiltin, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                const ASString& GetBuiltin(BuiltinType type) const { return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type); }

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                MovieRoot* pMovieRoot;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (layout)
                    class Event
                    {
                        uint8_t unknown000[0x60];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, members, SetControllerIdx, SetCursor)
                    class MouseCursorEvent : public fl_events::Event
                    {
                    public:
                        void SetControllerIdx(unsigned long index) { mouseIdx = index; }
                        void SetCursor(const ASString& name) { cursor = name; }

                        ASString cursor;
                        unsigned long mouseIdx;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->)
            template <>
            class SPtr<Instances::fl_gfx::MouseCursorEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_gfx::MouseCursorEvent* operator->() const { return pObject; }

                Instances::fl_gfx::MouseCursorEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateMouseCursorEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_gfx::MouseCursorEvent> CreateMouseCursorEventObject(const ASString& cursor,
                                                                                               unsigned int controllerIdx);
                    };

                    SPtr<Instances::fl_gfx::MouseCursorEvent> EventDispatcher::CreateMouseCursorEventObject(
                        const ASString& cursor, unsigned int controllerIdx)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<Instances::fl_gfx::MouseCursorEvent> cursorEvent;
                        Value params[] = { Value(vm.GetBuiltin(AS3Builtin_mouseCursorChange)), Value(false), Value(true) };

                        Class* eventClass = GetVM().GetClass("scaleform.gfx.MouseCursorEvent", GetVM().GetCurrentAppDomain());
                        if (eventClass)
                        {
                            vm.ConstructInstance(cursorEvent, eventClass, 3, params);
                            cursorEvent->SetControllerIdx(controllerIdx);
                            cursorEvent->SetCursor(cursor);
                        }

                        return cursorEvent;
                    }
                }
            }
        }
    }
}
