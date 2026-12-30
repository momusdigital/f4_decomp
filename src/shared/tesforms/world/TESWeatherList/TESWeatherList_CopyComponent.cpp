#include "f4_common.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "types/TESWeather.h"
// src: PC_PDB_2019 0x14048f420


inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class TESFile;
class TESGlobal;


struct WeatherEntry
{
    WeatherEntry() : pWeather(0), uiChance(0), pChanceVar(0) {}
    WeatherEntry(const WeatherEntry& other) { *this = other; }

    unsigned int GetChance() const;

    TESWeather* pWeather;
    unsigned int uiChance;
    TESGlobal* pChanceVar;
};

template <>
class BSSimpleList<WeatherEntry*>
{
public:
    BSSimpleList() : m_item(0), m_pkNext(0) {}
    BSSimpleList(WeatherEntry* const& item) : m_item(item), m_pkNext(0) {}
    BSSimpleList(const BSSimpleList& other);
    ~BSSimpleList();

    void SetItem(WeatherEntry* const& item) { if (reinterpret_cast<uintptr_t>(item)) m_item = item; }
    WeatherEntry* const& GetItem() const { return m_item; }
    void SetNext(BSSimpleList* pNext);
    BSSimpleList* GetNext() const { return m_pkNext; }
    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void AddTail(WeatherEntry* const& item, BSSimpleList* (*apAllocateFn)(WeatherEntry*, void*), void* apArg)
    {
        if (item)
        {
            BSSimpleList* last = this;
            while (last->m_pkNext)
                last = last->m_pkNext;
            if (last->m_item)
                last->m_pkNext = new BSSimpleList(item);
            else
                last->m_item = item;
        }
    }

    void AddHead(WeatherEntry* const& item, BSSimpleList* (*apAllocateFn)(WeatherEntry*, void*), void* apArg);
    void Remove(WeatherEntry* const& item, void (*)(BSSimpleList*, void*), void*);
    void RemoveHead(void (*)(BSSimpleList*, void*), void*);
    void RemoveAll(void (*apDeallocateFn)(BSSimpleList*, void*), void* apArg);
    unsigned int ItemsInList() const;
    void Sort(int (*apCompareFn)(WeatherEntry*, WeatherEntry*));
    void BubbleSort(int (*apCompareFn)(WeatherEntry*, WeatherEntry*));
    void ShellSort(WeatherEntry** apArray, int (*apCompareFn)(WeatherEntry*, WeatherEntry*), int aiCount);
    void QuickSort(WeatherEntry**, int, int);
    int Partition(WeatherEntry**, int, int);
    void Insert(WeatherEntry*, int (*)(WeatherEntry*, WeatherEntry*), BSSimpleList* (*)(WeatherEntry*, void*), void*);
    void Traverse(bool (*)(WeatherEntry*, unsigned int), unsigned int);
    BSSimpleList& operator=(const BSSimpleList&);

    WeatherEntry* m_item;
    BSSimpleList* m_pkNext;
};


class TESWeatherList : public BSSimpleList<WeatherEntry*>
{
public:
    TESWeatherList();
    ~TESWeatherList();

    void CopyComponent(const TESWeatherList* apCopyWL, bool abAppend);
    void FlushList();
    TESWeather* GetRandomWeather();
    TESWeather* GetWeatherOfType(unsigned int auiFlagNum) const;
    bool UsesWeather(TESWeather* apWeather) const;
    static bool IsWeatherListChunk(CHUNK_ID);
    static void LoadWeatherListChunk(TESWeatherList* apWeatherList, TESFile* apFile, TESForm* pForm);
    static int SortCompare(WeatherEntry* p1, WeatherEntry* p2);
};


void TESWeatherList::CopyComponent(const TESWeatherList* apCopyWL, bool abAppend)
{
    if (apCopyWL)
    {
        if (!abAppend)
            FlushList();

        if (!apCopyWL->IsEmpty())
        {
            const BSSimpleList<WeatherEntry*>* pNode = apCopyWL;
            do
            {
                WeatherEntry* pEntry = static_cast<WeatherEntry*>(memcpy(new WeatherEntry, pNode->GetItem(), sizeof(*pEntry)));
                AddTail(pEntry, 0, 0);
                pNode = pNode->GetNext();
            } while (pNode);
        }
    }
}
