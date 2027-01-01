#include "engine/libs/gs/cgtextureresource.h"
#include <d3d11.h>
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgs_win_xb1.h"
#include "engine/libs/threading/cspinlock.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "externals/directxtex_february_2016/ddstextureloader/ddstextureloader.h"
namespace NRadEngine {
extern CGSContext gContext;
extern const unsigned __int64 kMaxTextureSizeWin;
static __declspec(align(64)) CSpinLock creationlock;
int CreateDeviceResource(SDeviceTextureReplaceDesc *desc)
{
    CSpinLocker l_(creationlock, 0, 1);
    unsigned int maxtexturesize = 0;
    if (CMath::IsPowerOf2(desc->width) && CMath::IsPowerOf2(desc->height) && !desc->volumetexture)
        maxtexturesize = (unsigned int)kMaxTextureSizeWin;
    ID3D11Resource *resource = 0;
    HRESULT hr = DirectX::CreateDDSTextureFromMemory(gContext.device, 0, (const uint8_t *)desc->gpuaddr, desc->memsize, &resource, 0, maxtexturesize, 0);
    if (FAILED(hr))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgtextureresource_win7.cpp", 52, RAD_SYM("RAD:CODE ERROR"),
            "Error creating a D3D texture from memory for resource '%s' (0x%X)", desc->name.String(), hr);
    D3D11_SHADER_RESOURCE_VIEW_DESC *srvdesc = 0;
    D3D11_SHADER_RESOURCE_VIEW_DESC arraydesc;
    if (desc->createasarray) {
        arraydesc.Format = (DXGI_FORMAT)desc->hdr.hdr10.dxgiformat;
        arraydesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        arraydesc.Texture2DArray.MostDetailedMip = 0;
        arraydesc.Texture2DArray.MipLevels = desc->mipcount;
        arraydesc.Texture2DArray.FirstArraySlice = 0;
        arraydesc.Texture2DArray.ArraySize = desc->hdr.hdr10.arraysize;
        srvdesc = &arraydesc;
    }
    ID3D11ShaderResourceView *srv = 0;
    gContext.device->CreateShaderResourceView(resource, srvdesc, &srv);
    resource->Release();
    desc->native.texture.data = srv;
    return 0;
}
}
