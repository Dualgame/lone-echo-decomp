#include "io/cserializer.h"
#include "essentials/csymbol.h"
#include "containers/cflags.h"
#include "io/cnullserializer.h"
#include "essentials/cmemory.h"
#include "numerics/uint24.h"

namespace NRadEngine {

CNullSerializer::CNullSerializer(ESerializeMode mode) : CSerializer(mode) {}

int CNullSerializer::Serialize(unsigned __int64, char *&) { return 0; }
int CNullSerializer::Serialize(CSymbol64 &) { return 0; }
int CNullSerializer::Serialize(CSoundSymbol &) { return 0; }
int CNullSerializer::Serialize(__int64 &) { return 0; }
int CNullSerializer::Serialize(unsigned __int64 &) { return 0; }
int CNullSerializer::Serialize(int &) { return 0; }
int CNullSerializer::Serialize(unsigned int &) { return 0; }
int CNullSerializer::Serialize(uint24 &) { return 0; }
int CNullSerializer::Serialize(short &) { return 0; }
int CNullSerializer::Serialize(unsigned short &) { return 0; }
int CNullSerializer::Serialize(char &) { return 0; }
int CNullSerializer::Serialize(unsigned char &) { return 0; }
int CNullSerializer::Serialize(float &) { return 0; }
int CNullSerializer::Serialize(CString &) { return 0; }
int CNullSerializer::SerializePad(unsigned __int64) { return 0; }
int CNullSerializer::SerializeArraySize(unsigned int &) { return 0; }

}
