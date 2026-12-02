#include <stdlib.h>
#include <string.h>

int *parent;

int find(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

void unite(int a, int b) {
    parent[find(a)] = find(b);
}

int cmpChar(const void *a, const void *b) {
    return (*(const char *)a) - (*(const char *)b);
}

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n = strlen(s);

    parent = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        parent[i] = i;

    for (int i = 0; i < pairsSize; i++)
        unite(pairs[i][0], pairs[i][1]);
    int *root  = (int*)malloc(n * sizeof(int));
    int *start = (int*)calloc(n + 1, sizeof(int));
    for (int i = 0; i < n; i++) {
        root[i] = find(i);
        start[root[i] + 1]++;
    }
    for (int r = 0; r < n; r++)
        start[r + 1] += start[r];
    int  *fill = (int*)malloc(n * sizeof(int));
    int  *pos  = (int*)malloc(n * sizeof(int));
    char *chs  = (char*)malloc(n * sizeof(char));
    for (int r = 0; r < n; r++)
        fill[r] = start[r];

    for (int i = 0; i < n; i++) {
        int r = root[i];
        pos[fill[r]] = i;
        chs[fill[r]] = s[i];
        fill[r]++;
    }
    for (int r = 0; r < n; r++) {
        int sz = start[r + 1] - start[r];
        if (sz > 1)
            qsort(chs + start[r], sz, sizeof(char), cmpChar);
    }

    char *ans = (char*)malloc((n + 1) * sizeof(char));
    for (int k = 0; k < n; k++)
        ans[pos[k]] = chs[k];
    ans[n] = '\0';

    free(parent);
    free(root);
    free(start);
    free(fill);
    free(pos);
    free(chs);
    return ans;
}