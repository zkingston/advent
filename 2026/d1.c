#include "util.h"

#define MAXVAL 1000
uint16_t u[MAXVAL] = {0}, v[MAXVAL];
static inline int cmp(const uint16_t *p1, const uint16_t *p2)
{
    return u[*p2] - u[*p1];
}

int main(void)
{
    const char *f;
    const uint32_t size = load(&f, INPUT_FILENAME);
    const clock_t begin = clock();

    uint16_t n = 0;
    for (uint32_t i = 0; i < size; ++i)
    {
        const char c = f[i];
        if (c == '\n')
        {
            u[n]++;
            n = 0;
        }
        else
            n = n * 10 + c - '0';
    }

    uint16_t c = 0;
    for (uint16_t i = 0; i < MAXVAL; i++)
        if (u[i])
            v[c++] = i;

    qsort(v, c, sizeof(uint16_t), (int (*)(const void *, const void *))cmp);

    printf("%luns\n", clock() - begin);
    printf("%u %u\n", v[0] * v[1] * v[2], v[c - 1] * v[c - 2] * v[c - 3]);
}