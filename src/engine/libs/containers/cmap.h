#pragma once
#include "containers/csimplekeytable.h"
#include "containers/ctablext.h"

namespace NRadEngine {

template <class K, class V> class CMap : public CSimpleKeyTable<V, CTable, K> {
public:
    CMap(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>()) : CSimpleKeyTable<V, ::NRadEngine::CTable, K>(p) {}
};

template <class K, class V> class CMapXT : public CSimpleKeyTable<V, CTableXT, K> {
public:
    CMapXT(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>()) : CSimpleKeyTable<V, ::NRadEngine::CTableXT, K>(p) {}
};

template <class K, class V> class CSimpleMap : public CSimpleKeyTable<V, CSimpleTable, K> {
public:
};

}
