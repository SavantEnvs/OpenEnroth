// PNG decoder wrapper (Png.cpp): libpng setup, transforms, error handling.
#include "FuzzCommon.h"
#include "Library/Image/Png.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    (void) png::detect(blob);
    OE_FUZZ_TRY
        (void) png::decodeSize(blob);
    OE_FUZZ_CATCH
    OE_FUZZ_TRY
        RgbaImage image = png::decode(blob);
        oeFuzzConsume(image.pixels().data(), image.pixels().size_bytes());
    OE_FUZZ_CATCH
    return 0;
}
