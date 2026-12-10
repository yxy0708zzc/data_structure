#include <bits/stdc++.h>
int cmp(const void *a, const void *b); // 辅助：qsort用的升序比较
int order(int s[], int len, int tar);  // 顺序查找：从后往前找tar，返回1base位序（0表示未找到）
int bisearch(int s[], int len, int tar); // 折半查找：先排序，返回tar的下标，找不到返回-1

struct node
{
    int key;           // 关键字
    node *l = NULL;    // 左孩子
    node *r = NULL;    // 右孩子
};

/*------------------------------------------------------------函数实现------------------------------------------------------------------------*/
int cmp(const void *a, const void *b)
{
    return (*(int *)a) - (*(int *)b);
}
int order(int s[], int len, int tar)
{
    int i, j, k, h;
    int tem[len + 1];
    for (i = 0; i < len; i++)
    {
        tem[i + 1] = s[i]; // 1base存放，腾出tem[0]当哨兵
    }
    tem[0] = tar;
    for (i = len; tar != tem[i]; i--) // 找不到会停在哨兵tem[0]上
        ;
    return i - 1;
}
/*--------------------------------------------------------------------*/
int bisearch(int s[], int len, int tar)
{
    qsort(s, len, sizeof(int), cmp);
    int l = 0, r = len - 1, i, j, k;
    while (l <= r)
    {
        int mid = (l + r) / 2;
        if (s[mid] == tar)
        {
            return mid;
        }
        else if (s[mid] < tar)
        {
            l = mid + 1;
        }
        else if (s[mid] > tar)
        {
            r = mid - 1;
        }
    }
    return -1;
}

int main()
{
    int s[30] = {67, 3, 89, 21, 45, 78, 12, 95, 34, 56,
                 7, 82, 29, 63, 18, 91, 40, 74, 5, 98,
                 26, 51, 86, 14, 69, 37, 100, 9, 58, 23};
    printf("%d", order(s, 30, 21));
    printf("%d", bisearch(s, 30, 21));
    return 0;
}