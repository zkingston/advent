#include "util.h"

#define N 300

int main(void)
{
    const char *f;
    const uint32_t size = load(&f, INPUT_FILENAME);
    const uint64_t begin = now();

    bool grid[N][N] = {0};
    uint16_t tx[N * N], ty[N * N], n = 0;
    uint16_t t1 = 0, t2 = 0;

    for (uint32_t i = 0, x = 0, y = 0; i < size; ++i)
    {
        const char c = f[i];
        if (c == '\n')
        {
            x = 0;
            y++;
        }
        else
        {
            tx[n] = x;
            ty[n] = y;
            n += grid[x++][y] = c == '#';
        }
    }

    for (uint16_t i = 0; i < n; ++i)
        for (uint16_t j = i + 1; j < n; ++j)
        {
            const int16_t dx = tx[j] - tx[i], dy = ty[j] - ty[i];
            const bool s = dx > 0 && tx[i] >= dy && ty[j] + dx < N && grid[tx[i] - dy][ty[i] + dx] &&
                           grid[tx[j] - dy][ty[j] + dx];
            t1 += s && !dy;
            t2 += s;
        }

    report(begin);
    printf("%u %u\n", t1, t2);
}
