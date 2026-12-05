#include <stdio.h>
#include <stdlib.h>
#define N 6
int inf = INT_MAX;
int g[N][N] = {
    {0, 6, 1, 5, inf, inf}, /* 0 */
    {6, 0, 5, inf, 3, inf}, /* 1 */
    {1, 5, 0, 5, 6, 4},     /* 2 */
    {5, inf, 5, 0, inf, 2}, /* 3 */
    {inf, 3, 6, inf, 0, 6}, /* 4 */
    {inf, inf, 4, 2, 6, 0}  /* 5 */
};
struct node
{
    int a = 0;
    int b = 0;
    int len = 0;
};

int prim(int start)
{
    int i, j, k, res = 0;
    int lowcost[N];
    int closest[N];
    int visited[N] = {0};
    for (i = 0; i < N; i++)
    {
        lowcost[i] = g[start][i];
        closest[i] = start;
    }
    visited[start] = 1;
    for (k = 1; k < N; k++)
    {
        int min = inf;
        int p = -1;
        for (i = 0; i < N; i++)
        {
            if (visited[i] == 0 && min > lowcost[i])
            {
                min = lowcost[i];
                p = i;
            }
        }
        visited[p] = 1;
        res += min;
        for (i = 0; i < N; i++)
        {
            if (visited[i] == 0 && g[p][i] < lowcost[i])
            {
                lowcost[i] = g[p][i];
                closest[i] = p;
            }
        }
    }
    return res;
}

int cmp(const void *a, const void *b)
{
    return ((node *)a)->len - ((node *)b)->len;
}
int find(int father[], int x)
{
    if (father[x] == x)
        return x;
    else
        return find(father, father[x]);
}

int kruskal()
{
    int i, j, k, num = 0;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
        {
            if (g[i][j] != 0 && g[i][j] != inf)
            {
                num++;
            }
        }
    num = num / 2;
    node s[num];
    k = 0;
    for (i = 0; i < N; i++)
        for (j = i + 1; j < N; j++)
        {
            if (g[i][j] != 0 && g[i][j] != inf)
            {
                s[k].a = i;
                s[k].b = j;
                s[k].len = g[i][j];
                k++;
            }
        }
    qsort(s, num, sizeof(node), cmp);
    int father[N] = {0}, res = 0;
    for (i = 0; i < N; i++)
    {
        father[i] = i;
    }
    int time = 1;
    k = 0;
    while (time < N)
    {
        if (find(father, s[k].a) == find(father, s[k].b))
        {
            k++;
            continue;
        }
        else
        {
            res += s[k].len;
            father[find(father, s[k].b)] = find(father, s[k].a);
            k++;
            time++;
        }
    }
    return res;
}

int *dijkstra(int start)
{
    int i, j, k, res = 0;
    int *lowcost = (int *)calloc(N, sizeof(int));
    int closest[N];
    int visited[N] = {0};
    for (i = 0; i < N; i++)
    {
        lowcost[i] = g[start][i];
        closest[i] = start;
    }
    visited[start] = 1;
    for (k = 1; k < N; k++)
    {
        int min = inf;
        int p = -1;
        for (i = 0; i < N; i++)
        {
            if (visited[i] == 0 && min > lowcost[i])
            {
                min = lowcost[i];
                p = i;
            }
        }
        visited[p] = 1;
        res += min;
        for (i = 0; i < N; i++)
        {
            if (visited[i] == 0 && g[p][i] != inf && lowcost[p] + g[p][i] < lowcost[i])
            {
                lowcost[i] = lowcost[p] + g[p][i];
                closest[i] = p;
            }
        }
    }
    return lowcost;
}
int main()
{
    printf("%d\n", prim(0));
    printf("%d\n", kruskal());
    int *d = dijkstra(0);
    for (int i = 0; i <= N - 1; i++)
    {
        printf("%d ", d[i]);
    }
    return 0;
}