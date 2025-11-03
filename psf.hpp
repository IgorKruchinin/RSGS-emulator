#pragma once
#include <cstdint>

struct PSF1_header {
    uint8_t magic[2];
    uint8_t mode;
    uint8_t charsize;
};
