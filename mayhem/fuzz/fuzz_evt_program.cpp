// Event scripts (.evt entries of events.lod, global.evt and per-map): EvtProgram::load splits the records
// and EvtInstruction::parse decodes every opcode's operands — as Engine.cpp loads them.
#include "FuzzCommon.h"
#include "Engine/Evt/EvtProgram.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    Blob blob = Blob::copy(data, size);
    OE_FUZZ_TRY
        EvtProgram program = EvtProgram::load(blob);
        (void) program;
    OE_FUZZ_CATCH
    return 0;
}
