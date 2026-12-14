#define main coursework_main
#include "linear_list.c"
#undef main
#include <assert.h>
static void check_ring(DuLinkList L,const int *a,int n) {
    DuLNode *p=L->next, *q=L->prior;
    for(int i=0;i<n;++i) {
        assert(p!=L && q!=L && p->data==a[i] && q->data==a[n-1-i]);
        assert(p->next->prior==p && q->prior->next==q);
        p=p->next; q=q->prior;
    }
    assert(p==L && q==L);
}
static void scenario(const int *a,int n,const int *b,int m,const int *keep,int k) {
    SqList A={0},B={0};
    DuLinkList L1=NULL,L2=NULL,L3=NULL;
    assert(InitList_Sq(&A)&&InitList_Sq(&B));
    assert(LoadList_Sq(&A,a,n)&&LoadList_Sq(&B,b,m));
    assert(BuildList_DuL(&A,&L1)&&BuildList_DuL(&B,&L2)&&MergeUnique_DuL(L1,L2,&L3));
    DeleteBoth_DuL(L1,L2,L3);
    check_ring(L1,keep,k);
    check_ring(L2,b,m);
    DeleteCommon_Sq(&A,&B);
    assert(A.length==k);
    for(int i=0;i<k;++i) assert(A.elem[i]==keep[i]);
    DestroyList_DuL(&L3);DestroyList_DuL(&L2);DestroyList_DuL(&L1);
    DestroyList_Sq(&B);DestroyList_Sq(&A);
}
int main(void) {
    static const int a[]={11,11}, b[]={11}, c[]={11,13,17}, d[]={11,17}, e[]={13};
    SqList test={0};
    scenario(a,2,b,1,NULL,0);
    scenario(c,3,d,2,e,1);
    scenario(NULL,0,NULL,0,NULL,0);
    scenario(c,3,NULL,0,c,3);
    scenario(a,2,d+1,1,a,2);
    assert(InitList_Sq(&test));
    assert(!ListInsert_Sq(&test,0,14));
    for(int i=0;i<121;++i) assert(ListInsert_Sq(&test,i+1,i));
    assert(test.length==121 && test.listsize>=121);
    assert(ListInsert_Sq(&test,1,125) && test.elem[0]==125 && test.elem[121]==120);
    DestroyList_Sq(&test);
    puts("Edge checks passed: empty, delete all, delete first and last, no matches, resize, insert at front.");
    return 0;
}
