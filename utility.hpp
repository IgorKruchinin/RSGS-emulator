#pragma once

size_t int2size(int size) {
    if (size < 0 || size > 4294967296) throw;
    return (size_t)size;
}
