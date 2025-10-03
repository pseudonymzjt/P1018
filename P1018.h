
#define MAXDIG 50 // Big enough for 40 digits split, product may have ~40 digits
// Big integer structure
typedef struct {
    int len;
    int d[MAXDIG];
} BigInt;