// LOD bitmap images and palettes: header, mip/pixel data, palette, zlib path, then palette application.
#include "FuzzCommon.h"
#include "Library/Image/ImageFunctions.h"
#include "Library/LodFormats/LodFormats.h"
#include "Library/LodFormats/LodImage.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    bool isPalette = false;
    (void) lod::detectImage(blob, &isPalette);
    OE_FUZZ_TRY
        (void) lod::decodeImageSize(blob);
    OE_FUZZ_CATCH
    OE_FUZZ_TRY
        LodImage image = lod::decodeImage(blob);
        RgbaImage rgba = makeRgbaImage(image.image, image.palette);
        oeFuzzConsume(rgba.pixels().data(), rgba.pixels().size_bytes());
    OE_FUZZ_CATCH
    OE_FUZZ_TRY
        Palette palette = lod::decodePalette(blob);
        oeFuzzConsume(&palette, sizeof(palette));
    OE_FUZZ_CATCH
    return 0;
}
