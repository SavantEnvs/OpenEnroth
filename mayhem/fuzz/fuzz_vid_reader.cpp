// VID archive reader: directory parsing, entry offsets/sizes.
#include "FuzzCommon.h"
#include "Library/Vid/VidReader.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    OE_FUZZ_TRY
        VidReader reader(Blob::copy(data, size));
        for (const std::string &name : reader.ls()) {
            OE_FUZZ_TRY
                Blob entry = reader.read(name);
                oeFuzzConsume(entry.data(), entry.size());
            OE_FUZZ_CATCH
        }
    OE_FUZZ_CATCH
    return 0;
}
