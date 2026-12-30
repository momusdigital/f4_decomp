// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141cf0400  bsmain/BSTextureArray.cpp:1092
// Takes the textures whose mappings are waiting for an update out of the pending list (under its lock) and
// updates the mapping of each one.

// The out-of-line destructor of the array base (see BSTArray.h).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Copies the entries of an array with another allocator.
    template <class U, class OtherAllocator>
    BSTArray(const BSTArray<U, OtherAllocator>& other);

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* begin()
    {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        T* result = 0;
        if (size) {
            result = static_cast<T*>(this->data) + size;
        }
        return result;
    }

    void clear()
    {
        if (this->data) {
            size = 0;
        }
    }
};

namespace BSTextureArray {
    // src: PC_PDB_2019 (class name)
    class MasterTexture {
    public:
        // Stand-ins for the virtual functions before UpdateMapping; not identified yet.
        virtual void Unk00();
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
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();


        // src: PC_PDB_2019 0x141cf0030
        virtual void UpdateMapping();
    };

    // src: PC_PDB_2019 (class name)
    class MasterTextureDB {
    public:
        void UpdateMappings();

        uint64_t unk000;
        uint64_t unk008;
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;

        BSTArray<MasterTexture*, BSTArrayHeapAllocator> pendingMappings;  // src: reasoned name
        BSSpinLock pendingMappingsLock;                                     // src: reasoned name
    };

    // src: PC_PDB_2019 0x141cf0400
    void MasterTextureDB::UpdateMappings()
    {
        pendingMappingsLock.Lock();
        BSTArray<MasterTexture*, BSScrapArrayAllocator> processMappingsA(pendingMappings);
        pendingMappings.clear();
        pendingMappingsLock.Unlock();

        MasterTexture** it = processMappingsA.begin();
        MasterTexture** last = processMappingsA.end();
        for (; it != last; ++it) {
            (*it)->UpdateMapping();
        }
    }
}
