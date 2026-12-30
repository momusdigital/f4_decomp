// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextFieldDef.cpp, TextKeyMap::InitWindowsKeyMap (line 249) with TextKeyMap::AddKeyEntry
//      (inlined, same file), Array::InsertAt (Kernel/SF_Array.h), Alg::LowerBound (Kernel/SF_Alg.h), GFx_Loader.h (TextKeyMap)
// src: PC_PDB_2019 0x1422f7ec0
extern "C" void* memmove(void* dest, const void* src, unsigned long long count);

inline void* operator new(unsigned long long, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long SPInt;
typedef unsigned char UByte;

template<class T> struct ArrayData
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void Scaleform_ArrayData_Resize_TextKeyMap(UPInt newSize);
    inline void Resize(UPInt newSize) { Scaleform_ArrayData_Resize_TextKeyMap(newSize); }
};

template<class T> class Array
{
public:
    ArrayData<T> Data;
    inline UPInt GetSize() const { return Data.Size; }
    inline const T& operator[](UPInt index) const { return Data.Data[index]; }
    inline void InsertAt(UPInt index, const T& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            memmove(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(T));
        }
        new (Data.Data + index) T(val);
    }
};

namespace Alg
{
template<class Arr, class Value, class Less>
UPInt LowerBoundSliced(const Arr& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Arr, class Value, class Less>
UPInt LowerBound(const Arr& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

namespace GFx {

class State
{
public:
    virtual ~State();
    char pad[0x10];
};

class TextKeyMap : public State
{
public:
    enum KeyAction
    {
        KeyAct_None,
        KeyAct_ToggleSelectionMode,
        KeyAct_EnterSelectionMode,
        KeyAct_LeaveSelectionMode,
        KeyAct_Left,
        KeyAct_Right,
        KeyAct_Up,
        KeyAct_Down,
        KeyAct_PageUp,
        KeyAct_PageDown,
        KeyAct_LineHome,
        KeyAct_LineEnd,
        KeyAct_PageHome,
        KeyAct_PageEnd,
        KeyAct_DocHome,
        KeyAct_DocEnd,
        KeyAct_Backspace,
        KeyAct_Delete,
        KeyAct_Return,
        KeyAct_Copy,
        KeyAct_Paste,
        KeyAct_Cut,
        KeyAct_SelectAll
    };
    enum KeyState
    {
        State_Down,
        State_Up
    };
    struct KeyMapEntry
    {
        KeyAction           Action;
        unsigned            KeyCode;
        unsigned            SpecKeysPressed;
        KeyState            mState;

        KeyMapEntry(KeyAction ka, unsigned kc, UByte specKeys = 0, KeyState ks = State_Down):
        Action(ka), KeyCode(kc), SpecKeysPressed(specKeys), mState(ks) {}
    };
    Array<KeyMapEntry> Map;

    TextKeyMap* InitWindowsKeyMap();
    void AddKeyEntry(const KeyMapEntry&);
};

struct KeyMapEntryComparator
{
    static inline int Compare(const TextKeyMap::KeyMapEntry& p1, const TextKeyMap::KeyMapEntry& p2)
    {
        return (int)p1.KeyCode - (int)p2.KeyCode;
    }
    static inline int Less(const TextKeyMap::KeyMapEntry& p1, const TextKeyMap::KeyMapEntry& p2)
    {
        return Compare(p1, p2) < 0;
    }
};

namespace Key
{
    enum Code
    {
        Backspace = 8, Return = 13, Shift = 16, PageUp = 33, PageDown = 34, End = 35, Home = 36,
        Left = 37, Up = 38, Right = 39, Down = 40, Insert = 45, Delete = 46,
        A = 65, C = 67, V = 86, X = 88
    };
}
namespace KeyModifiers
{
    enum { Key_ShiftPressed = 0x01, Key_CtrlPressed = 0x02 };
}

__forceinline void TextKeyMap::AddKeyEntry(const KeyMapEntry& keyMapEntry)
{
    UPInt i = Alg::LowerBound(Map, keyMapEntry, KeyMapEntryComparator::Less);
    Map.InsertAt(i, keyMapEntry);
}

TextKeyMap* TextKeyMap::InitWindowsKeyMap()
{
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_EnterSelectionMode, Key::Shift));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_LeaveSelectionMode, Key::Shift, 0, State_Up));

    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Up, Key::Up));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Down, Key::Down));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Left, Key::Left));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Right, Key::Right));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_PageUp, Key::PageUp));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_PageDown, Key::PageDown));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_LineHome, Key::Home));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_LineEnd, Key::End));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_PageHome, Key::PageUp, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_PageEnd, Key::PageDown, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_DocHome, Key::Home, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_DocEnd, Key::End, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Backspace, Key::Backspace));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Delete, Key::Delete));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Return, Key::Return));

    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Copy, Key::C, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Copy, Key::Insert, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Paste, Key::V, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Paste, Key::Insert, KeyModifiers::Key_ShiftPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Cut, Key::X, KeyModifiers::Key_CtrlPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_Cut, Key::Delete, KeyModifiers::Key_ShiftPressed));
    AddKeyEntry(TextKeyMap::KeyMapEntry(KeyAct_SelectAll, Key::A, KeyModifiers::Key_CtrlPressed));
    return this;
}

}}
