#include <stdio.h>
#include <stdlib.h>
struct node
{
    char x = '\0';       // 结点数据
    int ltag = 0;        // 0是子节点，1是线索
    int rtag = 0;        // 0是子节点，1是线索
    node *left = NULL;   // 左孩子（ltag==1时为前驱线索）
    node *right = NULL;  // 右孩子（rtag==1时为后继线索）
    node *father = NULL; // 父结点
};

node *tt_init(char in[], int &n, node *father); // 建树：从"A(B,C)"形式串的n处递归建树
void tt_thead_in(node *p);                      // 中序线索化
void tt_thead_pre(node *p);                     // 先序线索化
void tt_thead_post(node *p);                    // 后序线索化
void tt_thread(node *p, void fun(node *));      // 线索化入口：重置pre后调用fun，最后给尾结点补后继线索
node *tt_firstnode(node *p);                    // 首结点：p子树中序遍历的第一个结点
node *tt_nextnode(node *p);                     // 后继：中序遍历下p的下一个结点

/*------------------------------------------------------------函数实现------------------------------------------------------------------------*/
node *tt_init(char in[], int &n, node *father) // 粘贴
{
    node *p = (node *)calloc(1, sizeof(node));
    p->father = father;
    p->x = in[n++];
    if (in[n] == '(')
    {
        n++;
        if (in[n] != ',')
        {
            p->left = tt_init(in, n, p);
            if (in[n] != ')')
            {
                n++;
                p->right = tt_init(in, n, p);
            }
        }
        else
        {
            n++;
            p->right = tt_init(in, n, p);
        }
        n++;
    }
    return p;
}

node *pre = NULL;
void tt_thead_in(node *p)
{
    if (p == NULL)
        return;
    tt_thead_in(p->left);
    { // 完全通用
        if (p->left == NULL)
        {
            p->left = pre;
            p->ltag = 1;
        }
        if (pre != NULL && pre->right == NULL)
        {
            pre->right = p;
            pre->rtag = 1;
        }
        pre = p;
    }
    tt_thead_in(p->right);
}
void tt_thead_pre(node *p)
{
    if (p == NULL)
        return;
    { // 完全通用
        if (p->left == NULL)
        {
            p->left = pre;
            p->ltag = 1;
        }
        if (pre != NULL && pre->right == NULL)
        {
            pre->right = p;
            pre->rtag = 1;
        }
        pre = p;
    }
    if (p->ltag == 0)
    {
        tt_thead_pre(p->left);
    }
    tt_thead_pre(p->right);
}
void tt_thead_post(node *p)
{
    if (p == NULL)
        return;
    { // 完全通用
        if (p->left == NULL)
        {
            p->left = pre;
            p->ltag = 1;
        }
        if (pre != NULL && pre->right == NULL)
        {
            pre->right = p;
            pre->rtag = 1;
        }
        pre = p;
    }
    if (p->ltag == 0)
    {
        tt_thead_post(p->left);
    }
    tt_thead_post(p->right);
}

void tt_thread(node *p, void fun(node *))
{
    pre = NULL;
    fun(p);
    if (pre != NULL && pre->right == NULL)
    {
        pre->rtag = 1;
    }
}

node *tt_firstnode(node *p)
{
    while (p->ltag == 0)
    {
        p = p->left;
    }
    return p;
}

node *tt_nextnode(node *p)
{
    if (p->rtag == 1)
    {
        return p->right;
    }
    else
    {
        return tt_firstnode(p->right);
    }
}

int main()
{
    char str[] = "A(B(D,E),C(F,G))";
    int n = 0;
    node *root = tt_init(str, n, NULL);
    tt_thread(root, tt_thead_in);
    {
        node *p = tt_firstnode(root);
        while (p != NULL)
        {
            printf("%c ", p->x);
            p = tt_nextnode(p);
        }
    }
    return 0;
}