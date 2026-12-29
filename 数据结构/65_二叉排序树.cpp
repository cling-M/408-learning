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
查找效率分析
*/
typedef struct BSTNode
{
    ElemType key;
    struct BSTNode *lchind,*rchild;
}BSTNode,*BSTree;

//二叉排序树的查找 非递归方式 最坏空间复杂度是O(1)
BSTNode *BST_Search(BSTree T,ElemType key){
    while(T != NULL && key != T->key){ //若树空或等于根节点的值 则结束该循环
        if(key < T->key) T = T->lchind; //小于 则在左子树上找
        else T = T->rchild; //大于就在左子树上找
    }
    return T;
}

//基于二叉排序树的特性 可以用递归的方式 实现二叉排序树的查找 最坏空间复杂度是O(h)
BSTNode *BST_Search_dg(BSTree T,ElemType key){
    if(T == NULL) return NULL;
    if(T->key == key) return T;
    else if(key > T->key) return BST_Search_dg(T->rchild,key);
    else return BST_Search_dg(T->lchind,key);
}

//在二叉排序树插入关键字为k的新节点(递归实现) 最坏空间复杂度是O(h)
int BST_Inster_dg(BSTree &T,ElemType k){
    if(T == NULL){
        T = (BSTree)malloc(sizeof(BSTNode));
        T->key = k;
        T->lchind = T->rchild = NULL;
        return 1;   //返回1 插入成功
    }else if(k == T->key)
        return 0; //树中存在相同关键字的节点 插入失败
    else if(k > T->key)
        BST_Inster_dg(T->rchild,k); //插入到右子树
    else
        BST_Inster_dg(T->rchild,k);//插入到 左子树
}
