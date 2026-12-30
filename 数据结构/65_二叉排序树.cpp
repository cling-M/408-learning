#include "./head.h"
/*
二叉排序树的定义
    左子树节点值<根节点值<右子树节点值
    进行中序遍历 会得到一个递增序列
查找操作
    根据排序树的顺序进行对比
    相等就是当前的根节点 如果小于那么就在左子树上查找 否则就在右子树上查找
    查找成功 返回节点指针，查找失败返回NULL
插入操作
    若原二叉树排序树为空，则直接插入节点，否则，若关键字k小于根节点值，则插入左子树，若关键字k大于根节点值，则插入到右子树
删除操作
    1，若被删除的节点z是叶子节点 则世界删除 不会破坏二叉排序树的性质
    2，若节点z只有一颗左子树或右子树，则让z的子树称为z父节点的子树 代替z的位置
    3，若节点z有左右两颗子树，则令z的直接后继或直接前驱(z的右子树的中序遍历的第一个节点或者是左子树的中序遍历的最后一个节点)替代z，然后从二叉排序树中删除这个直接后继或直接前驱
查找效率分析
    查找长度：在查找运算中，需要对比关键字的次数 称为查找长度，反映了查找操作时间的复杂度
    查找成功的平均查找长度ASL 最坏就是 和树的高度是同等数量级的O(h)
    查找失败效率就是 那些 孩子是空指针的那些点
    所以 树的最小高度是 h(log2(n)+1) = O(log2(n)) 最坏查找程度就是 h(n) = O(n)
*/
typedef struct BSTNode
{
    ElemType key;
    struct BSTNode *lchild,*rchild;
}BSTNode,*BSTree;

//二叉排序树的查找 非递归方式 最坏空间复杂度是O(1)
BSTNode *BST_Search(BSTree T,ElemType key){
    while(T != NULL && key != T->key){ //若树空或等于根节点的值 则结束该循环
        if(key < T->key) T = T->lchild; //小于 则在左子树上找
        else T = T->rchild; //大于就在左子树上找
    }
    return T;
}

//基于二叉排序树的特性 可以用递归的方式 实现二叉排序树的查找 最坏空间复杂度是O(h)
BSTNode *BST_Search_dg(BSTree T,ElemType key){
    if(T == NULL) return NULL;
    if(T->key == key) return T;
    else if(key > T->key) return BST_Search_dg(T->rchild,key);
    else return BST_Search_dg(T->lchild,key);
}

//在二叉排序树插入关键字为k的新节点(递归实现) 最坏空间复杂度是O(h)
int BST_Inster_dg(BSTree &T,ElemType k){
    if(T == NULL){
        T = (BSTree)malloc(sizeof(BSTNode));
        T->key = k;
        T->lchild = T->rchild = NULL;
        return 1;   //返回1 插入成功
    }else if(k == T->key)
        return 0; //树中存在相同关键字的节点 插入失败
    else if(k > T->key)
        BST_Inster_dg(T->rchild,k); //插入到右子树
    else
        BST_Inster_dg(T->lchild,k);//插入到 左子树
}

// 非递归插入：用二级指针直接存“孩子指针格子的地址(key)”
// 空间复杂度 O(1)，时间复杂度 O(h)
int BST_Insert_DoublePtr(BSTree &T, ElemType k) {
    BSTree *p = &T;             // p 里存的不是节点地址，而是“树根 T 这个格子的地址(&T)”

    while (*p != NULL) {        // *p：顺着 p 里存的地址找到格子，取格子里的值（当前节点地址）
        if (k == (*p)->key)     // (*p) 就是当前节点，取它的 key 比较
            return 0;           // 关键字重复，插入失败

        if (k > (*p)->key)      // k 大去右边
            p = &(*p)->rchild;  // 关键：& 取地址！不抄值，而是拿“rchild 格子”的门牌号给 p
        else                    // k 小去左边
            p = &(*p)->lchild;  // 拿“lchild 格子”的门牌号给 p
    }

    // 跳出循环时：*p 是 NULL（格子里的值是 NULL），但 p 本身不是 NULL！
    // p 里存的是“爹的 lchild 或 rchild 字段那个格子的地址”。
    // 空树时也天然成立：p 一开始存的是 &T，下面这行直接改的就是树根 T。
    *p = (BSTree)malloc(sizeof(BSTNode));  // 往爹的孩子格子里写新节点地址（新节点地址本身不变）

    (*p)->key = k;                         // (*p) 现在是新节点了，给它的 key 赋值
    (*p)->lchild = (*p)->rchild = NULL;    // 新节点的左右孩子置空

    return 1;
}

// 非递归插入：父指针 p 记“爹”，工作指针 v 负责探路
// 空间复杂度 O(1)，时间复杂度 O(h)
int BST_Insert_Parent(BSTree &T, ElemType k) {
    BSTree p = NULL;          // 父指针：用来记“爹”的地址
    BSTree v = T;             // 工作指针：复制一份树根地址，用 v 遍历，保护真树根 T

    while (v != NULL) {       // v 还没走到空位置（NULL）就继续找
        if (k == v->key)      // 树中已有相同关键字
            return 0;         // 插入失败，直接结束函数

        p = v;                // 【核心】v 往下走之前，先让 p 记住当前节点（未来的爹）

        if (k > v->key)       // 左小右大：k 比当前节点大，去右子树
            v = v->rchild;
        else                  // k 比当前节点小，去左子树
            v = v->lchild;
    }

    // 跳出循环时：v 已是 NULL（找到空位）；若原树非空，p 正好停在父节点（爹）身上
    BSTree s = (BSTree)malloc(sizeof(BSTNode));  // 在堆上申请新节点，地址存到指针 s 里
    s->key = k;                                 // 给新节点赋关键字
    s->lchild = s->rchild = NULL;               // 新节点的左右孩子先置空

    if (T == NULL)            // 情况1：原树是空树（p 也是 NULL），没有爹，新节点直接当根
        T = s;                // T 是引用(&)，改 T 就是改外面的树根
    else if (k > p->key)      // 情况2：有爹，再和爹比一次大小，k 大挂爹的右边
        p->rchild = s;        // 等号左边是“爹的 rchild 格子”，把新地址写进它的值里
    else                      // k 比爹小，挂爹的左边
        p->lchild = s;        // 把新地址写进“爹的 lchild 格子”的值里

    return 1;                 // 插入成功。地址已经存进树节点字段，p/v/s 随后销毁无影响
}

//按照str[]中的关键字序列 建立二叉排序树
void Creat_BST(BSTree &T,int str[],int n){
    T = NULL; //初始时刻为空树
    int i = 0;
    while(i<n){ //依次将每个关键字插入到二叉排序树中
        BST_Insert_DoublePtr(T,str[i]);
        i++;
    }
}
//相同的节点 插入的顺序不同 那么得到的二叉排序树 也不同
