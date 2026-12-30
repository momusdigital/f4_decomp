// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14221df10  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:253
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_Clone {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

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
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x14221df10
                    SPtr<Event> Event::Clone() const
                    {
                        ASVM& asvm = static_cast<ASVM&>(GetVM());
                        StringManager& sm = asvm.GetStringManager();
                        SPtr<Event> result;
                        Value params[] = {Value(Type), Value(Bubbles), Value(Cancelable)};

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname typePropName(asvm.GetPublicNamespace(), sm.CreateConstString("type"));
                            Multiname bubblesPropName(asvm.GetPublicNamespace(), sm.CreateConstString("bubbles"));
                            Multiname cancelablePropName(asvm.GetPublicNamespace(), sm.CreateConstString("cancelable"));
                            Value typeProp, bubblesProp, cancelableProp;
                            Event* self = const_cast<Event*>(this);
                            if (self->GetProperty(typePropName, typeProp))
                                params[0] = typeProp;
                            if (self->GetProperty(bubblesPropName, bubblesProp))
                                params[1] = bubblesProp;
                            if (self->GetProperty(cancelablePropName, cancelableProp))
                                params[2] = cancelableProp;
                        }

                        asvm.ConstructInstance(result, GetEventClass(), 3, params);
                        result->CurrentTarget = CurrentTarget;
                        result->Target = Target;
                        result->DefaultPrevented = DefaultPrevented;
                        result->PropagationStopped = PropagationStopped;
                        result->ImmPropagationStopped = ImmPropagationStopped;
                        result->Phase = Phase;

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname targetPropName(asvm.GetPublicNamespace(), sm.CreateConstString("target"));
                            Multiname currentTargetPropName(asvm.GetPublicNamespace(), sm.CreateConstString("currentTarget"));
                            Multiname eventPhasePropName(asvm.GetPublicNamespace(), sm.CreateConstString("eventPhase"));
                            Value targetProp, currentTargetProp, eventPhaseProp;
                            Event* self = const_cast<Event*>(this);
                            if (self->GetProperty(targetPropName, targetProp) && targetProp.IsObject())
                                result->Target = targetProp.GetObject();
                            if (self->GetProperty(currentTargetPropName, currentTargetProp) && currentTargetProp.IsObject())
                                result->CurrentTarget = currentTargetProp.GetObject();
                            if (self->GetProperty(eventPhasePropName, eventPhaseProp))
                            {
                                eventPhaseProp.ToUInt32Value();
                                result->Phase = eventPhaseProp.AsUInt();
                            }
                        }
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_Clone

// @f4 0x142222370  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:359
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_InitLocalCoords {
extern const __m128 xmm_0000000000000000000000003f800000, xmm_00000000000000003f80000000000000;
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);

namespace Scaleform {
namespace Render {
template <class T> struct Point {
  T x, y;
  Point() {}
  Point(T x_, T y_) : x(x_), y(y_) {}
};
template <class T> struct Matrix2x4Data {
  T M[2][4];
};
template <class T>
class __declspec(align(16)) Matrix2x4 : public Matrix2x4Data<T> {
public:
  enum NoInit { NoInitValue };
  Matrix2x4(NoInit) {}
  Matrix2x4() {
    _mm_store_ps(M[0], xmm_0000000000000000000000003f800000);
    _mm_store_ps(M[1], xmm_00000000000000003f80000000000000);
  }
  Matrix2x4(const Matrix2x4 &other) {
    M[0][0] = other.M[0][0];
    M[0][1] = other.M[0][1];
    M[0][2] = other.M[0][2];
    M[0][3] = other.M[0][3];
    M[1][0] = other.M[1][0];
    M[1][1] = other.M[1][1];
    M[1][2] = other.M[1][2];
    M[1][3] = other.M[1][3];
  }
  void SetInverse(const Matrix2x4 &s) {
    T det = s.M[0][0] * s.M[1][1] - s.M[0][1] * s.M[1][0];
    if (det == 0) {
      M[0][0] = M[1][1] = 1;
      M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = 0;
      M[0][3] = -s.M[0][3];
      M[1][3] = -s.M[1][3];
    } else {
      T r = T(1) / det;
      M[0][0] = s.M[1][1] * r;
      M[1][1] = s.M[0][0] * r;
      M[0][1] = -(s.M[0][1] * r);
      M[1][0] = -(s.M[1][0] * r);
      M[0][3] = -(M[0][0] * s.M[0][3] + M[0][1] * s.M[1][3]);
      M[1][3] = -(M[1][0] * s.M[0][3] + M[1][1] * s.M[1][3]);
    }
  }
  Point<T> Transform(const Point<T> &p) const {
    Point<T> out(p);
    out.y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    out.x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    return out;
  }
  Matrix2x4 GetInverse() const {
    Matrix2x4 inv(*this);
    Matrix2x4 src(inv);
    inv.SetInverse(src);
    return inv;
  }
  Point<T> TransformByInverse(const Point<T> &p) const {
    Matrix2x4 inv = GetInverse();
    return inv.Transform(p);
  }
};
} // namespace Render
namespace GFx {
class DisplayObjectBase {
public:
  Render::Matrix2x4<float> World() const {
    Render::Matrix2x4<float> result;
    GetWorldMatrix(&result);
    return result;
  }
  void GetWorldMatrix(Render::Matrix2x4<float> *) const;
};
namespace AS3 {
class Object;
class Value {
  unsigned Flags;
  void *Bonus;
  void *V[2];
  void ReleaseWeakRef();

public:
  void AssignUnsafe(Object *);
  Value(Object *obj) : Flags(0), Bonus(0) { AssignUnsafe(obj); }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
  }
};
class VMAppDomain;
class VM {
public:
  char state[416];
  VMAppDomain *CurrentDomain;
  VMAppDomain *current() const { return CurrentDomain; }
  bool IsOfType(const Value &, const char *, VMAppDomain &);
};
struct Traits {
  char traitData[128];
  VM *pVM;
};
class Object {
public:
  char objectData[40];
  Traits *pTraits;
  Traits &GetTraits() const { return *pTraits; }
  VM &GetVM() const { return *GetTraits().pVM; }
};
namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
public:
  char displayState[48];
  GFx::DisplayObjectBase *pDispObj;
};
} // namespace fl_display
namespace fl_events {
class Event : public Object {
public:
  char eventState[32];
  Object *Target;
  Object *GetTarget() const { return Target; }
  char phaseState[8];
};
class GestureEvent : public Event {
  bool AltKey, CtrlKey, ShiftKey, CommandKey, ControlKey;

public:
  void InitLocalCoords();

private:
  double LocalX, LocalY, StageX, StageY;
  int Phase;
  bool LocalInitialized;
};
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
using namespace Scaleform;
using namespace GFx::AS3;
using namespace Instances;
// src: PC_PDB_2019 0x142222370
void fl_events::GestureEvent::InitLocalCoords() {
  if (this->LocalInitialized)
    return;
  if (this->Target &&
      GetVM().IsOfType(Value(this->Target), "flash.display.DisplayObject",
                       *GetVM().current())) {
    Render::Matrix2x4<float> m(Render::Matrix2x4<float>::NoInitValue);
    m = static_cast<fl_display::DisplayObject *>(this->Target)
            ->pDispObj->World();
    float x = float(StageX);
    float y = float(StageY);
    Render::Point<float> stage;
    stage.x = x;
    stage.y = y;
    Render::Point<float> local = m.TransformByInverse(stage);
    this->LocalX = local.x;
    this->LocalY = local.y;
  } else {
    this->LocalX = this->LocalY = 0;
  }
  this->LocalInitialized = true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_InitLocalCoords

// @f4 0x1422225d0  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:226
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords {
// src: PC_PDB_2019 0x1422225d0 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }
        };

        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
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

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members before it are one gap
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x38];
                    };

                    // src: PDB 1.10.155 (class, base)
                    class GestureEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base, members TapLocalX, TapLocalY, TapStageX, TapStageY, LocalInitialized, TapStageSet,
                    // InitLocalCoords)
                    class PressAndTapGestureEvent : public GestureEvent
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        double TapLocalX;
                        double TapLocalY;
                        double TapStageX;
                        double TapStageY;
                        bool LocalInitialized;
                        bool TapStageSet;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the stage position was set and the target is a
                    // display object, the stage position is carried back through the inverse of the target's world matrix to the
                    // target's own coordinates, otherwise both local coordinates are zero
                    void PressAndTapGestureEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (TapStageSet && Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m = dobj->pDispObj->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(TapStageX), static_cast<float>(TapStageY));
                                p = m.TransformByInverse(p);
                                TapLocalX = p.x;
                                TapLocalY = p.y;
                            }
                            else
                            {
                                TapLocalX = TapLocalY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords

// @f4 0x142222850  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:513
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords {
// src: PC_PDB_2019 0x142222850 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class InteractiveObject;

        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
            InteractiveObject* GetParent() const { return pParent; }

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObjectBase
        {
        };

        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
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

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members around it are gaps
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, members LocalX, LocalY, SizeX, SizeY, StageX, StageY, LocalInitialized, InitLocalCoords)
                    class TouchEvent : public Event
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        double LocalX;
                        double LocalY;
                        double SizeX;
                        double SizeY;
                        double StageX;
                        double StageY;
                        unsigned char unknown0a0[0xd];
                        bool LocalInitialized;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the target is a display object, the stage position
                    // and the contact size are carried back through the inverse of the target's world matrix into the target's own
                    // coordinates (the position into the local coordinates, the size over itself), otherwise all four are zero
                    void TouchEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m = dobj->pDispObj->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(StageX), static_cast<float>(StageY));
                                p = m.TransformByInverse(p);
                                LocalX = p.x;
                                LocalY = p.y;

                                Render::PointF p1(static_cast<float>(SizeX), static_cast<float>(SizeY));
                                p1 = m.TransformByInverse(p1);
                                SizeX = p1.x;
                                SizeY = p1.y;
                            }
                            else
                            {
                                LocalX = LocalY = SizeX = SizeY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords

// @f4 0x142222c50  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:290
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords {
// src: PC_PDB_2019 0x142222c50 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class InteractiveObject;

        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
            InteractiveObject* GetParent() const { return pParent; }

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObjectBase
        {
        };

        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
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

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members around it are gaps
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, members StageX and StageY)
                    class GestureEvent : public Event
                    {
                    protected:
                        unsigned char unknown070[8];
                        double StageX;
                        double StageY;
                    };

                    // src: PDB 1.10.155 (class, base, members OffsetX, OffsetY, LocalOffsetX, LocalOffsetY, LocalInitialized,
                    // InitLocalCoords)
                    class TransformGestureEvent : public GestureEvent
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        unsigned char unknown088[8];
                        double OffsetX;
                        double OffsetY;
                        double LocalOffsetX;
                        double LocalOffsetY;
                        unsigned char unknown0b0[0x18];
                        bool LocalInitialized;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the target is a display object, the stage position
                    // and the stage position moved by the gesture's offset are each carried back through the inverse of the
                    // parent's world matrix (the identity when there is no parent), and the local offset is their difference;
                    // otherwise the local offset is zero
                    void TransformGestureEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m;
                                if (dobj->pDispObj->GetParent())
                                    m = dobj->pDispObj->GetParent()->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(StageX), static_cast<float>(StageY));
                                p = m.TransformByInverse(p);
                                Render::PointF p1(static_cast<float>(StageX + OffsetX), static_cast<float>(StageY + OffsetY));
                                p1 = m.TransformByInverse(p1);

                                LocalOffsetX = p1.x - p.x;
                                LocalOffsetY = p1.y - p.y;
                            }
                            else
                            {
                                LocalOffsetX = LocalOffsetY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords

// @f4 0x1422291b0  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:134
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class AccelerometerEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats AccelerometerEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x1422291b0
void AccelerometerEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("AccelerometerEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("timestamp")),
        Value(vm.GetStringManager().CreateConstString("accelerationX")),
        Value(vm.GetStringManager().CreateConstString("accelerationY")),
        Value(vm.GetStringManager().CreateConstString("accelerationZ"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_toString

// @f4 0x1422294c0  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:66
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class AppLifecycleEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats AppLifecycleEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x1422294c0
void AppLifecycleEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("AppLifecycleEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("status"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_toString

// @f4 0x142229710  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:63
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class ErrorEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats ErrorEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142229710
void ErrorEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("ErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text")),
        Value(vm.GetStringManager().CreateConstString("errorID"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_toString

// @f4 0x1422299d0  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:211
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_toString {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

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
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        void formatToString(Value& result, unsigned argc, const Value* const argv);
                        void toString(ASString& result);
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x1422299d0
                    void Event::toString(ASString& result)
                    {
                        Value res;
                        VM& vm = GetVM();
                        Value params[] = {
                            Value(vm.GetStringManager().CreateConstString(GetEventClassName())),
                            Value(vm.GetStringManager().CreateConstString("type")),
                            Value(vm.GetStringManager().CreateConstString("bubbles")),
                            Value(vm.GetStringManager().CreateConstString("cancelable")),
                            Value(vm.GetStringManager().CreateConstString("eventPhase"))
                        };
                        formatToString(res, 5, params);
                        res.Convert2String(result);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_toString

// @f4 0x142229c20  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:131
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode* pnode) {
        pNode = pnode;
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    template <size_t N>
    ASString CreateConstString(const char (&pstr)[N]) {
        return ASString(CreateConstStringNode(pstr, N - 1, 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kThunkFunction = 9
    };

    union {
        uint32_t Flags;
        struct {
            uint32_t Kind : 5;
            uint32_t Reserved : 4;
            uint32_t WeakRef : 1;
        } Bits;
    };
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data[2];

    Value() : Flags(0), Bonus(0) {}
    explicit Value(const ASString& v);

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsRefCounted() const {
        return GetKind() > kThunkFunction;
    }

    bool IsWeakRef() const {
        return Bits.WeakRef != 0;
    }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

class StringManagerHolder {
public:
    uint8_t pad00[0x208];
    ASStringManager* pStringManager;
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManagerHolder* pStringManagerHolder;

    ASStringManager& GetStringManager() const {
        return *pStringManagerHolder->pStringManager;
    }
};

namespace InstanceTraits {
class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};
} // namespace InstanceTraits

template <typename T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {

namespace fl_display {
class InteractiveObject;
} // namespace fl_display

namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    InstanceTraits::Traits* pTraits;
    uint8_t pad30[0x30];

    VM& GetVM() const { return *pTraits->pVM; }
    void formatToString(Value& result, unsigned int argc, const Value* const argv);
};

class FocusEvent : public Event {
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;

    void toString(ASString& result);
};

// src: PC_PDB_2019 0x142229c20
void FocusEvent::toString(ASString& result) {
    Value res;
    VM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("FocusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("keyCode"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_toString

// @f4 0x142229f30  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:210
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class GeolocationEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats GeolocationEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142229f30
void GeolocationEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GeolocationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("latitude")),
        Value(vm.GetStringManager().CreateConstString("longitude")),
        Value(vm.GetStringManager().CreateConstString("altitude")),
        Value(vm.GetStringManager().CreateConstString("hAccuracy")),
        Value(vm.GetStringManager().CreateConstString("vAccuracy")),
        Value(vm.GetStringManager().CreateConstString("speed")),
        Value(vm.GetStringManager().CreateConstString("heading")),
        Value(vm.GetStringManager().CreateConstString("timestamp"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_toString

// @f4 0x14222a360  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:246
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class GestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats GestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222a360
void GestureEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_toString

// @f4 0x14222a820  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class IOErrorEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats IOErrorEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222a820
void IOErrorEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("IOErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("text"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_toString

// @f4 0x14222aa00  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:203
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class KeyboardEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats KeyboardEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222aa00
void KeyboardEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("KeyboardEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("charCode")),
        Value(vm.GetStringManager().CreateConstString("keyCode")),
        Value(vm.GetStringManager().CreateConstString("keyLocation")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_toString

// @f4 0x14222adf0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:302
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class MouseEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats MouseEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222adf0
void MouseEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("MouseEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("delta"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_toString

// @f4 0x14222b2b0  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:87
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct EventStringMgrRef {
    uint8_t pad00[0x208];
    ASStringManager* pManager;

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(pManager->CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

struct EventVM {
    uint8_t pad00[0x10];
    EventStringMgrRef* StringManagerRef;

    EventStringMgrRef& GetStringManager() const {
        return *StringManagerRef;
    }
};

struct EventTraits {
    uint8_t pad00[0x80];
    EventVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual const char* GetEventName() const;

    uint8_t pad08[0x20];
    EventTraits* pTraits;
    uint8_t pad30[0x30];

    EventVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class NetStatusEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats NetStatusEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b2b0
void NetStatusEvent::toString(ASString& result) {
    EventStringMgrRef& sm = GetVM().GetStringManager();
    Value params[] = {
        Value(sm.CreateConstString(GetEventName())),
        Value(sm.CreateConstString("type")),
        Value(sm.CreateConstString("bubbles")),
        Value(sm.CreateConstString("cancelable")),
        Value(sm.CreateConstString("info")),
        Value(sm.CreateConstString("target"))
    };
    Value v;
    formatToString(v, sizeof(params) / sizeof(params[0]), params);
    v.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_toString

// @f4 0x14222b530  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class PressAndTapGestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats PressAndTapGestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b530
void PressAndTapGestureEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("PressAndTapGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("tapLocalX")),
        Value(vm.GetStringManager().CreateConstString("tapLocalY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_toString

// @f4 0x14222b9e0  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:93
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class ProgressEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats ProgressEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b9e0
void ProgressEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("ProgressEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("bytesLoaded")),
        Value(vm.GetStringManager().CreateConstString("bytesTotal"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_toString

// @f4 0x14222bca0  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:76
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class StageOrientationEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats StageOrientationEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222bca0
void StageOrientationEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("StageOrientationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("beforeOrientation")),
        Value(vm.GetStringManager().CreateConstString("afterOrientation"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_toString

// @f4 0x14222bf20  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:94
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class StatusEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats StatusEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222bf20
void StatusEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("StatusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("level"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_toString

// @f4 0x14222c1e0  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TextEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats TextEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222c1e0
void TextEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TextEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_toString

// @f4 0x14222c470  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:345
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TouchEvent : public Event {
public:
    bool AltKey;
    bool CtrlKey;
    bool ShiftKey;
    bool CommandKey;
    bool ControlKey;
    uint8_t pad65[3];
    void* RelatedObj;
    double LocalX;
    double LocalY;
    double SizeX;
    double SizeY;
    double StageX;
    double StageY;
    double Pressure;
    long TouchPointID;
    bool PrimaryPoint;
    bool LocalInitialized;

    void toString(ASString& result);
};

// Formats TouchEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222c470
void TouchEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TouchEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("touchPointID")),
        Value(vm.GetStringManager().CreateConstString("isPrimaryTouchPoint")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("sizeX")),
        Value(vm.GetStringManager().CreateConstString("sizeY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_toString

// @f4 0x14222ca80  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:154
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_toString {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TransformGestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats TransformGestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222ca80
void TransformGestureEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TransformGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("scaleX")),
        Value(vm.GetStringManager().CreateConstString("scaleY")),
        Value(vm.GetStringManager().CreateConstString("rotation")),
        Value(vm.GetStringManager().CreateConstString("offsetX")),
        Value(vm.GetStringManager().CreateConstString("offsetY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_toString
