// pp::preprocess (tcpp-based shader preprocessor): directives, macros, conditionals, #include resolution
// through a FileSystem. Input layout: <main source> [\0 <contents of "inc.glsl">]. A fresh MemoryFileSystem
// is built per input, so includes never see a previous input's file.
#include <cstring>
#include <string_view>

#include "FuzzCommon.h"
#include "Library/FileSystem/Memory/MemoryFileSystem.h"
#include "Library/Preprocessor/Preprocessor.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    const uint8_t *split = static_cast<const uint8_t *>(memchr(data, 0, size));
    size_t mainSize = split ? static_cast<size_t>(split - data) : size;
    OE_FUZZ_TRY
        MemoryFileSystem fs("fuzz");
        if (split)
            fs.write("inc.glsl", Blob::copy(split + 1, size - mainSize - 1));
        Blob out = pp::preprocess(Blob::copy(data, mainSize), &fs);
        oeFuzzConsume(out.data(), out.size());
    OE_FUZZ_CATCH
    return 0;
}
