/*
 * @author: YuZhangWang
 * @date: 2022-06-18 12:08:03
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;

typedef struct ListNode
{
    int Data;
    ListNode* Next;
} ListNode;

class LinkedList
{
    ListNode* Head;

public:
    LinkedList();

    void Initlist(int N);

    void Print();

    void Insertlist(int I, int E);

    int Deletelist(int I);

    int Locatex(int X);

    int Countnode();

    void Deletex(int X);

    void Deleteallx(ListNode*& Head, int X);

    void Turn(ListNode*& Head);

    void* Midnode(ListNode* Head);

    void Split(ListNode*& Ha, ListNode*& Hb);

    void Insertx(ListNode*& Head, int X);

    void Rangedelete(ListNode*& Head, int Min, int ResourceMaximum);
    // void intersetion(lnode *&hb);
    // void union(lnode *&hb);
};

// 创建空表
LinkedList::LinkedList()
{
    Head = new ListNode;
    Head->Next = NULL;
}

// 打印
void LinkedList::Print()
{
    ListNode* P = Head->Next;
    while (P)
    {
        cout << P->Data << ' ';
        P = P->Next;
    }
    cout << endl;
}

// 创建n个元素的链表
void LinkedList::Initlist(int N)
{
    ListNode* P;  // lnode *p,*s; //s=head;
    for (int I = 0; I < N; I++)
    {
        P = new ListNode;
        cin >> P->Data;
        P->Next = Head->Next;  // p->next = NULL;
        Head->Next = P;        // s->next=p; s=p;
    }
}

// 插入元素
void LinkedList::Insertlist(int I, int E)
{
    ListNode* P = Head;
    int J = 0;
    while (P && J < I - 1)
    {
        P = P->Next;  // 移动指针
        J++;
    }
    if (!P || J > I - 1)
    {
        return;
    }
    ListNode* S = new ListNode;
    S->Data = E;
    S->Next = P->Next;
    P->Next = S;
}

// 删除元素操作
int LinkedList::Deletelist(int I)
{
    ListNode* P = Head;
    int J = 0;
    while (P->Next && J < I - 1)
    {
        P = P->Next;
        J++;
    }
    if (!P->Next || J > I - 1)
    {
        return -1;
    }
    ListNode* S = P->Next;
    P->Next = S->Next;
    int E = S->Data;
    delete S;
    return E;
}

// 查找值等于x的结点，若存在返回1，否则返回0
int LinkedList::Locatex(int X)
{
    ListNode* P = Head->Next;
    while (P)
    {
        if (P->Data == X)
        {
            return 1;
        }
        P = P->Next;
    }
    return 0;
}

// 计算链表中结点的个数
int LinkedList::Countnode()
{
    ListNode* P = Head->Next;
    int N = 0;
    while (P)
    {
        N++;  // if(p->data%2==0)n++;
        P = P->Next;
    }
    return N;
}

// 删除第一个值等于x的结点
void LinkedList::Deletex(int X)
{
    ListNode *Pr = Head, *P = Head->Next;
    while (P && P->Data != X)
    {
        Pr = P;
        P = P->Next;
    }
    Pr->Next = P->Next;
    delete P;
}

// 删除值等于x的所有结点
void LinkedList::Deleteallx(ListNode*& Head, int X)
{
    ListNode *Pr = Head, *P = Head->Next;
    while (P)
    {
        if (P->Data != X)
        {
            Pr = P;
            P = P->Next;
        }
        else
        {
            Pr->Next = P->Next;
            delete P;
            P = Pr->Next;
        }
    }
}

// 链表的倒置
void LinkedList::Turn(ListNode*& Head)
{
    ListNode* P = Head->Next;
    if (!P || !P->Next)
    {
        return;
    }
    ListNode *Qr = P->Next, *Q;
    P->Next = NULL;
    while (Qr->Next)
    {
        Q = Qr->Next;
        Qr->Next = P;
        P = Qr;
        Qr = Q;
    }
    Qr->Next = P;
    Head->Next = Qr;
}

// 分裂链表，已知链表ha存放一组整数，把值为偶数的结点放在ha中，值为奇数的结点放在hb中
void LinkedList::Split(ListNode*& Ha, ListNode*& Hb)
{
    Hb = new ListNode;
    Hb->Next = NULL;
    ListNode *Pr = Ha, *P = Ha->Next, *S;
    while (P)
    {
        if (P->Data % 2 == 0)
        {
            Pr = P;
            P = P->Next;
        }
        else
        {
            S = new ListNode;
            S->Data = P->Data;
            S->Next = Hb->Next;
            Hb->Next = S;
            Pr->Next = P->Next;
            delete P;
            P = Pr->Next;
        }
    }
}

// 已知链表中有n个结点，返回中心结点的地址，即第[n/2]个结点的首地址，[x]不比x小的最小整数
void* LinkedList::Midnode(ListNode* Head)
{
    ListNode* P = Head->Next;
    if (P == NULL || P->Next == NULL)
    {
        return P;
    }

    ListNode* Q = P->Next;
    while (Q && Q->Next)
    {
        P = P->Next;
        Q = Q->Next->Next;
    }
    return P;
}

// 在有序表中插入值等于x的结点，插入后仍然有序
void LinkedList::Insertx(ListNode*& Head, int X)
{
    ListNode *Pr = Head, *P = Head->Next;
    while (P && P->Data < X)
    {
        Pr = P;
        P = P->Next;
    }

    ListNode* S = new ListNode;
    S->Data = X;
    S->Next = P;
    Pr->Next = S;
}

// 区域删除，删除值大于min，小于max的所有结点
void LinkedList::Rangedelete(ListNode*& Head, int Min, int ResourceMaximum)
{
    ListNode *Pr = Head, *P = Head->Next;
    while (P && P->Data <= Min)
    {
        Pr = P;
        P = P->Next;
    }

    while (P && P->Data < ResourceMaximum)
    {
        Pr->Next = P->Next;
        delete P;
        P = Pr->Next;
    }
}

int main()
{
    LinkedList L;

    L.Initlist(10);
    L.Print();

    L.Insertlist(10, 9);
    L.Print();

    L.Deletelist(7);
    L.Print();

    cout << L.Locatex(1) << endl;
    cout << L.Countnode() << endl;

    L.Deletex(5);
    L.Print();

    // l.deleteallx(9);
    // l.print();

    // l.turn();
    // l.print();

    // l.*midnode();

    // l.split();
    // l.print();

    // l.insertx(100);
    // l.print();

    // l.rangedelete(4,7);
    // l.intersetion(l);
    // l.union();

    return 0;
}
