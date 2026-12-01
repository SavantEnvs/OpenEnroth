// PCX decoder (Pcx.cpp): header + RLE scanlines; used for save screenshots and UI images.
#include "FuzzCommon.h"
#include "Library/Image/Pcx.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    (void) pcx::detect(blob);
    OE_FUZZ_TRY
        (void) pcx::decodeSize(blob);
    OE_FUZZ_CATCH
    OE_FUZZ_TRY
        RgbaImage image = pcx::decode(blob);
        oeFuzzConsume(image.pixels().data(), image.pixels().size_bytes());
    OE_FUZZ_CATCH
    return 0;
}
