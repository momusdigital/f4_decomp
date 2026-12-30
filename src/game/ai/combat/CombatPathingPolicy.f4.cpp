// Functions of game/ai/combat/CombatPathingPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411ece80  game/ai/combat/CombatPathingPolicy.cpp:216
class BGSSaveGameBuffer
{
public:
    // Appends one byte, growing the buffer when it is full.  src: reasoned name
    void WriteByte(uint8_t a_value)
    {
        const uint32_t newPosition = position + 1;
        if (newPosition > capacity) {
            ExpandBuffer(newPosition);
        }
        buffer[position] = a_value;
        position = newPosition;
    }

    uint64_t unk00;
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;

protected:
    void ExpandBuffer(uint32_t a_size);   // src: PC_PDB_2019 0x140d0a110
};

// The pathing request the policy holds.  src: reasoned name (PC_PDB_2019 has BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest>>)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void IncRef() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
    {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* ptr;
};

// src: RTTI
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void DoWriteNumericID();
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest>& a_request);   // writes a pathing request
};

namespace BSPathingStream
{
    // src: PC_PDB_2019 (BSPathingStream::Trait<T>::Write)
    template <class T>
    struct Trait;

    template <>
    struct Trait<BSTSmartPointer<BSPathingRequest> >
    {
        static bool Write(BSPathingStreamWrite& a_stream, const BSTSmartPointer<BSPathingRequest>& a_value)
        {
            return a_stream.DoWritePathingRequest(a_value);
        }
    };
}

// src: RTTI
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer* a_buffer);   // src: PC_PDB_2019 0x140f3fe10
    virtual ~PathingStreamSaveGame();                               // src: PC_PDB_2019 0x140f3fe30

    BGSSaveGameBuffer* buffer;
};

class CombatPathingSearchPolicyStandard
{
public:
    void SaveGame(BGSSaveGameBuffer* a_buffer) const;

    uint64_t pSearch;
    BSTSmartPointer<BSPathingRequest> object;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 0x1411ece80
void CombatPathingSearchPolicyStandard::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(object);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest> >::Write(stream, sprequest);
    apSaveGameBuffer->WriteByte(bBackwardSearch);
    apSaveGameBuffer->WriteByte(bLargeActor);
    apSaveGameBuffer->WriteByte(bCanWalk);
    apSaveGameBuffer->WriteByte(bCanSwim);
    apSaveGameBuffer->WriteByte(bCanFloat);
}
