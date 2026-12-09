#include "util.h"

enum
{
    APPEND,
    MUL,
    DIV,
    REPLACE,
    OCT,
    BKSP
};

typedef struct
{
    uint8_t type, a, b;
} Op;

#define N 10000

int main(void)
{
    const char *f;
    const uint32_t size = load(&f, INPUT_FILENAME);
    const uint64_t begin = now();

    Op ops[size / 4 + 1];
    uint32_t n = 0;
    for (uint32_t i = 0; i < size;)
    {
        Op *o = &ops[n++];
        switch (f[i + 1])
        {
            case '*':
                *o = (Op){MUL, f[i + 2] - '0', 0};
                i += 5;
                break;
            case '/':
                *o = (Op){DIV, f[i + 2] - '0', 0};
                i += 5;
                break;
            case 'o':
                *o = (Op){OCT, 0, 0};
                i += 6;
                break;
            case 'b':
                *o = (Op){BKSP, 0, 0};
                i += 7;
                break;
            default:
                if (f[i + 2] == ']')
                {
                    *o = (Op){APPEND, f[i + 1] - '0', 0};
                    i += 4;
                }
                else
                {
                    *o = (Op){REPLACE, f[i + 1] - '0', f[i + 4] - '0'};
                    i += 7;
                }
        }
    }

    bool seen[N] = {true};
    uint16_t q[N] = {0}, head = 0, tail = 1;
    uint32_t t1 = 0, t2 = 0;
    for (uint32_t d = 1; head < tail; ++d)
    {
        const uint16_t end = tail;
        for (; head < end; ++head)
            for (uint32_t i = 0; i < n; ++i)
            {
                const Op o = ops[i];
                uint16_t v = q[head];
                uint32_t w = 0;
                switch (o.type)
                {
                    case APPEND:
                        w = v * 10 + o.a;
                        break;
                    case MUL:
                        w = v * o.a;
                        break;
                    case DIV:
                        w = v / o.a;
                        break;
                    case REPLACE:
                        if (!v)
                            w = o.a ? 0 : o.b;
                        for (uint32_t p = 1; v; v /= 10, p *= 10)
                            w += (v % 10 == o.a ? o.b : v % 10) * p;
                        break;
                    case OCT:
                        for (uint32_t p = 1; v; v /= 8, p *= 10)
                            w += v % 8 * p;
                        break;
                    default:
                        w = v / 10;
                }

                if (w < N && !seen[w])
                {
                    seen[w] = true;
                    q[tail++] = w;
                    t2 += w;
                }
            }

        if (d <= 3)
            t1 = t2;
    }

    report(begin);
    printf("%u %u\n", t1, t2);
}