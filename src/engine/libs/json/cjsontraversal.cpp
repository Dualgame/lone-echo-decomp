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
#include "engine/libs/containers/cstring.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/clinearallocator.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "threading/cfiber.h"
#include "containers/cfixedstring.h"
#include "json/json.h"
#include "json/cjsontraversal.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
namespace NRadEngine {

}
namespace NRadEngine {
void CJsonTraversal::ProcessBoolean(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) != CJson::eBoolean)
        output->Clear(outpath);
    output->SetBoolean(outpath, input->Boolean(inpath));
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CJsonTraversal::ProcessInt(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) != CJson::eInt)
        output->Clear(outpath);
    output->SetInt(outpath, input->Int(inpath));
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CJsonTraversal::ProcessReal(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) != CJson::eReal)
        output->Clear(outpath);
    output->SetReal(outpath, input->Real(inpath));
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CJsonTraversal::ProcessString(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) != CJson::eString)
        output->Clear(outpath);
    output->SetString(outpath, input->TString(inpath));
}
}
namespace NRadEngine {

void CJsonTraversal::ProcessNull(const char * , const char * ) {}

}
namespace NRadEngine {
void CJsonTraversal::ProcessArray(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) != CJson::eArray)
        output->Clear(outpath);
    const unsigned __int64 count = input->Count(inpath);
    for (unsigned __int64 i = 0; i < count; ++i)
        Process(MakeTStrPrintF<512>("%s[%llu]", outpath, i), MakeTStrPrintF<512>("%s[%llu]", inpath, i));
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CJsonTraversal::ProcessObject(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) != CJson::eObject)
        output->Clear(outpath);
    for (void *iter = input->Next(inpath); iter; iter = input->Next(inpath, iter)) {
        const char *name = input->NameAt(iter);
        Process(MakeTStrPrintF<512>("%s|%s", outpath, name), MakeTStrPrintF<512>("%s|%s", inpath, name));
    }
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CJsonTraversal::Process(const char *outpath, const char *inpath) {
    inpath = inpath[0] == '|' ? inpath + 1 : inpath;
    outpath = outpath[0] == '|' ? outpath + 1 : outpath;
    switch (input->TypeOf(inpath)) {
    case CJson::eNull:
        ProcessNull(outpath, inpath);
        break;
    case CJson::eBoolean:
        ProcessBoolean(outpath, inpath);
        break;
    case CJson::eInt:
        ProcessInt(outpath, inpath);
        break;
    case CJson::eReal:
        ProcessReal(outpath, inpath);
        break;
    case CJson::eString:
        ProcessString(outpath, inpath);
        break;
    case CJson::eArray:
        ProcessArray(outpath, inpath);
        break;
    case CJson::eObject:
        ProcessObject(outpath, inpath);
        break;
    }
    if (suspend)
        CFiber::Suspend(0);
}
}
namespace NRadEngine {

void CJsonTraversal::Traverse(CJson &output_, const CJson &input_, const char *outpath, const char *inpath) {
    input = &input_;
    output = &output_;
    Process(outpath, inpath);
}
void CJsonTraversal::Traverse(CJson &inout, const char *outpath, const char *inpath) { Traverse(inout, inout, outpath, inpath); }
void CJsonTraversal::Traverse(CJson &output_, const CJson &input_, const char *inoutpath) {
    Traverse(output_, input_, inoutpath, inoutpath);
}
void CJsonTraversal::Traverse(CJson &inout, const char *inoutpath) { Traverse(inout, inout, inoutpath, inoutpath); }

}

namespace NRadEngine {
template <class T> struct SAccess;
template <> struct SAccess<float> {
    static float Read(const CJson *json, const char *path, float def) { return json->Real(path, def); }
    static void Write(CJson *json, const char *path, float v) { json->SetReal(path, v); }
};
template <> struct SAccess<__int64> {
    static __int64 Read(const CJson *json, const char *path, __int64 ) { return json->Int(path); }
    static void Write(CJson *json, const char *path, __int64 v) { json->SetInt(path, v); }
};
template <class T> void CJsonAccumulator::Accumulate(const char *outpath, const char *inpath) {
    const unsigned int minimize = CSysString::EndsWith(inpath, "_min", 1);
    const unsigned int maximize = CSysString::EndsWith(inpath, "_max", 1);
    const unsigned int averaged = CSysString::EndsWith(inpath, "_avg", 1);
    const unsigned int iscount = CSysString::EndsWith(inpath, "_cnt", 1);
    const unsigned int replace = CSysString::EndsWith(inpath, "_rep", 1);
    if (iscount)
        return;
    CFixedStringT<64> incountstr;
    CFixedStringT<64> outcountstr;
    if (averaged) {
        incountstr = inpath;
        outcountstr = outpath;
        CMemory::Copy(incountstr.data + incountstr.Length() - 3, "cnt", 3);
        CMemory::Copy(outcountstr.data + outcountstr.Length() - 3, "cnt", 3);
    }
    const unsigned int exists = output->TypeOf(outpath) != CJson::eNull;
    const T in = SAccess<T>::Read(input, inpath, 0);
    T out = SAccess<T>::Read(output, outpath, 0);
    if (exists) {
        if (replace)
            out = in;
        else if (minimize)
            out = CMath::Min(out, in);
        else if (maximize)
            out = CMath::Max(out, in);
        else if (averaged) {
            T incount = SAccess<T>::Read(input, incountstr.data, 0);
            T outcount = SAccess<T>::Read(output, outcountstr.data, 0);
            out = out * outcount + in * incount;
            outcount += incount;
            out /= outcount;
            SAccess<T>::Write(output, outcountstr.data, outcount);
        } else
            out += in;
    } else {
        out = in;
        if (averaged) {
            const T incount = SAccess<T>::Read(input, incountstr.data, 1);
            SAccess<T>::Write(output, outcountstr.data, incount);
        }
    }
    SAccess<T>::Write(output, outpath, out);
}

void CJsonAccumulator::ProcessInt(const char *outpath, const char *inpath) { Accumulate<__int64>(outpath, inpath); }
void CJsonAccumulator::ProcessReal(const char *outpath, const char *inpath) { Accumulate<float>(outpath, inpath); }

void CJsonAccumulator::ProcessBoolean(const char *outpath, const char *inpath) {
    const unsigned int all = CSysString::EndsWith(inpath, "_all", 1);
    const unsigned int exists = output->TypeOf(outpath) != CJson::eNull;
    const unsigned int in = input->Boolean(inpath);
    if (exists) {
        const unsigned int out = output->Boolean(outpath);
        output->SetBoolean(outpath, all ? (in && out) : (in || out));
    } else
        output->SetBoolean(outpath, in);
}

void CJsonAccumulator::ProcessString(const char *outpath, const char *inpath) {
    if (output->TypeOf(outpath) == CJson::eNull)
        output->SetString(outpath, input->TString(inpath));
    else
        output->SetString(outpath, MakeTStrPrintF<512>("%s, %s", output->TString(outpath), input->TString(inpath)));
}
}
