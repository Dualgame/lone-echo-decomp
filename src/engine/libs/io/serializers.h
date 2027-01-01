#pragma once
#include "essentials/cstream.h"

namespace NRadEngine {

class CStream;

template <class T> __forceinline int AttachToStream(CStream &s, T &item, unsigned __int64) { return item.AttachToStream(s); }

template <class K, class V> class CMap;
template <class T> inline int WriteToStream(CStream &stream, const T &item, unsigned __int64 = 0) { return stream.Write(sizeof(T), (const char *)&item); }
template <class K, class V> inline int WriteToStream(CStream &stream, const CMap<K, V> &item, unsigned __int64 = 0) { return item.WriteToStream(stream); }

}

#include "engine/libs/essentials/cstream.h"
namespace NRadEngine {
template <class T> inline int ReadFromStream(CStream &stream, T &item, unsigned __int64) { return stream.Read(sizeof(T), (char *)&item, 1); }
}

#include "engine/libs/containers/cmap.h"
namespace NRadEngine {
template <class K, class V> inline int ReadFromStream(CStream &stream, CMap<K, V> &item, unsigned __int64) { return item.ReadFromStream(stream); }
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
template <> inline int AttachToStream<unsigned int>(CStream &s, unsigned int &item, unsigned __int64) { return s.Read(sizeof(item), (char *)&item, 1); }
template <> inline int AttachToStream<CSymbol64>(CStream &s, CSymbol64 &item, unsigned __int64) { return s.Read(sizeof(item), (char *)&item, 1); }
}
