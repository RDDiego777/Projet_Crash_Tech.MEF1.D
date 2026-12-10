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

CrashNode *rotate_left(CrashNode *a) {
    CrashNode *pivot = a->right;
    int eq_a = a->balance;
    int eq_p = pivot->balance;

    a->right = pivot->left;
    pivot->left = a;

    a->balance = eq_a - max2(eq_p, 0) - 1;
    pivot->balance = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    return pivot;
}

CrashNode *rotate_right(CrashNode *a) {
    CrashNode *pivot = a->left;
    int eq_a = a->balance;
    int eq_p = pivot->balance;

    a->left = pivot->right;
    pivot->right = a;

    a->balance = eq_a - min2(eq_p, 0) + 1;
    pivot->balance = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    return pivot;
}

CrashNode *double_rotate_left(CrashNode *a) {
    a->right = rotate_right(a->right);
    return rotate_left(a);
}

CrashNode *double_rotate_right(CrashNode *a) {
    a->left = rotate_left(a->left);
    return rotate_right(a);
}

CrashNode *balance(CrashNode *a) {
    if (a == NULL) {
        return NULL;
    }
    if (a->balance >= 2) {
        if (a->right->balance >= 0) {
            return rotate_left(a);
        } else {
            return double_rotate_left(a);
        }
    }
    else if (a->balance <= -2) {
        if (a->left->balance <= 0) {
            return rotate_right(a);
        } else {
            return double_rotate_right(a);
        }
    }
    return a;
}

void free_avl(CrashNode *root) {
    if (root == NULL) {
        return;
    }

    free_avl(root->left);
    free_avl(root->right);

    VehicleNode *veh = root->vehicles;
    VehicleNode *tmp_veh;
    while (veh != NULL) {
        VictimNode *vic = veh->victims;
        VictimNode *tmp_vic;
        while (vic != NULL) {
            tmp_vic = vic->next;
            free(vic);
            vic = tmp_vic;
        }
        tmp_veh = veh->next;
        free(veh);
        veh = tmp_veh;
    }

    free(root);
}
