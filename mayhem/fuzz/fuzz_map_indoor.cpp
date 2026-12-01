// Indoor maps (.blv entries of games.lod): decompression, then the IndoorLocation_MM7 deserializer
// (faces, vertices, BSP nodes, sectors, lights, decorations, spawn points) — as IndoorLocation::Load does.
#include "FuzzCommon.h"
#include "Engine/Snapshots/CompositeSnapshots.h"
#include "Library/Binary/BlobSerialization.h"
#include "Library/LodFormats/LodFormats.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    OE_FUZZ_TRY
        IndoorLocation_MM7 location;
        deserialize(lod::decodeMaybeCompressed(blob), &location);
    OE_FUZZ_CATCH
    return 0;
}
