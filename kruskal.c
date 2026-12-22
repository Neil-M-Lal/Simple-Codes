#include <stdio.h>

int parent[100];
int a[100], b[100], w[100];
int n, e, i, j, v, u, temp, mincost = 0, count = 0;

// Iterative function to find the root leader of vertex i
int find(int i) {
    while (parent[i] != i) {
        i = parent[i];
    }
    return i;
}

// Merge two sets (expects u and v to already be roots)
void union_set(int i, int j) {
    parent[j] = i;
}

int main() {
    printf("No of vertex : ");
    scanf("%d", &n);
    printf("No of edges : ");
    scanf("%d", &e);

    // 1. Read all edges into parallel arrays a[], b[], w[]
    for (i = 0; i < e; i++) {
        scanf("%d %d %d", &a[i], &b[i], &w[i]);
    }

    // 2. Bubble Sort edges in ascending order of weight w[]
    for (i = 0; i < e; i++) {
        for (j = 0; j < e - i - 1; j++) {
            if (w[j] > w[j + 1]) {
                // Swap weights
                temp = w[j];
                w[j] = w[j + 1];
                w[j + 1] = temp;

                // Swap source vertices to keep edge intact
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;

                // Swap destination vertices to keep edge intact
                temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;
            }
        }
    }

    // 3. Initialize each vertex as its own parent
    for (i = 0; i < n; i++) {
        parent[i] = i;
    }

    // 4. Kruskal's MST selection loop
    for (i = 0; i < e && count < n - 1; i++) {
        u = find(a[i]);
        v = find(b[i]);

        if (u != v) {
            union_set(u, v);
            mincost = mincost + w[i];
            count++;
        }
    }

    // 5. Check if all vertices were connected (n - 1 edges needed)
    if (count != n - 1) {
        printf("No");
    } else {
        printf("Minimum cost = %d", mincost);
    }

    return 0;
}