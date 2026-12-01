// LOD compressed entries (LodFormats.cpp): compressed-data and compressed-pseudo-image headers + zlib.
#include "FuzzCommon.h"
#include "Library/LodFormats/LodFormats.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    OE_FUZZ_TRY
        Blob decoded = lod::decodeMaybeCompressed(blob);
        oeFuzzConsume(decoded.data(), decoded.size());
    OE_FUZZ_CATCH
    if (lod::detectCompressedData(blob)) {
        OE_FUZZ_TRY
            Blob decoded = lod::decodeCompressedData(blob);
            oeFuzzConsume(decoded.data(), decoded.size());
        OE_FUZZ_CATCH
    }
    if (lod::detectCompressedPseudoImage(blob)) {
        OE_FUZZ_TRY
            Blob decoded = lod::decodeCompressedPseudoImage(blob);
            oeFuzzConsume(decoded.data(), decoded.size());
        OE_FUZZ_CATCH
    }
    return 0;
}
