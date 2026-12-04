#include <stdio.h>
#include "avl.h"


int max2(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int min2(int a, int b) {
    if (a < b) {
        return a;
    }
    return b;
}

int max3(int a, int b, int c) {
    return max2(max2(a, b), c);
}

int min3(int a, int b, int c) {
    return min2(min2(a, b), c);
}

int getbalance(const CrashNode *node) {
    if (node==NULL) {
        return 0 ;
    }
    return getheight(node->left) - getheight(node->right) ;
}

CrashNode *rotateLeft(CrashNode *a) {
    CrashNode *pivot = a->right;
    int eq_a = a->balance;
    int eq_p = pivot->balance;
    
    a->right = pivot->left;
    pivot->left = a;

    a->balance = eq_a - max2(eq_p, 0) - 1;
    pivot->balance = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    return pivot;
}

CrashNode* rotate_right(CrashNode *a) {
    CrashNode *pivot = a->left ;
    int eq_a = a->balance ;
    int eq_p = pivot->balance ;

    a->left = pivot->right ;
    pivot->right = a ;

    a->balance = eq_a - min2(eq_p,0) + 1;
    pivot->balance = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1) ;

    return pivot ;

}

CrashNode *doubleRotateLeft(CrashNode *a) {
    a->right = rotateRight(a->right);
    return rotateLeft(a);
}

CrashNode *doubleRotateRight(CrashNode *a) {
    a->left = rotateLeft(a->left);
    return rotateRight(a);
}
