#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/cerrmsg.h"

namespace NRadEngine {
int TranslateWwiseResult(const char *expression, AKRESULT result, const char *filename, unsigned int line) {
    if (result == AK_Success)
        return 0;
    const char *errorstring = "Unknown Wwise error.";
    switch (result) {
        case AK_NotImplemented: errorstring = "This feature is not implemented."; break;
        case AK_Fail: errorstring = "The operation failed."; break;
        case AK_PartialSuccess: errorstring = "The operation succeeded partially."; break;
        case AK_NotCompatible: errorstring = "Incompatible formats."; break;
        case AK_AlreadyConnected: errorstring = "The stream is already connected to another node."; break;
        case AK_NameNotSet: errorstring = "Trying to open a file when its name was not set."; break;
        case AK_InvalidFile: errorstring = "An unexpected value causes the file to be invalid."; break;
        case AK_AudioFileHeaderTooLarge: errorstring = "The file header is too large."; break;
        case AK_MaxReached: errorstring = "The maximum was reached."; break;
        case AK_InputsInUsed: errorstring = "Inputs are currently used."; break;
        case AK_OutputsInUsed: errorstring = "Outputs are currently used."; break;
        case AK_InvalidName: errorstring = "The name is invalid."; break;
        case AK_NameAlreadyInUse: errorstring = "The name is already in use."; break;
        case AK_InvalidID: errorstring = "The ID is invalid."; break;
        case AK_IDNotFound: errorstring = "The ID was not found."; break;
        case AK_InvalidInstanceID: errorstring = "The InstanceID is invalid."; break;
        case AK_NoMoreData: errorstring = "No more data is available from the source."; break;
        case AK_NoSourceAvailable: errorstring = "There is no child (source) associated with the node."; break;
        case AK_StateGroupAlreadyExists: errorstring = "The StateGroup already exists."; break;
        case AK_InvalidStateGroup: errorstring = "The StateGroup is not a valid channel."; break;
        case AK_ChildAlreadyHasAParent: errorstring = "The child already has a parent."; break;
        case AK_InvalidLanguage: errorstring = "The language is invalid (applies to the Low-Level I/O)."; break;
        case AK_CannotAddItseflAsAChild: errorstring = "It is not possible to add itself as its own child."; break;
        case AK_UserNotInList: errorstring = "This user is not there."; break;
        case AK_NoTransitionPoint: errorstring = "Not in use."; break;
        case AK_InvalidParameter: errorstring = "Something is not within bounds."; break;
        case AK_ParameterAdjusted: errorstring = "Something was not within bounds and was relocated to the nearest OK value."; break;
        case AK_IsA3DSound: errorstring = "The sound has 3D parameters."; break;
        case AK_NotA3DSound: errorstring = "The sound does not have 3D parameters."; break;
        case AK_ElementAlreadyInList: errorstring = "The item could not be added because it was already in the list."; break;
        case AK_PathNotFound: errorstring = "This path is not known."; break;
        case AK_PathNoVertices: errorstring = "Stuff in vertices before trying to start it"; break;
        case AK_PathNotRunning: errorstring = "Only a running path can be paused."; break;
        case AK_PathNotPaused: errorstring = "Only a paused path can be resumed."; break;
        case AK_PathNodeAlreadyInList: errorstring = "This path is already there."; break;
        case AK_PathNodeNotInList: errorstring = "This path is not there."; break;
        case AK_VoiceNotFound: errorstring = "Unknown in our voices list"; break;
        case AK_DataNeeded: errorstring = "The consumer needs more."; break;
        case AK_NoDataNeeded: errorstring = "The consumer does not need more."; break;
        case AK_DataReady: errorstring = "The provider has available data."; break;
        case AK_NoDataReady: errorstring = "The provider does not have available data."; break;
        case AK_NoMoreSlotAvailable: errorstring = "Not enough space to load bank."; break;
        case AK_SlotNotFound: errorstring = "Bank error."; break;
        case AK_ProcessingOnly: errorstring = "No need to fetch new data."; break;
        case AK_MemoryLeak: errorstring = "Debug mode only."; break;
        case AK_CorruptedBlockList: errorstring = "The memory manager's block list has been corrupted."; break;
        case AK_InsufficientMemory: errorstring = "Memory error."; break;
        case AK_Cancelled: errorstring = "The requested action was cancelled (not an error)."; break;
        case AK_UnknownBankID: errorstring = "Trying to load a bank using an ID which is not defined."; break;
        case AK_IsProcessing: errorstring = "Asynchronous pipeline component is processing."; break;
        case AK_BankReadError: errorstring = "Error while reading a bank."; break;
        case AK_InvalidSwitchType: errorstring = "Invalid switch type (used with the switch container)"; break;
        case AK_VoiceDone: errorstring = "Internal use only."; break;
        case AK_UnknownEnvironment: errorstring = "This environment is not defined."; break;
        case AK_EnvironmentInUse: errorstring = "This environment is used by an object."; break;
        case AK_UnknownObject: errorstring = "This object is not defined."; break;
        case AK_NoConversionNeeded: errorstring = "Audio data already in target format, no conversion to perform."; break;
        case AK_FormatNotReady: errorstring = "Source format not known yet."; break;
        case AK_WrongBankVersion: errorstring = "The bank version is not compatible with the current bank reader."; break;
        case AK_DataReadyNoProcess: errorstring = "The provider has some data but does not process it (virtual voices)."; break;
        case AK_FileNotFound: errorstring = "File not found."; break;
        case AK_DeviceNotReady: errorstring = "IO device not ready (may be because the tray is open)"; break;
        case AK_CouldNotCreateSecBuffer: errorstring = "The direct sound secondary buffer creation failed."; break;
        case AK_BankAlreadyLoaded: errorstring = "The bank load failed because the bank is already loaded."; break;
        case AK_RenderedFX: errorstring = "The effect on the node is rendered."; break;
        case AK_ProcessNeeded: errorstring = "A routine needs to be executed on some CPU."; break;
        case AK_ProcessDone: errorstring = "The executed routine has finished its execution."; break;
        case AK_MemManagerNotInitialized: errorstring = "The memory manager should have been initialized at this point."; break;
        case AK_StreamMgrNotInitialized: errorstring = "The stream manager should have been initialized at this point."; break;
        case AK_SSEInstructionsNotSupported: errorstring = "The machine does not support SSE instructions (required on PC)."; break;
        case AK_Busy: errorstring = "The system is busy and could not process the request."; break;
        case AK_UnsupportedChannelConfig: errorstring = "Channel configuration is not supported in the current execution context."; break;
        case AK_PluginMediaNotAvailable: errorstring = "Plugin media is not available for effect."; break;
        case AK_MustBeVirtualized: errorstring = "Sound was Not Allowed to play."; break;
        case AK_CommandTooLarge: errorstring = "SDK command is too large to fit in the command queue."; break;
        case AK_RejectedByFilter: errorstring = "A play request was rejected due to the MIDI filter parameters."; break;
    }
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s: %s", expression, errorstring); } while (0);
    return AddErrorImpl(CErrMsg(filename, line, RAD_SYM("Wwise API"), "%s", errorstring));
}
}
