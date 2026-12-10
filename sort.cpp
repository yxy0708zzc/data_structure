#include <bits/stdc++.h>
void out(int s[], int len)
{
    for (int i = 0; i < len; i++)
    {
        printf("%d ", s[i]);
    }
    printf("\n");
    return;
}
void swap(int s[], int a, int b)
{
    int t = s[a];
    s[a] = s[b];
    s[b] = t;
}

struct node
{
    int key;
    node *next = NULL;
};

int *copy(int s[], int len)
{
    int *res = (int *)calloc(len, sizeof(int));
    for (int i = 0; i < len; i++)
    {
        res[i] = s[i];
    }
    return res;
}

int *insert(int s[], int len)
{
    int i, j, k;
    for (i = 1; i < len; i++)
    {
        int p = s[i];
        j = i;
        while (j > 0 && s[j - 1] > p)
        {
            s[j] = s[j - 1];
            j--;
        }
        s[j] = p;
    }
    return s;
}

int *shell(int s[], int len)
{
    int i, j, k;
    int step = len / 2;
    while (1)
    {
        for (i = 0; i < step; i++)
        {
            for (j = i + step; j < len; j += step)
            {
                k = j;
                int p = s[k];
                while (k > step - 1 && s[k - step] > p)
                {
                    s[k] = s[k - step];
                    k = k - step;
                }
                s[k] = p;
            }
        }
        if (step != 1)
        {
            step = step / 2;
        }
        else
            break;
    }
    return s;
}

int *bubble(int s[], int len)
{
    int i, j, k;
    for (i = 0; i < len; i++)
    {
        for (j = 0; j < len - i - 1; j++)
        {
            if (s[j] > s[j + 1])
            {
                s[j] = s[j] ^ s[j + 1];
                s[j + 1] = s[j] ^ s[j + 1];
                s[j] = s[j] ^ s[j + 1];
            }
        }
    }
    return s;
}

int partition(int s[], int l, int r)
{
    int p = s[l];
    while (l < r)
    {
        while (l < r && p <= s[r])
        {
            r--;
        }
        if (l < r)
        {
            s[l] = s[r];
            l++;
        }
        while (l < r && p > s[l])
        {
            l++;
        }
        if (l < r)
        {
            s[r] = s[l];
            r--;
        }
    }
    s[l] = p;
    return l;
}
int *quicksort(int s[], int l, int r)
{
    if (l >= r)
        return s;
    int m = partition(s, l, r);
    quicksort(s, l, m - 1);
    quicksort(s, m + 1, r);
    return s;
}

void merge(int s[], int l, int r, int m, int len)
{
    int t[len] = {};
    int a = l, b = m + 1, c = l;
    while (a <= m && b <= r)
    {
        if (s[a] < s[b])
        {
            t[c++] = s[a++];
        }
        else if (s[a] > s[b])
        {
            t[c++] = s[b++];
        }
        else if (s[a] == s[b])
        {
            t[c++] = s[a++];
            t[c++] = s[b++];
        }
    }
    while (a <= m)
    {
        t[c++] = s[a++];
    }
    while (b <= r)
    {
        t[c++] = s[b++];
    }
    for (int i = l; i <= r; i++)
    {
        s[i] = t[i];
    }
    return;
}
int *merger(int s[], int l, int r, int len)
{
    if (l >= r)
        return s;
    int m = (l + r) / 2;
    merger(s, l, m, len);
    merger(s, m + 1, r, len);
    merge(s, l, r, m, len);
    return s;
}

int *bucket(int s[], int len)
{
    node *res[len] = {NULL};
    for (int i = 0; i < len; i++)
    {
        node *p = (node *)calloc(1, sizeof(node));
        p->key = s[i];
        res[i] = p;
    }
    int num = 10;
    for (int i = 0; i < 3; i++)
    {
        node *b[10] = {NULL}; // 桶
        for (int j = 0; j < len; j++)
        {
            int a = res[j]->key % num / (num / 10);
            node *x = b[a];
            if (x == NULL)
            {
                b[a] = res[j];
            }
            else
            {
                while (x->next != NULL)
                {
                    x = x->next;
                }
                x->next = res[j];
                x->next->next = NULL;
            }
        }
        int k = 0;
        for (int j = 0; j <= 9; j++)
        {
            node *q = b[j];
            while (q != NULL)
            {
                res[k++] = q;
                q = q->next;
            }
        }
        num = num * 10;
        for (int i = 0; i < len; i++)
        {
            res[i]->next = NULL;
        }
        // out(s, len);
        // printf("----\n");
    }
    for (int i = 0; i < len; i++)
    {
        s[i] = res[i]->key;
    }
    return s;
}

void down(int s[], int m, int len)
{
    int l = m * 2, r = m * 2 + 1;

    if (l > len)
    {
        return;
    }
    else if (l == len)
    {
        if (s[l] > s[m])
        {
            swap(s, l, m);
            down(s, l, len);
        }
        else
        {
            return;
        }
    }
    else
    {
        int x = -1;
        if (s[l] > s[m] && s[r] <= s[m])
            x = l;
        else if (s[l] <= s[m] && s[r] > s[m])
            x = r;
        else if (s[l] > s[m] && s[r] > s[m])
        {
            if (s[l] > s[r])
                x = l;
            else
                x = r;
        }
        if (x != -1)
        {
            swap(s, x, m);
            down(s, x, len);
        }
        else
        {
            return;
        }
    }
}
int *heap(int s[], int len)
{
    int i, j, k;
    int t[len + 1];
    for (i = 0; i < len; i++)
        t[i + 1] = s[i];
    for (i = len / 2; i >= 1; i--)
    {
        down(t, i, len);
    }
    for (i = 1; i < len; i++)
    {
        swap(t, 1, len - i + 1);
        down(t, 1, len - i);
    }
    for (i = 0; i < len; i++)
        s[i] = t[i + 1];
    return s;
}

int main()
{
    int i, j, k;
    int len = 30;
    int s[len] = {67, 3, 89, 21, 45, 78, 12, 95, 34, 56,
                  7, 82, 29, 63, 18, 91, 40, 74, 5, 98,
                  26, 51, 86, 14, 69, 37, 100, 9, 58, 23};
    out(insert(copy(s, len), len), len);

    out(shell(copy(s, len), len), len);
    out(bubble(copy(s, len), len), len);
    out(quicksort(copy(s, len), 0, len - 1), len);
    out(merger(copy(s, len), 0, len - 1, len), len);
    out(bucket(copy(s, len), len), len);
    out(heap(copy(s, len), len), len);
    return 0;
}