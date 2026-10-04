/*
 * cachelab.h - Prototypes for Cache Lab helper functions
 */

#ifndef CACHELAB_TOOLS_H
#define CACHELAB_TOOLS_H

#define MAX_TRANS_FUNCS 100

typedef struct trans_func {
    void (*func_ptr)(int M, int N, int[N][M], int[M][N]);
    char *description;
    char correct;
    unsigned int num_hits;
    unsigned int num_misses;
    unsigned int num_evictions;
} trans_func_t;

/*
 * printSummary - This function provides a standard way for your cache
 * simulator * to display its final hit and miss statistics
 */
void printSummary(int hits,       /* number of  hits */
                  int misses,     /* number of misses */
                  int evictions); /* number of evictions */

/* Fill the matrix with data */
void initMatrix(int M, int N, int A[N][M], int B[M][N]);

/* The baseline trans function that produces correct results. */
void correctTrans(int M, int N, int A[N][M], int B[M][N]);

/* Add the given function to the function list */
void registerTransFunction(void (*trans)(int M, int N, int[N][M], int[M][N]),
                           char *desc);

#define BITMASK(bits) ((1ull << (bits)) - 1)
#define BITS(x, hi, lo)                                                        \
    (((x) >> (lo)) & BITMASK((hi) - (lo) + 1)) // similar to x[hi:lo] in verilog

#define Assert(cond, format, ...)                                              \
    do {                                                                       \
        if (!(cond)) {                                                         \
            printf("\33[1;31m" format "\33[0m"                                 \
                   "\n",                                                       \
                   ##__VA_ARGS__);                                             \
            assert(cond);                                                      \
        }                                                                      \
    } while (0)

#define PRINT_HELP                                                             \
    printf("Usage: ./csim-ref [-hv] -s <num> -E <num> -b <num> -t <file>\n"    \
           "Options:\n"                                                        \
           "  -h         Print this help message.\n"                           \
           "  -v         Optional verbose flag.\n"                             \
           "  -s <num>   Number of set index bits.\n"                          \
           "  -E <num>   Number of lines per set.\n"                           \
           "  -b <num>   Number of block offset bits.\n"                       \
           "  -t <file>  Trace file.\n"                                        \
           "\n"                                                                \
           "Examples:\n"                                                       \
           "  linux>  ./csim-ref -s 4 -E 1 -b 4 -t traces/yi.trace\n"          \
           "  linux>  ./csim-ref -v -s 8 -E 2 -b 4 -t traces/yi.trace\n");

typedef struct {
    int valid;
    unsigned long tag;
    int lru_counter;
} CacheLine;

#endif /* CACHELAB_TOOLS_H */
