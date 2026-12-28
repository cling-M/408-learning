#include "./head.h"
/*
折半查找 又称为二分查找 仅适用于有序的顺序表
*/
typedef struct //查找表的数据结构(顺序表)
{
    ElemType *elem; //动态数组基址
    int TableLen;  //表的长度
}SSTable;

//折半查找 基于升序排列
int Binary_Search(SSTable L,ElemType key){
    int low = 0,high = L.TableLen - 1,mid;
    while(low <= high){
        mid = (low+high)/2;  //取中间位置
        if(L.elem[mid] == key)
            return mid;   //查找成功则返回所在位置
        else if(L.elem[mid] > key)
            high = mid -1;  //从前半部分继续查找
        else
            low = mid +1;  //从后半部分继续查找
    } 
    return -1;   //查找失败 返回-1
}

//折半查找 不可能基于链表实现 顺序表有随机访问的特性，链表没有
/*
折半查找判定树的构造
    当low和high之间有奇数个元素 则 mid分割之后 左右两部分元素个数相等
    当low个high之间有偶数个元素 则 mid分割之后 做吧怒愤比右半部分少一个元素
    所以 折半查找判定树中，若mid = [(low + high)/2],则对于任何一个节点 必有 右子树节点 - 左子树节点 = 0或1
特性：
    所以 折半查找判定树 一定是平衡二叉树 只有最下一层是不满的 h = log2(n+1) //不包含失败节点 
    查找成功和失败的ASL都是小于h的 所以时间复杂度也小于log2(n) 所以是比普通的顺序查找 快很多的
    按照左中右 满足二叉排序树 失败节点有N+1个(等于成功节点的空链域的数量)
*/