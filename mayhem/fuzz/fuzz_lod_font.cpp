// LOD fonts: header, glyph metrics/offsets, then every glyph image is read like LodTool's renderFont does.
#include "FuzzCommon.h"
#include "Library/LodFormats/LodFont.h"
#include "Library/LodFormats/LodFormats.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    (void) lod::detectFont(blob);
    OE_FUZZ_TRY
        LodFont font = lod::decodeFont(blob);
        // Unsigned accumulator: metrics outside firstChar..lastChar are not validated upstream,
        // so summing them as int would be a signed overflow in this harness, not in OpenEnroth.
        volatile unsigned sink = static_cast<unsigned>(font.height());
        for (int c = 0; c < 255; c++) {
            const LodFontMetrics &m = font.metrics(c);
            sink += static_cast<unsigned>(m.leftSpacing) + static_cast<unsigned>(m.width) +
                    static_cast<unsigned>(m.rightSpacing) + static_cast<unsigned>(font.supports(c));
            GrayscaleImageView glyph = font.image(c);
            for (int y = 0; y < glyph.height(); y++)
                for (int x = 0; x < glyph.width(); x++)
                    sink += glyph[y][x];
        }
        (void) sink;
    OE_FUZZ_CATCH
    return 0;
}
