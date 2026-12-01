// Binary data tables (the d*.bin entries of events.lod: dsft, dtft, dtile, dpft, dift, ddeclist, dobjlist,
// doverlay, dmonlist, dsounds) through TableSerialization.cpp, as Engine.cpp loads them. Every table's
// deserializer is run on the same input; each one rejects a size mismatch by throwing.
#include "FuzzCommon.h"
#include "Engine/Graphics/Sprites.h"
#include "Engine/Objects/Monsters.h"
#include "Engine/Snapshots/TableSerialization.h"
#include "Engine/Tables/DecorationTable.h"
#include "Engine/Tables/IconFrameTable.h"
#include "Engine/Tables/ObjectTable.h"
#include "Engine/Tables/OverlayTable.h"
#include "Engine/Tables/PortraitFrameTable.h"
#include "Engine/Tables/TextureFrameTable.h"
#include "Engine/Tables/TileTable.h"
#include "Media/Audio/SoundList.h"

template<class Table>
static void oeFuzzTable(const Blob &blob) {
    OE_FUZZ_TRY
        Table table;
        deserialize(blob, &table);
    OE_FUZZ_CATCH
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    // TableSerialization.cpp asserts that a table it reads is non-empty: an empty entry is outside its contract.
    if (size == 0)
        return -1;
    Blob blob = Blob::copy(data, size);
    oeFuzzTable<SpriteFrameTable>(blob);
    oeFuzzTable<TextureFrameTable>(blob);
    oeFuzzTable<TileTable>(blob);
    oeFuzzTable<PortraitFrameTable>(blob);
    oeFuzzTable<IconFrameTable>(blob);
    oeFuzzTable<DecorationTable>(blob);
    oeFuzzTable<ObjectTable>(blob);
    oeFuzzTable<OverlayTable>(blob);
    oeFuzzTable<MonsterList>(blob);
    oeFuzzTable<SoundList>(blob);
    return 0;
}
