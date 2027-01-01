namespace NRadEngine {
const char *kAssetSubTypeNames[] = {"primary", "gpu"};
const char *kAssetSubTypeSuffixes[] = {"", "GPU"};
}

namespace NRadEngine {
enum EAssetSubType : int { ePrimarySubType = 0, eGPUSubType = 1, kNumAssetSubTypes = 2, kMaxNumAssetSubTypes = 3 };
const char *GetAssetSubTypeName(EAssetSubType subtype) {
    if (subtype < kMaxNumAssetSubTypes)
        return kAssetSubTypeNames[subtype];
    else
        return "Unknown";
}
}
