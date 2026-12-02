#include "util.h"

static const uint8_t d[6][6] = {
    {6, 1, 2, 3, 4, 5},
    {5, 6, 1, 2, 3, 4},
    {4, 5, 6, 1, 2, 3},
    {3, 4, 5, 6, 1, 2},
    {2, 3, 4, 5, 6, 1},
    {1, 2, 3, 4, 5, 6},
};

static const uint8_t m[256] = {['r'] = 0, ['o'] = 1, ['y'] = 2, ['g'] = 3, ['b'] = 4, ['v'] = 5};

int main(void)
{
    const char *f;
    const uint32_t size = load(&f, INPUT_FILENAME);
    const uint64_t begin = now();

    uint8_t s = 0;
    uint16_t t1 = 0, t2 = 0;
    uint16_t o[6] = {0};
    for (uint32_t i = 0; i < size; ++i)
    {
        const uint8_t c = f[i];
        t1 += d[s][m[c]];
        o[(s = m[c])]++;
    }

    for (uint8_t j = 0, p = 0; j < 6; ++j)
    {
        const uint8_t k = (6 - j) % 6;
        t2 += d[p][k] + 6 * (o[k] - 1);
        p = k;
    }

    report(begin);
    printf("%u %u\n", t1, t2);
}
