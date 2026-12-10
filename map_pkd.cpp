#include <stdio.h>
#include <stdlib.h>
#define N 6     // 顶点数
int inf = INT_MAX;      // 无穷：表示两顶点间无边
int g[N][N] = {         // 邻接矩阵，g[i][j]为边(i,j)的权
    {0, 6, 1, 5, inf, inf}, /* 0 */
    {6, 0, 5, inf, 3, inf}, /* 1 */
    {1, 5, 0, 5, 6, 4},     /* 2 */
    {5, inf, 5, 0, inf, 2}, /* 3 */
    {inf, 3, 6, inf, 0, 6}, /* 4 */
    {inf, inf, 4, 2, 6, 0}  /* 5 */
};
struct node // 边
{
    int a = 0;   // 一端
    int b = 0;   // 另一端
    int len = 0; // 权
};

int cmp(const void *a, const void *b);   // 辅助：qsort用的按边长升序比较
int find(int father[], int x);           // 辅助：并查集找根
int prim(int start);                     // Prim：从start出发，返回最小生成树权值和
int kruskal();                           // Kruskal：边排序+并查集，返回最小生成树权值和
int *dijkstra(int start);                // Dijkstra：返回start到各点的最短距离数组

/*------------------------------------------------------------函数实现------------------------------------------------------------------------*/
int prim(int start)
{
    int i, j, k, res = 0;
    int lowcost[N];       // 各顶点到当前树的最小边权
    int closest[N];       // 对应的树上顶点
    int visited[N] = {0}; // 是否已加入树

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
        visited[p] = 1; // 选到的最小平价顶点入树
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
    int i, j, k, num = 0; // num为边数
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
    int time = 1; // 已选边数，选够N-1条即可
    k = 0;
    while (time < N)
    {
        if (find(father, s[k].a) == find(father, s[k].b)) // 两端已连通，会成环，跳过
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
    int *lowcost = (int *)calloc(N, sizeof(int)); // start到各点的最短距离
    int closest[N];                               // 最短路上的前驱
    int visited[N] = {0};                         // 是否已确定最短路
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
        visited[p] = 1; // 最近顶点确定
        res += min;
        for (i = 0; i < N; i++)
        {
            if (visited[i] == 0 && g[p][i] != inf && lowcost[p] + g[p][i] < lowcost[i]) // 经p中转更短则更新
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