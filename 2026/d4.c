#include "util.h"

static const uint8_t m[256] = {['r'] = 1 << 0, ['o'] = 1 << 1, ['y'] = 1 << 2, ['g'] = 1 << 3,
                               ['b'] = 1 << 4, ['v'] = 1 << 5, ['?'] = ~0};

static inline uint32_t shortest(const uint8_t *s, uint32_t n)
{
    for (uint32_t p = 1; p < n; ++p)
    {
        bool ok = true;
        for (uint32_t j = 0; j < p && ok; ++j)
        {
            uint8_t v = s[j];
            for (uint32_t i = j + p; i < n && v; i += p)
                v &= s[i];

            ok = v;
        }

        if (ok)
            return p;
    }

    return n;
}

int main(void)
{
    const char *f;
    const uint32_t size = load(&f, INPUT_FILENAME);
    const uint64_t begin = now();

    uint8_t seq[size];
    uint32_t n = 0, start = 0, t = 0;
    for (uint32_t i = 0; i < size; ++i)
    {
        const uint8_t c = f[i];
        if (c == '\n')
        {
            t += shortest(seq + start, n - start);
            start = n;
        }
        else
            seq[n++] = m[c];
    }

    report(begin);
    printf("%u %u\n", t, shortest(seq, n));
}