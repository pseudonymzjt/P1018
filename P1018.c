#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "P1018.h"
#define MAXN 41
#define MAXK 7

// Initialize BigInt from string num_str[l..r-1]
void str_to_bigint(BigInt* res, char* num_str, int l, int r) {
    res->len = r - l;
    for (int i = 0; i < res->len; ++i)
        res->d[i] = num_str[l + res->len - i - 1] - '0'; // Least significant digit first or read in reverse order 
}
// Multiply a and b, store result in res
void mul_bigint(const BigInt* a, const BigInt* b, BigInt* res) {
    memset(res, 0, sizeof(BigInt));
    res->len = a->len + b->len;
    for (int i = 0; i < a->len; ++i)
        for (int j = 0; j < b->len; ++j)
            res->d[i + j] += a->d[i] * b->d[j];
    // Normalize digits    
    for (int i = 0; i < res->len; ++i) {
        if (res->d[i] >= 10) {
            res->d[i + 1] += res->d[i] / 10;
            res->d[i] %= 10;
        }
    }
    while (res->len > 1 && res->d[res->len - 1] == 0)
        res->len--;
}
// Compare two bigints: returns 1 if a > b, -1 if a < b, 0 if equal
int cmp_bigint(const BigInt* a, const BigInt* b) {
    if (a->len > b->len) return 1;
    if (a->len < b->len) return -1;
    for (int i = a->len - 1; i >= 0; --i) {
        if (a->d[i] > b->d[i]) return 1;
        if (a->d[i] < b->d[i]) return -1;
    }
    return 0;
}
// Copy bigint b to a
void copy_bigint(BigInt* a, const BigInt* b) {
    a->len = b->len;
    memcpy(a->d, b->d, sizeof(int) * MAXDIG);
}
// Print bigint
void print_bigint(const BigInt* a) {
    for (int i = a->len - 1; i >= 0; --i)
        printf("%d", a->d[i]);
    printf("\n");
}
int main() {
    int N, K;
    char num_str[MAXN];
    scanf("%d %d", &N, &K);
    scanf("%s", num_str);
    // Precompute all substring bigints
    //transform strings into big integers
    BigInt int_val[MAXN][MAXN];
    for (int i = 0; i < N; ++i)
        for (int j = i + 1; j <= N; ++j)
            str_to_bigint(&int_val[i][j], num_str, i, j);
    // DP: dp[i][k] = max product for first i digits with k splits
    BigInt dp[MAXN][MAXK];
    for (int i = 1; i <= N; ++i)
        copy_bigint(&dp[i][0], &int_val[0][i]);
    // DP transitions
    BigInt temp;
    for (int k = 1; k <= K; ++k) {
        for (int i = k + 1; i <= N; ++i) {
            dp[i][k].len = 1; dp[i][k].d[0] = 0; // zero            
            for (int j = k; j < i; ++j) {
                mul_bigint(&dp[j][k - 1], &int_val[j][i], &temp);
                if (cmp_bigint(&temp, &dp[i][k]) > 0)
                    copy_bigint(&dp[i][k], &temp);
            }
        }
    }
    print_bigint(&dp[N][K]);
    return 0;
}