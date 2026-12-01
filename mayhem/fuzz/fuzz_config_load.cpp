// Config::load(InputStream*): inifile-cpp parse of openenroth.ini-style text, then typed per-entry value
// deserialization (Library/Serialization) for int, bool, float, string and enum entries.
// A fresh Config is built per input; the Logger singleton (needed by Config::load) is created once with a
// discarding sink and its level is never changed by input.
#include <string>

#include "FuzzCommon.h"
#include "Library/Config/Config.h"
#include "Library/Config/ConfigEntry.h"
#include "Library/Config/ConfigSection.h"
#include "Library/Logger/LogSink.h"
#include "Library/Logger/Logger.h"
#include "Utility/Streams/MemoryInputStream.h"

namespace {
class NullLogSink : public LogSink {
 public:
    void write(const LogCategory &, LogLevel, std::string_view) override {}
};

struct FuzzConfig : Config {
    struct GameSection : ConfigSection {
        explicit GameSection(Config *config) : ConfigSection(config, "game") {}
        ConfigEntry<int> speed = {this, "speed", 42, "int"};
        ConfigEntry<bool> fullscreen = {this, "fullscreen", false, "bool"};
        ConfigEntry<float> gamma = {this, "gamma", 1.0f, "float"};
        ConfigEntry<std::string> name = {this, "name", std::string("party"), "string"};
        ConfigEntry<LogLevel> level = {this, "log_level", LOG_INFO, "enum"};
    } game{this};

    struct DebugSection : ConfigSection {
        explicit DebugSection(Config *config) : ConfigSection(config, "debug") {}
        ConfigEntry<int> seed = {this, "seed", 0, "int"};
        ConfigEntry<bool> verbose = {this, "verbose", true, "bool"};
    } debug{this};
};

NullLogSink g_sink;
Logger g_logger{LOG_TRACE, &g_sink};
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    OE_FUZZ_TRY
        FuzzConfig config;
        MemoryInputStream stream(data, size);
        config.load(&stream);
        volatile size_t sink = config.game.name.value().size() + config.game.speed.value() + config.debug.seed.value();
        (void) sink;
    OE_FUZZ_CATCH
    return 0;
}
