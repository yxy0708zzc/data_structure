#include <stdio.h>
#include <stdlib.h>
struct node
{
    int x;
    node *l;
    node *r;
};

node *set(int *s, int len);
bool find(node *p, int x, node *&his, node *father);
bool find_insert(node *&p, int x);
void out(node *p);
void out_(node *p);

/*------------------------------------------------------------函数实现------------------------------------------------------------------------*/
node *set(int *s, int len)
{
    node *res = NULL;
    for (int i = 0; i < len; i++)
    {
        find_insert(res, s[i]);
    }
    return res;
}
void out(node *p)
{
    out_(p);
    printf("\n");
}

void out_(node *p)
{
    if (p == NULL)
    {
        return;
    }
    out_(p->l);
    printf("%d ", p->x);
    out_(p->r);
    return;
}

bool find(node *p, int x, node *&his, node *father)
{
    if (p == NULL)
    {
        his = father;
        return false;
    }
    else if (x == p->x)
    {
        return true;
    }
    else if (x > p->x)
    {
        return find(p->r, x, his, p);
    }
    else if (x < p->x)
    {
        return find(p->l, x, his, p);
    }
    return false;
}

bool find_insert(node *&p, int x)
{
    node *his = NULL;
    if (!find(p, x, his, NULL))
    {
        node *q = (node *)calloc(1, sizeof(node));
        q->x = x;
        if (his == NULL)
        {
            p = q;
            return false;
        }
        else if (x > his->x)
        {
            his->r = q;
            return false;
        }
        else if (x < his->x)
        {
            his->l = q;
            return false;
        }
        return false;
    }
    else
    {
        return true;
    }
}

void del(node *&p, int x)
{
    if (p == NULL)
    {
        return;
    }
    else if (x > p->x)
    {
        del(p->r, x);
    }
    else if (x < p->x)
    {
        del(p->l, x);
    }
    else if (x == p->x)
    {
        node *q = p;
        if (p->l == NULL && p->r == NULL)
        {
            p = NULL;
        }
        else if (p->l != NULL && p->r == NULL)
        {
            p = p->l;
        }
        else if (p->l == NULL && p->r != NULL)
        {
            p = p->r;
        }
        else
        {
            node *max_father = p;
            node *max = p->l;
            while (max->r != NULL)
            {
                max_father = max;
                max = max->r;
            }
            p->x = max->x;
            if (max_father == p)
            {
                max_father->l = max->l;
            }
            else
            {
                max_father->r = max->l;
            }
            q = max;
        }
        free(q);
        return;
    }
}

int main()
{
    int i, j, k, len = 10;
    int s[len] = {7, 3, 6, 2, 2, 7, 10, 0, 5, 6};
    node *p = set(s, len);
    out(p);
    find_insert(p, 4);
    out(p);
    del(p, 7);
    out(p);
    return 0;
}