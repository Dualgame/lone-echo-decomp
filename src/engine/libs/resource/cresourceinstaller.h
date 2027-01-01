#pragma once

#include "presence/cfactoryinstaller.h"
namespace NRadEngine {
template <class T0> class CResourceInstaller : public CFactoryInstaller<T0, CFactory> {
public:
    CResourceInstaller();
    virtual ~CResourceInstaller();
};
}

#include "io/cfiletypes.h"
namespace NRadEngine {
template <class T0> CResourceInstaller<T0>::CResourceInstaller() { T0::RegisterResourceType(); }
template <class T0> CResourceInstaller<T0>::~CResourceInstaller() { CGlobal<CFileTypes>::Instance()->UnregisterType(T0::Identity_()); }
}
