// Shared helpers for the OpenEnroth fuzz harnesses (mayhem integration).
// OpenEnroth parsers report malformed input by throwing (Exception derives from std::exception),
// so every harness catches std::exception: a throw is the documented rejection path, not a bug.
#pragma once

#include <cstddef>
#include <cstdint>
#include <exception>

#include "Utility/Memory/Blob.h"

#define OE_FUZZ_TRY try {
#define OE_FUZZ_CATCH } catch (const std::exception &) {}

// Touch every byte of a decoded buffer so ASan sees reads of the whole region the parser produced.
inline void oeFuzzConsume(const void *data, size_t size) {
    volatile uint8_t sink = 0;
    const uint8_t *p = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < size; i++)
        sink ^= p[i];
    (void) sink;
}
