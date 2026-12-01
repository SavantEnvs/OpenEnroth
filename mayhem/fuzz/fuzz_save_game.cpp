// MM7 save games (.mm7, shared between players): the LOD container, then header/party/clock/overlay/npc
// tables, map deltas and Lloyd's beacon images — what SaveLoad.cpp's loadGame() deserializes from disk.
#include "FuzzCommon.h"
#include "Engine/Snapshots/CompositeSnapshots.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    OE_FUZZ_TRY
        SaveGameLite_MM7 lite;
        deserialize(blob, &lite);
        oeFuzzConsume(lite.thumbnail.data(), lite.thumbnail.size());
    OE_FUZZ_CATCH
    OE_FUZZ_TRY
        SaveGame_MM7 save;
        deserialize(blob, &save);
        for (const auto &[name, delta] : save.mapDeltas)
            oeFuzzConsume(delta.data(), delta.size());
    OE_FUZZ_CATCH
    return 0;
}
