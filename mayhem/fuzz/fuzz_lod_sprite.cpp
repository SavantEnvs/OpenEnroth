// LOD sprites: header, per-scanline span table decode, zlib.
#include "FuzzCommon.h"
#include "Library/LodFormats/LodFormats.h"
#include "Library/LodFormats/LodSprite.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    (void) lod::detectSprite(blob);
    OE_FUZZ_TRY
        (void) lod::decodeSpriteSize(blob);
    OE_FUZZ_CATCH
    OE_FUZZ_TRY
        LodSprite sprite = lod::decodeSprite(blob);
        oeFuzzConsume(sprite.image.pixels().data(), sprite.image.pixels().size_bytes());
    OE_FUZZ_CATCH
    return 0;
}
