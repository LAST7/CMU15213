#include "cachelab.h"
#include <assert.h>
#include <getopt.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

FILE *open_tracefile(const char *path) {
    Assert(path, "Path is null.");

    FILE *fp = fopen(path, "r");

    Assert(fp, "Can not open '%s'", path);
    return fp;
}

int Verbose = 0, Set = 0, Associativity = 0, Block = 0;
int Line_Num = 0;
CacheLine *Cache = NULL;
uint64_t timer = 0;

int Hits = 0, Misses = 0, Evications = 0;

void access_cache(int set_index, int tag) {
    CacheLine *first_empty = NULL;
    CacheLine *lru = NULL;

    for (int i = 0; i < Associativity; i++) {
        CacheLine *cur = &Cache[set_index + i];

        if (!cur->valid) {
            first_empty = first_empty ? first_empty : cur;
            // Skip empty lines
            continue;
        }

        if (cur->tag == tag) {
            cur->lru_counter = ++timer;
            Hits += 1;

            if (Verbose == 1)
                printf(" hit");
            return;
        }

        lru = lru ? (lru->lru_counter < cur->lru_counter ? lru : cur) : cur;
    }

    Misses += 1;
    if (Verbose == 1)
        printf(" miss");

    if (first_empty) {
        first_empty->tag = tag;
        first_empty->valid = 1;
        first_empty->lru_counter = ++timer;
    } else {
        Assert(lru, "LRU has no target.");
        lru->tag = tag;
        lru->lru_counter = ++timer;

        Evications += 1;
        if (Verbose == 1)
            printf(" evication");
    }

    return;
}

int main(int argc, char *argv[]) {
    const struct option table[] = {
        // clang-format off
        {"help",          no_argument,       NULL, 'h'},
        {"verbose",       no_argument,       NULL, 'v'},
        {"set",           required_argument, NULL, 's'},
        {"associativity", required_argument, NULL, 'E'},
        {"block",         required_argument, NULL, 'b'},
        {"tracefile",     required_argument, NULL, 't'},
        {0,               0,                 NULL, 0 },
        // clang-format on
    };

    const char *trace_filename = NULL;
    FILE *tracefile = NULL;

    int o;
    while ((o = getopt_long(argc, argv, "-hvs:E:b:t:", table, NULL)) != -1) {
        switch (o) {
        case 'h':
            PRINT_HELP;
            return 0;
        case 'v':
            Verbose = 1;
            break;
        case 's':
            Set = atoi(optarg);
            break;
        case 'E':
            Associativity = atoi(optarg);
            break;
        case 'b':
            Block = atoi(optarg);
            break;
        case 't':
            trace_filename = optarg;
            tracefile = open_tracefile(optarg);
            break;
        default:
            Assert(0, "Unknown argc: %c", o);
        }
    }

    // TEST: debug log
    // printf("verbose: %d\nset: %d\nassociativity: %d\nblock:%d\n", verbose,
    // set,
    //        associativity, block);
    // printf("trace file: %s\n", trace_filename);

    if (!trace_filename) {
        fprintf(stderr, "%s: Missing required command line arguement.\n",
                argv[0]);
        return 1;
    }

    Line_Num = (1 << Set) * Associativity;
    int cache_size = Line_Num * sizeof(CacheLine);
    Cache = malloc(cache_size);
    Assert(Cache, "Failed to allocate memory for simulated cache.");

    // initialize cache as empty state
    for (int i = 0; i < Line_Num; i++) {
        (&Cache[i])->valid = 0;
        (&Cache[i])->lru_counter = 0;
    }

    char line[64];
    while (fgets(line, sizeof(line), tracefile) != NULL) {
        // skip insturction record
        if (line[0] == 'I')
            continue;

        uint64_t addr = 0;
        int len = 0;
        sscanf(&line[3], "%lx,%d", &addr, &len);

        if (Verbose == 1)
            printf("%c %lx,%d", line[1], addr, len);

        // int block_offset = BITS(addr, Block - 1, 0);
        int set_index = (int)BITS(addr, Set + Block - 1, Block) * Associativity;
        int tag = BITS(addr, 63, Block + Set);

        if (line[1] == 'L' || line[1] == 'S') {
            access_cache(set_index, tag);
            if (Verbose == 1)
                printf("\n");
        } else if (line[1] == 'M') {
            access_cache(set_index, tag);
            access_cache(set_index, tag);
            if (Verbose == 1)
                printf("\n");
        }
    }

    printSummary(Hits, Misses, Evications);
    return 0;
}
