// The LodTool `convert`/`magic` path (src/Bin/LodTool/LodTool.cpp): magic() format detection over every
// format, lod::decodeMaybeCompressed, then the per-format decode convertToPng dispatches to, and png::encode.
// LodTool.cpp has a main(), so its static convertToPng can't be linked; this mirrors its switch (without the
// palettes-LOD side file, which is a second input).
#include "FuzzCommon.h"
#include "Library/Image/ImageFunctions.h"
#include "Library/Image/Pcx.h"
#include "Library/Image/Png.h"
#include "Library/LodFormats/LodFont.h"
#include "Library/LodFormats/LodFormats.h"
#include "Library/LodFormats/LodImage.h"
#include "Library/LodFormats/LodSprite.h"
#include "Library/Magic/Magic.h"
#include "Library/Magic/MagicEnumFunctions.h"

static Blob convertToPng(const Blob &data) {
    switch (magic(data)) {
    case MAGIC_PNG:
        return png::encode(png::decode(data));
    case MAGIC_PCX:
        return png::encode(pcx::decode(data));
    case MAGIC_LOD_IMAGE: {
        LodImage lodImage = lod::decodeImage(data);
        return png::encode(makeRgbaImage(lodImage.image, lodImage.palette));
    }
    case MAGIC_LOD_PALETTE: {
        LodImage lodImage = lod::decodeImage(data);
        RgbaImage palImage = RgbaImage::uninitialized(256, 1);
        for (size_t i = 0; i < 256; i++)
            palImage[0][i] = lodImage.palette.colors[i];
        return png::encode(palImage);
    }
    case MAGIC_LOD_SPRITE:
        return png::encode(lod::decodeSprite(data).image);
    case MAGIC_LOD_FONT: {
        LodFont font = lod::decodeFont(data);
        volatile unsigned sink = 0;
        for (int c = 0; c < 255; c++) {
            GrayscaleImageView glyph = font.image(c);
            for (int y = 0; y < glyph.height(); y++)
                for (int x = 0; x < glyph.width(); x++)
                    sink += glyph[y][x];
        }
        (void) sink;
        return Blob();
    }
    default:
        return Blob();
    }
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    OE_FUZZ_TRY
        Blob blob = Blob::copy(data, size);
        MagicFileFormat format = magic(blob);
        (void) formatDescription(format);
        Blob decoded = lod::decodeMaybeCompressed(blob);
        (void) formatDescription(magic(decoded));
        Blob png = convertToPng(decoded);
        oeFuzzConsume(png.data(), png.size());
    OE_FUZZ_CATCH
    return 0;
}
