#include "io/cserializer.h"
#include "error/errormacros.h"
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "error/cerrmsg.h"
#include "audio/symbols/csoundsymbol.h"
#include "containers/cstring.h"
#include "essentials/csymbol64.h"
#include "numerics/uint24.h"
#include "essentials/cmemorycontext.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include <stdarg.h>
namespace NRadEngine {
#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cserializer.cpp"
}

namespace NRadEngine {
int CSerializer::Serialize(unsigned __int64, char *&v) { return AddErrorImpl(CErrMsg(RAD_SRC, 25, kErrorCode, "can't serialize cpointer \"%p\"", v)); }
int CSerializer::Serialize(CSymbol64 &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 32, kErrorCode, "can't serialize symbol \"%#llx\"", v.value)); }

int CSerializer::Serialize(CSoundSymbol &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 40, kErrorCode, "can't serialize CSoundSymbol \"%#x\"", v.value)); }
int CSerializer::Serialize(__int64 &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 47, kErrorCode, "can't serialize int64 \"%lld\"", v)); }
int CSerializer::Serialize(unsigned __int64 &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 54, kErrorCode, "can't serialize uint64 \"%llu\"", v)); }

int CSerializer::Serialize(int &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 61, kErrorCode, "can't serialize int32 \"%d\"", v)); }

int CSerializer::Serialize(unsigned char &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 103, kErrorCode, "can't serialize uint8 \"%d\"", (int)v)); }
int CSerializer::Serialize(unsigned short &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 89, kErrorCode, "can't serialize uint16 \"%d\"", (int)v)); }
int CSerializer::Serialize(unsigned int &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 68, kErrorCode, "can't serialize uint32 \"%u\"", v)); }
int CSerializer::Serialize(uint24 &v) { unsigned int u = v; return AddErrorImpl(CErrMsg(RAD_SRC, 75, kErrorCode, "can't serialize uint24 \"%u\"", u)); }
int CSerializer::Serialize(short &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 82, kErrorCode, "can't serialize int16 \"%d\"", (int)v)); }
int CSerializer::Serialize(char &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 96, kErrorCode, "can't serialize int8 \"%d\"", (int)v)); }
int CSerializer::Serialize(float &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 110, kErrorCode, "can't serialize real \"%f\"", (double)v)); }
int CSerializer::Serialize(CString &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 117, kErrorCode, "can't serialize CString \"%s\"", v.Ascii())); }
int CSerializer::SerializeFlag(unsigned int &v) { return AddErrorImpl(CErrMsg(RAD_SRC, 124, kErrorCode, "can't serialize flag \"%u\"", v)); }

CSymbol64 CSerializer::kArrayElement = RAD_SYM("ArrayElement");
const CSymbol64 CSerializer::kErrorCode = RAD_SYM("Serialization Error");

}
namespace NRadEngine {
int CSerializer::SerializePad(unsigned __int64) { return 0; }
}

namespace NRadEngine {
int CSerializer::SerializeArraySize(unsigned int &) { return 0; }
}
namespace NRadEngine {
unsigned int CSerializer::PushContext(::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
unsigned int CSerializer::PushContext(unsigned __int64) { return 0; }
}
namespace NRadEngine {
void CSerializer::PopContext() {}
}
namespace NRadEngine {
void CSerializer::NextContext() {}
}
namespace NRadEngine {

unsigned int CSerializer::ContextValid() const { return 1; }
}
namespace NRadEngine {
unsigned __int64 CSerializer::Context() const { return ~0ull; }
}
namespace NRadEngine {
unsigned __int64 CSerializer::BaseObject(unsigned __int64) { return ~0ull; }
}

namespace NRadEngine {
CSymbol64 CSerializer::ObjectType(unsigned __int64) { return kEmptySymbol; }
}
namespace NRadEngine {
CSymbol64 CSerializer::ObjectName(unsigned __int64) { return kEmptySymbol; }
}
namespace NRadEngine {
int CSerializer::Failure(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    CString msg((CMemParmsT<unsigned __int64>()));
    msg.VSPrintF(fmt, args);
    return CErrMsg::CreateAndAddError(RAD_SRC, 240, kErrorCode, "%s", msg.Ascii());
}
}

namespace NRadEngine {
CSerializerEnableBulk::CSerializerEnableBulk(CSerializer &s, unsigned int enable) : serializer(s) {
    bulk = s.BulkSerialize();
    s.SetBulkSerialize(enable);
}
}

namespace NRadEngine {
CSerializerEnableBulk::~CSerializerEnableBulk() { serializer.SetBulkSerialize(bulk); }
}
