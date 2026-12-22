#include <stdio.h>
#define max 999

int main()
{
    int cost[20][20], near[20], t[20][2];
    int n, e, v1, v2, cost1, k, l, u, i, j, min, mincost;

    printf("enter the no. of vertices: ");
    scanf("%d", &n);
    printf("enter the no. of edges: ");
    scanf("%d", &e);

    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n; j++)
        {
            cost[i][j] = max;
        }
    }

    printf("enter the source destination and weight:\n");
    for (i = 1; i <= e; i++)
    {
        scanf("%d%d%d", &v1, &v2, &cost1);
        cost[v1][v2] = cost[v2][v1] = cost1;
    }

    min = max;
    for (i = 1; i <= n; i++)
    {
        for (j = i + 1; j <= n; j++)
        {
            if (cost[i][j] < min)
            {
                min = cost[i][j];
                k = i;
                l = j;
            }
        }
    }

    mincost = cost[k][l];
    t[1][0] = k;
    t[1][1] = l;

    for (i = 1; i <= n; i++)
    {
        if (cost[i][l] < cost[i][k])
        {
            near[i] = l;
        }
        else
        {
            near[i] = k;
        }
    } // <-- This closing brace was missing

    near[k] = near[l] = 0;

    for (i = 2; i <= n - 1; i++) // <-- Changed n to n - 1
    {
        min = max;
        for (j = 1; j <= n; j++)
        {
            if (near[j] != 0 && cost[j][near[j]] < min)
            {
                min = cost[j][near[j]];
                u = j;
            }
        }
        t[i][0] = u;
        t[i][1] = near[u];
        mincost += cost[u][near[u]];
        near[u] = 0;

        for (j = 1; j <= n; j++)
        {
            if (near[j] != 0 && cost[j][u] < cost[j][near[j]])
            {
                near[j] = u;
            }
        }
    }

    printf("\nMinimum Cost Spanning Tree\n");
    for (i = 1; i <= n - 1; i++)
    {
        printf("%d -- %d\n", t[i][0], t[i][1]);
    }
    printf("Minimum Cost = %d\n", mincost);
    return 0;
}