#pragma once

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/inspectutils.h"
#include "engine/libs/io/cbinarystreaminspectorwrite.h"
#include "engine/libs/io/cmemstream.h"
namespace NRadEngine {
template <class T> class CReadersWriterBuffer {
public:
    T *writeptr;
    T *volatile readptr;
    CMemBlock readbuff;
    CMemStream stream;
    CReadersWriterBuffer();
    ~CReadersWriterBuffer();
    void Initialize(T &, CAllocator &);
    void Shutdown();
    const T *operator->() const;
    const T &operator*() const;
    const T *Instance() const;
    void CommitWrite();
    void CopyBackToReadBuffer();
};
}

namespace NRadEngine {
template <class T> inline CReadersWriterBuffer<T>::CReadersWriterBuffer() : writeptr(0), readptr(0), readbuff(0, CMemoryContext::CurrentPtr()), stream() {}
}

namespace NRadEngine {
template <class T> inline void CReadersWriterBuffer<T>::Initialize(T &instance, CAllocator &allocator)
{
    writeptr = &instance;
    CComputeSizeStream sizestream;
    CBinaryStreamInspectorWrite<1> inspector(sizestream);
    RAD_CHECK_NOBREAK(::NRadEngine::Inspect(inspector, *writeptr, RAD_SYM("*writeptr")));
    readbuff.SetAllocator(allocator);
    readbuff.Resize(sizestream.Size(), 0);
    readptr = writeptr;
    CopyBackToReadBuffer();
}
}

namespace NRadEngine {
template <class T> CReadersWriterBuffer<T>::~CReadersWriterBuffer() {}
}

namespace NRadEngine {
template <class T> inline const T *CReadersWriterBuffer<T>::operator->() const { return readptr; }
}
