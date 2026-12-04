#include "util.h"

#define N 150

int main(void)
{
    const char *f;
    const uint32_t size = load(&f, INPUT_FILENAME);
    const uint64_t begin = now();

    bool grid[N][N] = {0};
    uint16_t tx[N * N], ty[N * N], nx[N][N] = {0}, n = 0, w = 0, h = 0, t1 = 0, t2 = 0;
    for (uint32_t i = 0, x = 0, y = 0; i < size; ++i)
    {
        const char c = f[i];
        nx[y][x] = n;
        if (c == '\n')
            w = x, x = 0, h = ++y;
        else
        {
            tx[n] = x, ty[n] = y;
            n += grid[x++][y] = c == '#';
        }
    }

    for (uint16_t i = 0; i < n; ++i)
    {
        const uint16_t px = tx[i], py = ty[i];
        for (uint16_t dy = 0; dy <= MIN(px, h - 1 - py); ++dy)
            for (uint16_t j = nx[py + dy][px + 1], e = nx[py + dy][MIN(w, px + h - py - dy)]; j < e; ++j)
            {
                const uint16_t dx = tx[j] - px;
                const bool s = grid[px - dy][py + dx] & grid[tx[j] - dy][py + dy + dx];
                t1 += s & !dy;
                t2 += s;
            }
    }

    report(begin);
    printf("%u %u\n", t1, t2);
}
