// Functions of bsscript/BSScriptArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"
#include "shared/StringHandle.h"
#include "shared/FixedString.h"

// @f4 0x142718050  bsscript/BSScriptArray.cpp:30
namespace ns_BSScript_Array_dtor {
// One stored element; the array stores them 0x10 bytes apart.  src: reasoned name
struct StoredElement
{
    char pad0[0x10];
};

// The array of stored elements.  src: reasoned name
struct StoredArray
{
    BSTArrayHeapAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;                // +0x10
};

// The owner of the array.  src: reasoned name
struct Array
{
    char pad0[0x18];
    StoredArray m_array;  // +0x18
};

// Destroys one stored element.  src: reasoned name
void BSScript_Variable_Cleanup(StoredElement* aElement);

// The array base's destructor.  src: reasoned name
void BSTArrayBase_dtor(BSTArrayBase* aBase);

// The allocator's destructor.  src: reasoned name
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* aAllocator);

// Destroys the array and its elements.  src: reasoned name
void BSScript_Array_dtor(Array* self)
{
    StoredArray* array = &self->m_array;
    if (array->m_allocator.data)
    {
        if (array->m_base.size)
        {
            size_t count = array->m_base.size;
            StoredElement* element = (StoredElement*)array->m_allocator.data;
            do
            {
                BSScript_Variable_Cleanup(element);
                element = (StoredElement*)((char*)element + 0x10);
            } while (--count);
        }
        array->m_allocator.Deallocate();
        array->m_base.size = 0;
    }
    BSTArrayBase_dtor(&array->m_base);
    BSTArrayHeapAllocator_dtor(&array->m_allocator);
}
}   // namespace ns_BSScript_Array_dtor

// @f4 0x142718290  bsscript/BSScriptArray.cpp:111
class SaveVisitor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* GetWriter();
};

void BSScript_Internal_WritableStringTable_AddToStringTable(void* writer, void* data);

struct Child {
    void BSScript_Variable_PreSave(SaveVisitor* visitor);

    uint8_t unk00[0x10];
};

struct Item {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

struct Header {
    int32_t BSScript_TypeInfo_GetRawType();
    Item* BSScript_TypeInfo_GetObjectTypeInfo();
    Item* BSScript_TypeInfo_GetStructTypeInfo();
};

struct ChildIterator {
    __forceinline ChildIterator() : position(0) {}
    __forceinline bool operator!=(const ChildIterator& other) const {
        return position != other.position;
    }
    __forceinline ChildIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline Child& operator*() const {
        return *position;
    }

    Child* position;
};

struct Node {
    __forceinline ChildIterator begin() {
        ChildIterator it;
        if (childCount) {
            it.position = children;
        }
        return it;
    }
    __forceinline ChildIterator end() {
        ChildIterator it;
        if (childCount) {
            it.position = children + childCount;
        }
        return it;
    }

    void BSScript_Array_PreSave(SaveVisitor* visitor);

    uint64_t unk00;
    Header header;
    uint8_t pad09[0xf];
    Child* children;
    uint64_t childCapacity;
    uint32_t childCount;
};

// Saves the node and its children.
void Node::BSScript_Array_PreSave(SaveVisitor* visitor) {
    int32_t type = header.BSScript_TypeInfo_GetRawType();
    Item* item = 0;
    if (type == 1) {
        item = header.BSScript_TypeInfo_GetObjectTypeInfo();
    } else if (type == 7) {
        item = header.BSScript_TypeInfo_GetStructTypeInfo();
    }
    if (item) {
        BSScript_Internal_WritableStringTable_AddToStringTable(visitor->GetWriter(), item->data);
    }
    for (Child& child : *this) {
        child.BSScript_Variable_PreSave(visitor);
    }
}

// @f4 0x142718340  bsscript/BSScriptArray.cpp:138
namespace ns_BSScript_Array_SaveArray {
typedef void (*Callback)(__int64, __int64, int);
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_vftable[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
unsigned char BSScript_Variable_WriteVariable(__int64, __int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);

int BSScript_Array_SaveArray(__int64 obj, __int64 arStorage, __int64 aSaveLoadInterface, __int64 aVM)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } uicurElement;
    unsigned int value3;
    unsigned char flag;
    __int64 value4;
    __int64 third2;
    __int64 sixth2;
    __int64 fifth2;
    value3 = 0;
    flag = 1;
    uicurElement.first = value3;
    again:
    if (value3 < (unsigned int)*(int*)(obj + 0x28)) {
        if (flag != 0) {
            if (BSScript_Variable_WriteVariable(((__int64)value3 << 4) + *(__int64*)(obj + 0x18), arStorage, aSaveLoadInterface) != 0) {
                flag = 1;
                goto done;
            }
        }
        value4 = (__int64)&uicurElement;
        third2 = (__int64)&uicurElement.third;
        flag = 0;
        uicurElement.sixth = aSaveLoadInterface;
        uicurElement.seventh = obj;
        uicurElement.eighth = value4;
        BSScript_ICachedErrorMessage_ctor(third2);
        sixth2 = (__int64)&uicurElement.sixth;
        fifth2 = (__int64)&uicurElement.fifth;
        uicurElement.fourth = sixth2;
        uicurElement.third = (__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_vftable;
        BSFixedString_ctor(fifth2);
        ((Callback)*(__int64*)((char*)*(__int64*)aVM + 0x1e8))(aVM, (__int64)&uicurElement.third, 2);
        BSFixedString_dtor((__int64)&uicurElement.fifth);
        BSScript_ICachedErrorMessage_dtor((__int64)&uicurElement.third);
        done:
        value3 = (unsigned int)uicurElement.first + 1;
        uicurElement.first = value3;
        if (flag != 0) goto again;
    }
    return (unsigned int)flag;
}
}   // namespace ns_BSScript_Array_SaveArray

// @f4 0x142718440  bsscript/BSScriptArray.cpp:169
// Always true (a trivial override).
bool BSScript_Array_SaveEmptyArray()
{
    return true;
}

// @f4 0x142718790  bsscript/BSScriptArray.cpp:233
namespace ns_BSScript_Array_ClearRefVariables {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        // Whether the variable's value can hold references to other script data (objects, arrays, variants, structs).
        bool QHoldsReferences(TypeInfo::RawType aeRawType) const
        {
            return kVarType.IsArray() || aeRawType == TypeInfo::kObject || aeRawType == TypeInfo::kVar || aeRawType == TypeInfo::kStruct;
        }

    private:
        friend class Array;

        void ClearRefVariables();

    public:
        TypeInfo kVarType;   // 0x00
        void* pValue;        // 0x08
    };

    // src: PC_PDB_2019 (BSScript::Array, 48 bytes: the element type, its lock, the elements at 0x18)
    class Array
    {
    private:
        void ClearRefVariables();

        unsigned int uiRefCount;                 // 0x00
        TypeInfo ElementType;                    // 0x08
        BSSpinLock ElementsLock;                 // 0x10
        BSTArray<Variable> ElementsA;            // 0x18
    };

    // Clears the references the array's elements hold.
    // src: PC_PDB_2019 0x142718790
    void Array::ClearRefVariables()
    {
        for (BSTArray<Variable>::iterator it = ElementsA.begin(), itEnd = ElementsA.end(); it != itEnd; ++it)
        {
            Variable& rVariable = *it;
            const TypeInfo::RawType eRawType = rVariable.kVarType.GetRawType();
            if (eRawType != TypeInfo::kNone && (!rVariable.QHoldsReferences(eRawType) || rVariable.pValue))
                rVariable.ClearRefVariables();
        }
    }
}
}   // namespace ns_BSScript_Array_ClearRefVariables

// @f4 0x142718880  bsscript/BSScriptArray.cpp:244
namespace ns_BSScript_Array_ClearCircularRefsToSelf {
// src: PC_PDB_2019 0x142718880

namespace BSScript {

class Variable {
public:
    uint8_t value[16];   // 16-byte element
};

class TypeInfo {
public:
    uint8_t value[8];
};

class Array {
public:
    // Elements of ElementsA, laid out as the game's BSTArray<Variable>.
    struct ElementArray {
        Variable* data;           // +0x00
        uint8_t reserved[8];      // +0x08
        uint32_t count;           // +0x10

    };

private:
    void ClearCircularRefsToSelf();

    uint8_t refCount[8];         // +0x00 BSIntrusiveRefCounted
    TypeInfo ElementType;        // +0x08
    BSSpinLock ElementsLock;     // +0x10
    ElementArray ElementsA;      // +0x18
};

}   // namespace BSScript

extern "C" void BSScript_Variable_ClearIfRefTo(BSScript::Variable* variable, uint64_t self);

void BSScript::Array::ClearCircularRefsToSelf()
{
    Variable* last = nullptr;
    Variable* first = last;
    if (ElementsA.count) {
        first = ElementsA.data;
        last = first + ElementsA.count;
    }
    for (Variable* element = first; element != last; ++element)
        BSScript_Variable_ClearIfRefTo(element, reinterpret_cast<uint64_t>(this));
}
}   // namespace ns_BSScript_Array_ClearCircularRefsToSelf

// @f4 0x1427188e0  bsscript/BSScriptArray.cpp:254
namespace ns_BSScript_Array_CountRefsToRef {
// src: PC_PDB_2019 0x1427188e0
// BSScript::Array::CountRefsToRef

template<class T> class BSTScrapSet {};
extern "C" {
    unsigned int BSScript_Variable_CountRefsToRef(void* self, unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) throw();
}
namespace BSScript {
struct Variable { char m_pad[16]; };
class Array {
private:
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) const;
    char m_pad00[8];
    char m_pad08[8];
    mutable BSSpinLock ElementsLock;
    void* m_data;
    char m_pad20[8];
    unsigned int m_size;
    unsigned int m_capacity;
};
}

unsigned int BSScript::Array::CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) const
{
    unsigned int result = 0;
    if (auiRecursionLeft) {
    BSAutoLock<BSSpinLock> lock(ElementsLock);
    Variable* begin = 0;
    Variable* end = 0;
    unsigned int count = m_size;
    if (count) { begin = static_cast<Variable*>(m_data); end = begin + count; }
    struct ItRef { Variable* p; } it = { begin };
    for (; it.p != end; ++it.p)
        result += BSScript_Variable_CountRefsToRef(it.p, auiRef, arCountedObjects, auiRecursionLeft - 1);
    }
    return result;
}
}   // namespace ns_BSScript_Array_CountRefsToRef

// @f4 0x142718b60  bsscript/BSScriptArray.cpp:150
namespace ns_BSScriptArray_lambda_b13012d6_operator_call {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// A string handle owned by the engine, assigned from a C string.
class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);

private:
    const char* text;
};

struct ElementSource;

// The virtual table shared by element sources. Only the entry used here is modelled;
// the rest keep its offsets.
struct ElementSourceVtbl {
    void* reserved[15];
    unsigned __int64 (*getElementId)(ElementSource* source, unsigned __int64 formId);
};

struct ElementSource {
    const ElementSourceVtbl* vtbl;
};

// One array held by the record being written to the save game.
struct ArrayRecord {
    ElementSource* source;
    unsigned __int64 formId;
    BSTArrayBase* array;
};

// Builds the message reported when one element of an array cannot be written to
// the save game: the element index on the array's address.
void BSScriptArray_lambda_b13012d6_operator_call(ArrayRecord* record, BSFixedString* arsError)
{
    unsigned __int64 elementId = record->source->vtbl->getElementId(record->source, record->formId);
    char serrorText[0x400];
    FormatTextBuffer(serrorText, sizeof(serrorText), "Failed to write element %u on array 0x%016llX to save game",
                     record->array->size, elementId);
    *arsError = serrorText;
}
}   // namespace ns_BSScriptArray_lambda_b13012d6_operator_call

// @f4 0x142718bf0  bsscript/BSScriptArray.cpp:216
namespace ns_BSScriptArray_lambda_abf18b61_operator_call {
// The object a formatted message is built from.  src: reasoned name
class MessageSource {
public:
    virtual void Slot00();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject();
    virtual void SetSaveHandleForObject();
    virtual void Slot50();
    virtual void Slot58();
    virtual void GetSaveHandleForStruct();
    virtual void SetSaveHandleForStruct();
    virtual void GetStructBySaveHandle();
    virtual const char* GetText(void* argument);  // vtable slot 0x78

    uint8_t m_pad08[8];
};

// The string class the result is assigned to.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    void* m_data;
};

// The owner of the source object and of the array that failed.  src: reasoned name
struct MessageOwner {
    MessageSource* m_source;  // +0x00
    void** m_argument;        // +0x08
    int32_t* m_index;         // +0x10
};

// The format of the failure message.  src: reasoned name
extern "C" char str_Failed_to_read_element_data_for_element[];

// Writes a formatted message into the caller's buffer.  src: reasoned name
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
// Assigns the failure message to the caller's string.  src: reasoned name
extern "C" BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* text);

// Builds the "failed to read element data" message and stores it in the
// caller's string.  src: reasoned name
BSFixedString& FormatElementError(MessageOwner* self, BSFixedString* arsError)
{
    char serrorText[0x400];

    BSsprintf_char_uint64(serrorText, 0x400, str_Failed_to_read_element_data_for_element, *self->m_index,
                  self->m_source->GetText(*self->m_argument));

    return *arsError = serrorText;
}
}   // namespace ns_BSScriptArray_lambda_abf18b61_operator_call

// @f4 0x142718c80  bsscript/BSScriptArray.cpp:278
namespace ns_BSScriptArray_lambda_2f5407eb_operator_call {
// Fixed-capacity string of BSStaticStringT<1024>: inline characters, then the
// length fields.  src: PDB 1.10.155
struct BSStringBuffer1024
{
    char memberString[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// What the captured element supplies: its position, printed as "%u".
struct ArrayElementInfo  // src: reasoned
{
    unsigned int index;
};

// Capture of the element dumper: the element and the callback run per name.
struct ElementDumpCapture
{
    ArrayElementInfo* element;                  // +0
    std::function<void(BSFixedString&)>* sink;  // +8
};

void BSFixedString_ctor(BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);
void BSFixedString_operator_shl(BSFixedString* string, const char* text);
const char* BSFixedString_QString(BSFixedString* string);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringBuffer1024* buffer, const char* format, const char* text, unsigned int index);

extern const unsigned char str_empty[];
extern const char str_s_u_2[];  // "%s[%u]"

// Formats one array element name as "<name>[<index>]" and hands it to the sink.
// src: PC_PDB_2019 0x142718c80
void BSScriptArray_lambda_2f5407eb_operator_call(ElementDumpCapture* capture, BSFixedString* arName)
{
    BSFixedString namePrefix;
    BSFixedString_ctor(&namePrefix);

    (*capture->sink)(namePrefix);

    BSStringBuffer1024 buffer;
    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* name = BSFixedString_QString(&namePrefix);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_s_u_2, name, capture->element->index);

    const char* text = reinterpret_cast<const char*>(str_empty);
    if (buffer.pString != nullptr)
        text = buffer.pString;
    BSFixedString_operator_shl(arName, text);

    buffer.pString = nullptr;
    BSFixedString_dtor(&namePrefix);
}
}   // namespace ns_BSScriptArray_lambda_2f5407eb_operator_call

// @f4 0x142718fe0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_abf18b61 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_abf18b61

// @f4 0x142719060  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b13012d6 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b13012d6

// @f4 0x142719290  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor_uint {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor_uint

// @f4 0x142719320  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_ctor

// @f4 0x142719360  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_ctor

// @f4 0x1427193e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_dtor {
extern void BSScript_Variable_Cleanup(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSScript_Variable_Cleanup(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_dtor

// @f4 0x142719470
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_dtor

// @f4 0x142719490
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_dtor

// @f4 0x1427194f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_abf18b61 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_abf18b61 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_abf18b61* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_abf18b61* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_abf18b61* CachedErrorMessageImpl_abf18b61::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_abf18b61

// @f4 0x142719560
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b13012d6 {
struct StringEntry;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* text;
    FixedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b13012d6(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b13012d6(uint32_t flags)
{
    BSFixedString_dtor(&cachedText);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b13012d6

// @f4 0x1427195d0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_2f5407eb(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1427196b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_AddUninitialized {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_VariableArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1427196f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Clear {
// Destructor run on one element of the array: releases whatever reference the
// element holds.  src: reasoned name (16-byte element, reference release)
void BSScript_Variable_Cleanup(void* item);

// One element of the array; only its size is known here.
struct ArrayItem {
    uint64_t unk00;
    uint64_t unk08;
};

// An owning dynamic array: the heap block from BSTArrayHeapAllocator, the
// element count from BSTArrayBase.  src: reasoned name (layout from RTTI)
class ArrayHolder : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Clear(bool freeMemory);
};

// Destroys every element and, when asked, gives the block back to the heap.
void ArrayHolder::BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
    if (this->data != NULL) {
        if (this->size != 0) {
            ArrayItem* item = (ArrayItem*)this->data;
            uint64_t count = this->size;
            do {
                BSScript_Variable_Cleanup(item);
                ++item;
            } while (--count != 0);
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        this->size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Clear

// @f4 0x142719760  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_DestructItems {
void BSScript_Variable_Cleanup(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSScript_Variable_Cleanup(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_DestructItems

// @f4 0x1427197b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;
struct IVMSaveLoadInterface;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    IVMSaveLoadInterface* m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
};

struct IVMSaveLoadInterface
{
    virtual void vf0();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject();
    virtual void SetSaveHandleForObject();
    virtual void vf10();
    virtual void vf11();
    virtual void GetSaveHandleForStruct();
    virtual void SetSaveHandleForStruct();
    virtual void GetStructBySaveHandle();
    virtual void* GetSaveHandleForArray(void*);
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(Object2*, void*);
void BSFixedString_operator_assign(void*, Object2*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    Object2* sub = (Object2*)&apArg1->m10;
    void* value8 = apArg1;
    {
        unsigned char tmp[1024];
        if (sub->m0 == BSFixedString_QEmptyString_empty)
        {
            Object3* value4 = apArg1->m8;
            void* result3 = apArg1->m8->m0->GetSaveHandleForArray(apArg1->m8->m8->m0);
            BSsprintf_char_uint64(tmp, 0x400, "Failed to read element data for element %u in array 0x%016llX from save", value4->m10->m0, result3);
            BSFixedString_operator_shl(sub, tmp);
            value8 = value4;
        }
    }
    BSFixedString_operator_assign(arMessage, sub);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_GetErrorMsg

// @f4 0x142719870  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;
struct IVMSaveLoadInterface;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    IVMSaveLoadInterface* m0; // +0x0
    void* m8; // +0x8
    Object5* m10; // +0x10
};

struct IVMSaveLoadInterface
{
    virtual void vf0();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject();
    virtual void SetSaveHandleForObject();
    virtual void vf10();
    virtual void vf11();
    virtual void GetSaveHandleForStruct();
    virtual void SetSaveHandleForStruct();
    virtual void GetStructBySaveHandle();
    virtual void* GetSaveHandleForArray(void*);
};

struct Object5
{
    int m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(Object2*, void*);
void BSFixedString_operator_assign(void*, Object2*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    Object2* sub = (Object2*)&apArg1->m10;
    void* value8 = apArg1;
    {
        unsigned char tmp[1024];
        if (sub->m0 == BSFixedString_QEmptyString_empty)
        {
            Object3* value4 = apArg1->m8;
            void* result3 = apArg1->m8->m0->GetSaveHandleForArray(apArg1->m8->m8);
            BSsprintf_char_uint64(tmp, 0x400, "Failed to write element %u on array 0x%016llX to save game", value4->m10->m0, result3);
            BSFixedString_operator_shl(sub, tmp);
            value8 = value4;
        }
    }
    BSFixedString_operator_assign(arMessage, sub);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b13012d6_GetErrorMsg

// @f4 0x142719930  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InitialReserve

// @f4 0x142719970  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_2f5407eb {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2f5407eb;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5407eb96d0a1b6dc937f3276f48c32>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5407eb_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2f5407eb;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_2f5407eb

// @f4 0x1427199f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2f5407eb {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f5407eb...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2f5407ebFuncImpl
{
    virtual Lambda2f5407ebFuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f5407ebFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f5407ebFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2f5407ebFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2f5407eb

// @f4 0x142719a50  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_2f5407eb {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptArray_lambda_2f5407eb_operator_call(void*);

void std_Func_impl_Do_call_lambda_2f5407eb(Object* apArg1)
{
    BSScriptArray_lambda_2f5407eb_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_2f5407eb

// @f4 0x142719a60  VC/xrefwrap:326
// Returns the object it is handed unchanged.
void* std_Callable_base_lambda_2f5407eb_0_Get_BSScriptArray(void* object)
{
    return object;
}

// @f4 0x142719a70  VC/xrefwrap:321
struct Holder;

Holder* std_Callable_base_lambda_2f5407eb_0_Get_BSScriptArray_2(Holder* self)
{
    return self;
}

// @f4 0x142719a80  VC/functional:239
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2f5407eb(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x142719a90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2f5407eb {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2f5407eb;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5407eb96d0a1b6dc937f3276f48c32>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5407eb_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2f5407eb;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_2f5407eb

// @f4 0x142719b10  VC/functional:239
// src: reasoned name

extern unsigned char lambda_2f5407eb_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_2f5407eb()
{
    return lambda_2f5407eb_RTTI_Type_Descriptor;
}

// @f4 0x142719b20  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2f5407eb {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_2f5407eb(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2f5407eb

// @f4 0x142719bb0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2f5407eb {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_2f5407eb(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2f5407eb

// @f4 0x142b485c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptArray {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptArray;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptArray();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptArray()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptArray, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptArray);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptArray

// @f4 0x142b485f0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptArray {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptArray[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptArray();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptArray()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptArray, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptArray);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptArray

// @f4 0x142b48620  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptArray {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptArray;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptArray();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptArray()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptArray, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptArray);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptArray

// @f4 0x142b48650  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptArray {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptArray;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptArray();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptArray()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptArray, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptArray);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptArray

// @f4 0x142b48680  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptArray[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptArray();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptArray()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptArray, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptArray);
}

// @f4 0x142c07840
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptArray {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptArray;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptArray() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptArray); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptArray

// @f4 0x142c07850
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptArray {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptArray;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptArray() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptArray); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptArray

// @f4 0x142c07860
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptArray {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptArray;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptArray() { BSFixedString_dtor(&sSelfVarNameC_BSScriptArray); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptArray

// @f4 0x142c07870
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptArray {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptArray;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptArray() { BSFixedString_dtor(&sStateVarNameC_BSScriptArray); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptArray

// @f4 0x142c07880
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptArray {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptArray;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptArray() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptArray); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptArray
