// LOD archive reader: header/directory parsing (LodSnapshots), entry region checks, then every entry is
// read and run through the compressed-entry decoder — the path every game data file and .mm7 save takes.
#include "FuzzCommon.h"
#include "Library/Lod/LodReader.h"
#include "Library/LodFormats/LodFormats.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 1)
        return -1;
    LodOpenFlags flags = (data[0] & 1) ? LOD_ALLOW_DUPLICATES : LodOpenFlags();
    OE_FUZZ_TRY
        LodReader reader(Blob::copy(data + 1, size - 1), flags);
        (void) reader.info();
        for (const std::string &name : reader.ls()) {
            if (!reader.exists(name))
                continue;
            Blob entry = reader.read(name);
            oeFuzzConsume(entry.data(), entry.size());
            OE_FUZZ_TRY
                Blob decoded = lod::decodeMaybeCompressed(entry);
                oeFuzzConsume(decoded.data(), decoded.size());
            OE_FUZZ_CATCH
        }
    OE_FUZZ_CATCH
    return 0;
}
