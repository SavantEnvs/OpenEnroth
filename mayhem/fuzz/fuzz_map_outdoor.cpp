// Outdoor maps (.odm entries of games.lod): decompression, then the OutdoorLocation_MM7 deserializer
// (terrain height/tile maps, BSP models, decorations, spawn points) — as OutdoorLocation::Load does.
#include "FuzzCommon.h"
#include "Engine/Snapshots/CompositeSnapshots.h"
#include "Library/Binary/BlobSerialization.h"
#include "Library/LodFormats/LodFormats.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    OE_FUZZ_TRY
        OutdoorLocation_MM7 location;
        deserialize(lod::decodeMaybeCompressed(blob), &location);
    OE_FUZZ_CATCH
    return 0;
}
