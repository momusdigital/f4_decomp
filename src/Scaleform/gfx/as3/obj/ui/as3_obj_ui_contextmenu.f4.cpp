// Functions of Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "shared/Subject.h"

// @f4 0x142402560  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ContextMenuBuiltInItems {
struct Value {
    char field_00[0x10];
    int64_t value_VNumber;
};

extern char Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_ContextMenuBuiltInItems(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->value_VNumber;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems(Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems_at_8 + base, argument, value);
    }
}

}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ContextMenuBuiltInItems

// @f4 0x1424027a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_ui_ContextMenu {
struct Value {
    char field_00[0x10];
    int64_t value_VNumber;
};

extern char Scaleform_GFx_AS3_fl_ArrayTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_ui_ContextMenu(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->value_VNumber;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ArrayTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu_at_8 + base, argument, value);
    }
}

}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_ui_ContextMenu

// @f4 0x142402850  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Mouse {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* value_VNumber;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Mouse(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->value_VNumber == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse(base + Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Mouse

// @f4 0x142402d80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Multitouch {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* value_VNumber;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Multitouch(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->value_VNumber == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch(base + Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Multitouch

// @f4 0x142403530  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_fl_ui {
// Garbage-collected script object; the low 22 bits of refCount are the count.
struct Object {
    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0)
            return;
        --refCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
    }

    // Collects the object once its count has dropped to zero.
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    const void* const* vtable;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// Strong reference; bit 0 of the pointer marks a reference that is not counted.
struct ObjectPtr {
    ObjectPtr(const ObjectPtr& other) : object(other.object)
    {
        if (object)
            object->AddRef();
    }
    ~ObjectPtr()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }

    Object* object;
};

// Script value holding one object reference.
struct Value {
    // Makes the value refer to object (counted).
    void AssignUnsafe(Object* object);

    uint32_t flags;
    uint32_t bonus;
    uint64_t unk08;
    Object* object;
    uint64_t unk18;
};

// Sets value to the object behind reference.
void Scaleform_GFx_AS3_ConvertUnsafe_fl_ui(Value* to, const ObjectPtr& from)
{
    ObjectPtr held(from);
    to->AssignUnsafe(held.object);
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_fl_ui

// @f4 0x142405d30  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:42
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeGet {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        class MovieImpl
        {
        public:
            enum MultitouchInputMode
            {
                MTI_None = 0,
                MTI_TouchPoint = 1,
                MTI_Gesture = 2,
                MTI_Mixed = 3
            };

            MultitouchInputMode GetMultitouchInputMode() const;
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: the AS3 movie root keeps the movie at 0x10
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[87];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_ui
                {
                    class Multitouch : public Class
                    {
                    public:
                        void inputModeGet(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142405d30
                    void Multitouch::inputModeGet(ASString& result)
                    {
                        VM& vm = GetVM();
                        switch (vm.GetMovieRoot()->GetMovieImpl()->GetMultitouchInputMode())
                        {
                        case MovieImpl::MTI_TouchPoint:
                            result = vm.GetStringManager().CreateConstString("touchPoint");
                            break;
                        case MovieImpl::MTI_Gesture:
                            result = vm.GetStringManager().CreateConstString("gesture");
                            break;
                        case MovieImpl::MTI_Mixed:
                            result = vm.GetStringManager().CreateConstString("mixed");
                            break;
                        default:
                            result = vm.GetStringManager().CreateConstString("none");
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeGet

// @f4 0x142406000  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:87
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportedGesturesGet {
// src: PC_PDB_2019 0x142406000 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrlen)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GestureMask values)
        class MultitouchInterface
        {
        public:
            enum GestureMask
            {
                MTG_Pan = 1,
                MTG_Zoom = 2,
                MTG_Rotate = 4,
                MTG_Swipe = 8
            };
        };

        // src: PDB 1.10.155 (GetSupportedGesturesMask)
        class MovieImpl
        {
        public:
            unsigned long GetSupportedGesturesMask() const;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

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

        // src: PDB 1.10.155 (base, constructor, destructor, GetNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, SFstrlen(str), 0)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM, Alloc)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<AS3::Traits>
            {
            public:
                AS3::Traits& operator*() const { return *pObject; }

                AS3::Traits* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetITraitsVectorString)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsVectorString() const;

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x2b8];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                MovieRoot* pMovieRoot;
            };

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String;
                }
            }

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, constructor, PushBack)
                    class Vector_String : public Object
                    {
                        friend class InstanceTraits::fl_vec::Vector_String;

                    public:
                        void PushBack(ASStringNode* node);

                    protected:
                        Vector_String(InstanceTraits::Traits& t);
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, MakeInstance)
                    class Vector_String : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& traits)
                        {
                            return Pickable<Instances::fl_vec::Vector_String>(new (traits.Alloc()) Instances::fl_vec::Vector_String(traits));
                        }
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator->, operator=, Pick, Release)
            template <>
            class SPtr<Instances::fl_vec::Vector_String>
            {
            public:
                Instances::fl_vec::Vector_String* operator->() const { return pObject; }

                SPtr& operator=(Pickable<Instances::fl_vec::Vector_String> value) { return Pick(value); }

                SPtr& Pick(Pickable<Instances::fl_vec::Vector_String> value)
                {
                    if (value.GetPtr() != pObject)
                    {
                        Release();
                        pObject = value.GetPtr();
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_vec::Vector_String*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_vec::Vector_String* pObject;
            };

            namespace Classes
            {
                namespace fl_ui
                {
                    // src: PDB 1.10.155 (base, supportedGesturesGet)
                    class Multitouch : public Class
                    {
                    public:
                        void supportedGesturesGet(SPtr<Instances::fl_vec::Vector_String>& result);
                    };

                    void Multitouch::supportedGesturesGet(SPtr<Instances::fl_vec::Vector_String>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        unsigned long gestures = vm.GetMovieImpl()->GetSupportedGesturesMask();
                        InstanceTraits::fl_vec::Vector_String& traits = static_cast<InstanceTraits::fl_vec::Vector_String&>(vm.GetITraitsVectorString());

                        // one name per gesture the movie supports
                        result = traits.MakeInstance(traits);
                        if (gestures & MultitouchInterface::MTG_Pan)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("pan").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Rotate)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("rotate").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Swipe)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("swipe").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Zoom)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("zoom").GetNode());
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportedGesturesGet
