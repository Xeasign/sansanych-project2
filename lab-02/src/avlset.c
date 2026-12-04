#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct node {
    int32_t key;
    uint32_t size;
    uint32_t height;
    int64_t sum;
    struct node*left;
    struct node*right;
} node;

struct AvlSet {
    node*root;
};

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

static void update_node(struct node *node)
{
    if(node->right!=NULL&&node->left!=NULL)
    {
        node->sum=node->key+node->left->sum+node->right->sum;
        node->size=node->left->size+node->right->size+1;
        node->height=node->right->height > node->left->height ? node->right->height+1 : node->left->height+1;
        return;
    }
    if(node->right==NULL&&node->left!=NULL)
    {
        node->sum=node->key+node->left->sum;
        node->size=node->left->size+1;
        node->height=node->left->height+1;
        return;
    }
    if(node->right!=NULL&&node->left==NULL)
    {
        node->sum=node->key+node->right->sum;
        node->size=node->right->size+1;
        node->height=node->right->height+1;
        return;
    }
    else
    {
        node->size=1;
        node->height=1;
        node->sum=node->key;
        return;
    }
}

static void tree_clear(struct node *root)
{
    if(root==NULL)
    return;
    tree_clear(root->left);
    tree_clear(root->right);
    free(root);
}

void avlset_clear(AvlSet *set) {
    if(!set)
    return;
    tree_clear(set->root);
    set->root=NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

static int32_t height(struct node *n)
{
    return n ? n->height : 0;
}

static struct node *rebalance(struct node *a)
{
    if (height(a->right) - height(a->left) > 1)
    {
        struct node *b = a->right;

        if (height(b->left) > height(b->right))
        {
            struct node *c = b->left;
            b->left = c->right;
            c->right = b;
            update_node(b);
            update_node(c);
            b = c;
        }

        a->right = b->left;
        b->left = a;
        update_node(a);
        update_node(b);
        return b;
    }

    if (height(a->left) - height(a->right) > 1)
    {
        struct node *b = a->left;

        if (height(b->right) > height(b->left))
        {
            struct node *c = b->right;
            b->right = c->left;
            c->left = b;
            update_node(b);
            update_node(c);
            b = c;
        }

        a->left = b->right;
        b->right = a;
        update_node(a);
        update_node(b);
        return b;
    }

    update_node(a);
    return a;
}


static struct node *avl_insert(
    struct node *root,
    int32_t key
)
{
    struct node *a;
    if(root==NULL)
    {
        a=malloc(sizeof(struct node));
        if (a == NULL) 
        {
            fputs("out of memory\n",stderr);
            exit(EXIT_FAILURE);
        }
        a->left=NULL;
        a->right=NULL;
        a->key=key;
        update_node(a);
        return a;
    }
    if(key==root->key)
    return root;
    if(key<root->key)
    {
        root->left=avl_insert(root->left,key);
    }
    if(key>root->key)
    {
        root->right=avl_insert(root->right,key);
    }
    return rebalance(root);
}

void avlset_insert(AvlSet *set, int32_t key) {
    set->root=avl_insert(set->root,key);
}

static struct node *bst_next(struct node *root, int32_t key)
{
    if (root==NULL)
        return NULL;
    if (root->key>key)
    {
        struct node *r = bst_next(root->left,key);
        if (r!=NULL)
            return r;
        return root;
    }
    return bst_next(root->right,key);
}

static struct node *avl_delete(
    struct node *root,
    int32_t key
)
{
    if(root==NULL)
    return NULL;
    if(root->key==key)
    {
        if(root->left==NULL&&root->right==NULL)
        {
            free(root);
            return NULL;
        }
        if(root->right==NULL&&root->left!=NULL)
        {
            struct node*left=root->left;
            free(root);
            return left;
        }
        if(root->left==NULL&&root->right!=NULL)
        {
            struct node*right=root->right;
            free(root);
            return right;
        }
        else
        {
            struct node *next=bst_next(root,root->key);
            int32_t nextkey=next->key;
            root->key=nextkey;
            root->right=avl_delete(root->right,nextkey);
            return rebalance(root);
        }
    }
    if(key<root->key)
    {
        root->left=avl_delete(root->left,key);
    }
    if(key>root->key)
    {
        root->right=avl_delete(root->right,key);
    }
    return rebalance(root);
}

void avlset_delete(AvlSet *set, int32_t key) {
    set->root=avl_delete(set->root,key);
}

static struct node *bst_find(
    struct node *root,
    int32_t key
)
{
    if(root==NULL)
    return NULL;
    while(1)
    {
        if(key==root->key)
        return root;
        if(key<root->key)
        {
            if(root->left==NULL)
            return NULL;
            root=root->left;
        }
        else
        {
            if(root->right==NULL)
            return NULL;
            root=root->right;
        }
    }
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    return bst_find(set->root,key)==NULL?0:1;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    struct node *next=bst_next(set->root,key);
    if(next==NULL)
    return 0;
    else
    {
        *result=next->key;
        return 1;
    }
}

static struct node *bst_prev(struct node *root, int32_t key)
{
    if (root==NULL)
        return NULL;
    if (root->key<key)
    {
        struct node *r = bst_prev(root->right,key);
        if (r!=NULL)
            return r;
        return root;
    }
    return bst_prev(root->left,key);
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    struct node *prev=bst_prev(set->root,key);
    if(prev==NULL)
    return 0;
    else
    {
        *result=prev->key;
        return 1;
    }
}

static struct node *avl_kth(struct node*root,uint32_t k)
{
    uint32_t t=0;
    while(root!=NULL)
    {
        uint32_t left_size=root->left ? root->left->size : 0;
        if(k==t+left_size)
        return root;
        if(k<t+left_size)
        root=root->left;
        else
        {
            t+=left_size+1;
            root=root->right;
        }
    }
    return NULL;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    struct node *res=avl_kth(set->root,k);
    if(res==NULL)
    return 0;
    *result=res->key;
    return 1;
}

static uint32_t bst_find_rank(
    struct node *root,
    int32_t key
)
{
    uint32_t t=0;
    if(root==NULL)
    return t;
    while(1)
    {
        uint32_t left_size=root->left ? root->left->size : 0;
        if(key==root->key)
        {
            t+=left_size;
            return t;
        }
        if(key<root->key)
        {
            if(root->left==NULL)
            return t;
            root=root->left;
        }
        else
        {
            t+=left_size+1;
            if(root->right==NULL)
            return t;
            root=root->right;
        }
    }
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    return bst_find_rank(set->root,key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (left>right)
    return 0;
    uint32_t count=bst_find_rank(set->root, right)-bst_find_rank(set->root, left);
    if (bst_find(set->root, right)!=NULL)
    count++;
    return count;
}

static int64_t bst_find_sum(
    struct node *root,
    int32_t key
)
{
    int64_t t=0;
    if(root==NULL)
    return t;
    while(1)
    {
        int64_t left_sum=root->left ? root->left->sum : 0;
        if(key==root->key)
        {
            t+=left_sum;
            return t;
        }
        if(key<root->key)
        {
            if(root->left==NULL)
            return t;
            root=root->left;
        }
        else
        {
            t+=left_sum+root->key;
            if(root->right==NULL)
            return t;
            root=root->right;
        }
    }
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    if (left>right)
    return 0;
    int64_t count=bst_find_sum(set->root, right)-bst_find_sum(set->root, left);
    if (bst_find(set->root, right)!=NULL)
    count+=right;
    return count;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
