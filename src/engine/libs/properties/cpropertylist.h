#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SProperty; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CRemapTable; }
namespace NRadEngine { class CPropertyList; }
namespace NRadEngine { class CPropertyPath; }
namespace NRadEngine { template <__int64 N0> class CBinaryStreamInspector; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine { struct mmhash128; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CPropertyList {
public:
    enum EContainedDataType : int { eTypeless = 0, eInteger = 1, eReal = 2, eString = 3, eReference = 4, eForce32Bits = -1 };
    enum EDeriveInstruction : int { eDeriveNormally = 0, eSkipItem = 1, eSkipBranch = 2 };
    ::NRadEngine::CTable<::NRadEngine::SProperty> table;
    ::NRadEngine::CStringTable strings;
    unsigned int firstroot;
    unsigned int _pad;
private:
    unsigned int IsDeleted(unsigned __int64) const;
    unsigned int IsMetadataRoot(unsigned __int64) const;
    unsigned int IsSkipped(unsigned __int64) const;
    unsigned __int64 GetTypedProperty(unsigned __int64) const;
    unsigned int IsValue(unsigned __int64, __int64) const;
    unsigned int IsValue(unsigned __int64, double) const;
    unsigned int IsValue(unsigned __int64, const char *) const;
    unsigned int IsValue(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::CPropertyList::EContainedDataType GetPresentingDataType(unsigned __int64) const;
    void ValidateIndexAssert(unsigned __int64) const;
    int ValidateIndexError(unsigned __int64) const;
    unsigned int ValidateIndexFlag(unsigned __int64) const;
    int AddDerivedPropertyR(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64 *, ::NRadEngine::CRemapTable &, ::NRadEngine::CPropertyList::EDeriveInstruction (*)(const ::NRadEngine::CPropertyList &, unsigned __int64));
    int DerivedFixupR(unsigned __int64, const ::NRadEngine::CRemapTable &);
    int CopyItemR(unsigned __int64, unsigned __int64, ::NRadEngine::CMap<unsigned int,unsigned int> &, unsigned __int64 *);
    int ChangeBaseItemR(unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CPropertyPath, ::NRadEngine::CRemapTable &, ::NRadEngine::CPropertyList::EDeriveInstruction (*)(const ::NRadEngine::CPropertyList &, unsigned __int64));
    int WritePropertyData(::NRadEngine::CBinaryStreamInspector<1> &, unsigned __int64) const;
public:
    CPropertyList();
    void RemoveAll();
    void Swap(::NRadEngine::CPropertyList &);
    unsigned __int64 GetPropertyIndex(::NRadEngine::CSymbol64, unsigned __int64) const;
    int AddInteger(::NRadEngine::CSymbol64, __int64, unsigned __int64, unsigned __int64 *);
    int AddReal(::NRadEngine::CSymbol64, double, unsigned __int64, unsigned __int64 *);
    int AddString(::NRadEngine::CSymbol64, const char *, unsigned __int64, unsigned __int64 *);
    int AddReference(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64 *);
    int AddProperty(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64 *);
    int AddDerivedProperty(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64 *, ::NRadEngine::CPropertyList::EDeriveInstruction (*)(const ::NRadEngine::CPropertyList &, unsigned __int64));
    int RederiveProperty(unsigned __int64, unsigned __int64, ::NRadEngine::CPropertyList::EDeriveInstruction (*)(const ::NRadEngine::CPropertyList &, unsigned __int64));
    void DeleteProperty(unsigned __int64);
    int DeleteProperty(::NRadEngine::CSymbol64, unsigned __int64);
    void ResetProperty(unsigned __int64);
    int ResetProperty(::NRadEngine::CSymbol64, unsigned __int64);
    int SetFlag(unsigned __int64, unsigned int);
    int SetFlag(::NRadEngine::CSymbol64, unsigned int, unsigned __int64);
    int SetInteger(unsigned __int64, __int64);
    int SetInteger(::NRadEngine::CSymbol64, __int64, unsigned __int64);
    int SetReal(unsigned __int64, double);
    int SetReal(::NRadEngine::CSymbol64, double, unsigned __int64);
    int SetString(unsigned __int64, const char *);
    int SetString(::NRadEngine::CSymbol64, const char *, unsigned __int64);
    int SetSymbol(unsigned __int64, ::NRadEngine::CSymbol64);
    int SetSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    int SetSoundSymbol(unsigned __int64, ::NRadEngine::CSoundSymbol);
    int SetSoundSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSoundSymbol, unsigned __int64);
    int SetReference(unsigned __int64, unsigned __int64);
    int SetReference(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64);
    int SetName(unsigned __int64, ::NRadEngine::CSymbol64);
    int DuplicateValue(unsigned __int64, unsigned __int64);
    int MoveItemBefore(unsigned __int64, unsigned __int64);
    int MoveItemBefore(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    int RelocateItem(unsigned __int64, unsigned __int64, unsigned __int64);
    int RelocateItem(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, ::NRadEngine::CSymbol64);
    int CopyItem(unsigned __int64, unsigned __int64, unsigned __int64 *);
    int CopyItem(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64 *);
    int TransferHierarchy(unsigned __int64, unsigned __int64);
    int ChangeBaseItem(unsigned __int64, unsigned __int64);
    int ChangeBaseItem(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64);
    ::NRadEngine::CSymbol64 GetName(unsigned __int64) const;
    unsigned __int64 GetArrayIndexOf(unsigned __int64) const;
    unsigned __int64 GetArrayItem(unsigned __int64, unsigned __int64) const;
    unsigned __int64 GetBaseObject(unsigned __int64) const;
    unsigned __int64 GetBaseObject(::NRadEngine::CSymbol64, unsigned __int64) const;
    ::NRadEngine::CPropertyList::EContainedDataType GetContainedDataType(unsigned __int64) const;
    ::NRadEngine::CPropertyList::EContainedDataType GetContainedDataType(::NRadEngine::CSymbol64, unsigned __int64) const;
    unsigned int IsModified(unsigned __int64) const;
    unsigned int IsDerivedFrom(unsigned __int64, ::NRadEngine::CSymbol64) const;
    unsigned int IsDerivedFrom(unsigned __int64, unsigned __int64) const;
    unsigned int IsInteger(unsigned __int64) const;
    unsigned int IsReal(unsigned __int64) const;
    unsigned int IsString(unsigned __int64) const;
    unsigned int IsReference(unsigned __int64) const;
    unsigned int IsEmpty(unsigned __int64) const;
    int GetFlag(unsigned __int64, unsigned int &) const;
    int GetFlag(::NRadEngine::CSymbol64, unsigned int &, unsigned __int64) const;
    int GetInteger(unsigned __int64, __int64 &) const;
    int GetInteger(::NRadEngine::CSymbol64, __int64 &, unsigned __int64) const;
    int GetReal(unsigned __int64, float &) const;
    int GetReal(unsigned __int64, double &) const;
    int GetReal(::NRadEngine::CSymbol64, float &, unsigned __int64) const;
    int GetReal(::NRadEngine::CSymbol64, double &, unsigned __int64) const;
    int GetString(unsigned __int64, const char * &) const;
    int GetString(unsigned __int64, ::NRadEngine::CString &) const;
    int GetString(::NRadEngine::CSymbol64, const char * &, unsigned __int64) const;
    int GetString(::NRadEngine::CSymbol64, ::NRadEngine::CString &, unsigned __int64) const;
    int GetSymbol(unsigned __int64, ::NRadEngine::CSymbol64 &) const;
    int GetSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    int GetSoundSymbol(unsigned __int64, ::NRadEngine::CSoundSymbol &) const;
    int GetSoundSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSoundSymbol &, unsigned __int64) const;
    int GetReference(unsigned __int64, unsigned __int64 &) const;
    int GetReference(::NRadEngine::CSymbol64, unsigned __int64 &, unsigned __int64) const;
    unsigned __int64 GetDerivedFrom(unsigned __int64) const;
    unsigned __int64 GetFirstChild(unsigned __int64) const;
    unsigned __int64 GetSibling(unsigned __int64) const;
    unsigned __int64 GetParent(unsigned __int64) const;
    unsigned int IsAncestor(unsigned __int64, unsigned __int64) const;
    unsigned __int64 GetNumChildren(unsigned __int64) const;
    unsigned __int64 GetNumProperties() const;
    void GetFullPathString(unsigned __int64, ::NRadEngine::CString &) const;
    int AddMetadata(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64 *);
    unsigned int HasMetadata(::NRadEngine::CSymbol64, unsigned __int64) const;
    unsigned __int64 GetMetadataIndex(::NRadEngine::CSymbol64, unsigned __int64) const;
    unsigned int IsMetadata(unsigned __int64) const;
    int ComputeHash(::NRadEngine::mmhash128 &, unsigned __int64, unsigned __int64) const;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPropertyList) == 184, "sizeof NRadEngine::CPropertyList");
static_assert(offsetof(::NRadEngine::CPropertyList, table) == 0, "offsetof NRadEngine::CPropertyList::table");
static_assert(offsetof(::NRadEngine::CPropertyList, strings) == 56, "offsetof NRadEngine::CPropertyList::strings");
static_assert(offsetof(::NRadEngine::CPropertyList, firstroot) == 176, "offsetof NRadEngine::CPropertyList::firstroot");
static_assert(offsetof(::NRadEngine::CPropertyList, _pad) == 180, "offsetof NRadEngine::CPropertyList::_pad");
namespace NRadEngine {
struct SProperty {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int derivedfrom;
    unsigned int datatype;
    union {
        __int64 integervalue;
        double realvalue;
        unsigned __int64 stringindex;
        unsigned int referenceindex;
    };
    unsigned int parent;
    unsigned int firstchild;
    unsigned int sibling;
    ::NRadEngine::SPad<4> padding;
    SProperty(::NRadEngine::CSymbol64, unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SProperty) == 40, "sizeof NRadEngine::SProperty");
static_assert(offsetof(::NRadEngine::SProperty, name) == 0, "offsetof NRadEngine::SProperty::name");
static_assert(offsetof(::NRadEngine::SProperty, derivedfrom) == 8, "offsetof NRadEngine::SProperty::derivedfrom");
static_assert(offsetof(::NRadEngine::SProperty, datatype) == 12, "offsetof NRadEngine::SProperty::datatype");
static_assert(offsetof(::NRadEngine::SProperty, integervalue) == 16, "offsetof NRadEngine::SProperty::integervalue");
static_assert(offsetof(::NRadEngine::SProperty, realvalue) == 16, "offsetof NRadEngine::SProperty::realvalue");
static_assert(offsetof(::NRadEngine::SProperty, stringindex) == 16, "offsetof NRadEngine::SProperty::stringindex");
static_assert(offsetof(::NRadEngine::SProperty, referenceindex) == 16, "offsetof NRadEngine::SProperty::referenceindex");
static_assert(offsetof(::NRadEngine::SProperty, parent) == 24, "offsetof NRadEngine::SProperty::parent");
static_assert(offsetof(::NRadEngine::SProperty, firstchild) == 28, "offsetof NRadEngine::SProperty::firstchild");
static_assert(offsetof(::NRadEngine::SProperty, sibling) == 32, "offsetof NRadEngine::SProperty::sibling");
static_assert(offsetof(::NRadEngine::SProperty, padding) == 36, "offsetof NRadEngine::SProperty::padding");

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kArrayProperty = RAD_SYM("ArrayElement");
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPropertyList::CPropertyList() : firstroot(0xffffffff), _pad(0) {}

inline unsigned __int64 NRadEngine::CPropertyList::GetNumProperties() const { return table.Used(); }
