/* Linear-list coursework reference. ISO C11; build as C, not C++. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int ElemType;
typedef int Status;
enum { ERROR = 0, OK = 1, LIST_INIT_SIZE = 100, LIST_INCREMENT = 10 };

typedef struct {
    ElemType *elem;
    int length;
    int listsize;
} SqList;

typedef struct DuLNode {
    ElemType data;
    struct DuLNode *prior, *next;
} DuLNode, *DuLinkList;

static Status InitList_Sq(SqList *L) {
    L->elem = malloc(LIST_INIT_SIZE * sizeof *L->elem);
    L->length = 0;
    L->listsize = L->elem ? LIST_INIT_SIZE : 0;
    return L->elem ? OK : ERROR;
}

static void DestroyList_Sq(SqList *L) {
    free(L->elem);
    L->elem = NULL;
    L->length = L->listsize = 0;
}

/* i is a 1-based logical position, not an array subscript. */
static Status ListInsert_Sq(SqList *L, int i, ElemType e) {
    if (i < 1 || i > L->length + 1) return ERROR;
    if (L->length == L->listsize) {
        int cap = L->listsize + LIST_INCREMENT;
        ElemType *base = realloc(L->elem, (size_t)cap * sizeof *base);
        if (!base) return ERROR;
        L->elem = base;
        L->listsize = cap;
    }
    for (int j = L->length; j >= i; --j) L->elem[j] = L->elem[j - 1];
    L->elem[i - 1] = e;
    ++L->length;
    return OK;
}

static int LocateElem_Sq(const SqList *L, ElemType e) {
    for (int i = 0; i < L->length; ++i) if (L->elem[i] == e) return i + 1;
    return 0;
}

static Status LoadList_Sq(SqList *L, const ElemType *a, int n) {
    L->length = 0;
    for (int i = 0; i < n; ++i)
        if (!ListInsert_Sq(L, L->length + 1, a[i])) return ERROR;
    return OK;
}

/* Empty circular list: head->next and head->prior both point to head. */
static Status InitList_DuL(DuLinkList *L) {
    *L = malloc(sizeof **L);
    if (!*L) return ERROR;
    (*L)->data = 0;
    (*L)->prior = (*L)->next = *L;
    return OK;
}

static void DestroyList_DuL(DuLinkList *L) {
    DuLNode *p, *next;
    if (!*L) return;
    for (p = (*L)->next; p != *L; p = next) {
        next = p->next;
        free(p);
    }
    free(*L);
    *L = NULL;
}

static Status ListInsertBefore_DuL(DuLNode *p, ElemType e) {
    DuLNode *s = malloc(sizeof *s);
    if (!s) return ERROR;
    s->data = e;
    s->prior = p->prior;
    s->next = p;
    p->prior->next = s;
    p->prior = s;
    return OK;
}

static void ListDeleteNode_DuL(DuLNode *p) {
    p->prior->next = p->next;
    p->next->prior = p->prior;
    free(p);
}

static Status BuildList_DuL(const SqList *S, DuLinkList *L) {
    if (!InitList_DuL(L)) return ERROR;
    for (int i = 0; i < S->length; ++i) {
        if (!ListInsertBefore_DuL(*L, S->elem[i])) {
            DestroyList_DuL(L);
            return ERROR;
        }
    }
    return OK;
}

static const DuLNode *LocateElem_DuL(const DuLNode *L, ElemType e) {
    for (const DuLNode *p = L->next; p != L; p = p->next)
        if (p->data == e) return p;
    return NULL;
}

static void ShowList_Sq(const char *label, const SqList *L) {
    printf("%s [%d]:", label, L->length);
    for (int i = 0; i < L->length; ++i) printf(" %d", L->elem[i]);
    putchar('\n');
}

static void ShowList_DuL(const char *label, const DuLNode *L) {
    printf("%s forward:", label);
    for (const DuLNode *p = L->next; p != L; p = p->next) printf(" %d", p->data);
    printf("\n%s backward:", label);
    for (const DuLNode *p = L->prior; p != L; p = p->prior) printf(" %d", p->data);
    putchar('\n');
}

static int IsPrime(ElemType n) {
    if (n < 2) return 0;
    for (int d = 2; d <= n / d; ++d) if (n % d == 0) return 0;
    return 1;
}

/* 1. Print primes in their original order. */
static void PrintPrimes_Sq(const char *label, const SqList *L) {
    printf("%s:", label);
    for (int i = 0; i < L->length; ++i) if (IsPrime(L->elem[i])) printf(" %d", L->elem[i]);
    putchar('\n');
}

/* 2. Print each distinct common value once. */
static void PrintCommonHex_Sq(const SqList *La, const SqList *Lb) {
    printf("Common hex:");
    for (int i = 0; i < La->length; ++i) {
        ElemType e = La->elem[i];
        if (LocateElem_Sq(Lb, e) && LocateElem_Sq(La, e) == i + 1)
            printf(" %X", (unsigned)e);
    }
    putchar('\n');
}

/* 3. Sort copies supplied by the menu, then merge two sorted lists. */
static void SortList_Sq(SqList *L) {
    for (int i = 1; i < L->length; ++i) {
        ElemType e = L->elem[i];
        int j = i;
        while (j > 0 && L->elem[j - 1] > e) {
            L->elem[j] = L->elem[j - 1];
            --j;
        }
        L->elem[j] = e;
    }
}

static Status MergeList_Sq(const SqList *La, const SqList *Lb, SqList *Lc) {
    int i = 0, j = 0;
    Lc->length = 0;
    while (i < La->length || j < Lb->length) {
        ElemType e;
        if (j == Lb->length || (i < La->length && La->elem[i] <= Lb->elem[j]))
            e = La->elem[i++];
        else e = Lb->elem[j++];
        if (!ListInsert_Sq(Lc, Lc->length + 1, e)) return ERROR;
    }
    return OK;
}

/* 4. Compact survivors without skipping adjacent deletions. */
static void DeleteCommon_Sq(SqList *La, const SqList *Lb) {
    int w = 0;
    for (int r = 0; r < La->length; ++r)
        if (!LocateElem_Sq(Lb, La->elem[r])) La->elem[w++] = La->elem[r];
    La->length = w;
}

/* 5. Count the first occurrence of each common value. */
static int CountCommon_DuL(const DuLNode *L1, const DuLNode *L2) {
    int count = 0;
    for (const DuLNode *p = L1->next; p != L1; p = p->next)
        if (LocateElem_DuL(L2, p->data) && LocateElem_DuL(L1, p->data) == p) ++count;
    return count;
}

/* 6. Append first occurrences; do not reuse source nodes. */
static Status MergeUnique_DuL(const DuLNode *L1, const DuLNode *L2, DuLinkList *L3) {
    const DuLNode *input[2] = { L1, L2 };
    if (!InitList_DuL(L3)) return ERROR;
    for (int i = 0; i < 2; ++i) {
        for (const DuLNode *p = input[i]->next; p != input[i]; p = p->next) {
            if (!LocateElem_DuL(*L3, p->data) && !ListInsertBefore_DuL(*L3, p->data)) {
                DestroyList_DuL(L3);
                return ERROR;
            }
        }
    }
    return OK;
}

/* 7. Preserve the successor before freeing the current node. */
static void DeleteBoth_DuL(DuLinkList L1, const DuLNode *L2, const DuLNode *L3) {
    for (DuLNode *p = L1->next, *next; p != L1; p = next) {
        next = p->next;
        if (LocateElem_DuL(L2, p->data) && LocateElem_DuL(L3, p->data))
            ListDeleteNode_DuL(p);
    }
}

static void FixedInput(ElemType *a, int *n, ElemType *b, int *m) {
    static const ElemType a0[] = {11, 12, 11, 16, 17, 19};
    static const ElemType b0[] = {16, 11, 20, 16, 23, 11, 24};
    memcpy(a, a0, sizeof a0);
    memcpy(b, b0, sizeof b0);
    *n = (int)(sizeof a0 / sizeof *a0);
    *m = (int)(sizeof b0 / sizeof *b0);
}

static void RandomInput(ElemType *a, int *n, ElemType *b, int *m, unsigned seed) {
    srand(seed);
    *n = 4 + rand() % 9;
    *m = 4 + rand() % 9;
    for (int i = 0; i < *n; ++i) a[i] = 10 + rand() % 31;
    for (int i = 0; i < *m; ++i) b[i] = 10 + rand() % 31;
    printf("Seed: %u (reproducible on the same C runtime)\n", seed);
}

static int read_number(const char *prompt, long max, long *out) {
    char line[100], *end;
    fputs(prompt, stdout);
    fflush(stdout);
    if (!fgets(line, sizeof line, stdin)) return -1;
    if (!strchr(line, '\n') && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        return 0;
    }
    errno = 0;
    long x = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || x < 0 || x > max ||
        end[strspn(end, " \t\r\n")] != '\0') return 0;
    *out = x;
    return 1;
}

static Status RunTask(long choice, const ElemType *a, int n, const ElemType *b, int m) {
    SqList La = {0}, Lb = {0}, Lc = {0};
    DuLinkList L1 = NULL, L2 = NULL, L3 = NULL;
    Status ok = ERROR;
    if (!InitList_Sq(&La) || !InitList_Sq(&Lb)) goto done;
    if (!LoadList_Sq(&La, a, n) || !LoadList_Sq(&Lb, b, m)) goto done;
    if (choice == 0 || choice >= 5) {
        if (!BuildList_DuL(&La, &L1) || !BuildList_DuL(&Lb, &L2)) goto done;
    }
    switch (choice) {
        case 0:
            ShowList_Sq("A", &La); ShowList_Sq("B", &Lb);
            ShowList_DuL("L1", L1); ShowList_DuL("L2", L2);
            break;
        case 1: PrintPrimes_Sq("Primes A", &La); PrintPrimes_Sq("Primes B", &Lb); break;
        case 2: PrintCommonHex_Sq(&La, &Lb); break;
        case 3:
            if (!InitList_Sq(&Lc)) goto done;
            SortList_Sq(&La); SortList_Sq(&Lb);
            if (!MergeList_Sq(&La, &Lb, &Lc)) goto done;
            ShowList_Sq("Lc", &Lc);
            break;
        case 4: DeleteCommon_Sq(&La, &Lb); ShowList_Sq("A after removal", &La); break;
        case 5: printf("Distinct common: %d\n", CountCommon_DuL(L1, L2)); break;
        case 6:
        case 7:
            if (!MergeUnique_DuL(L1, L2, &L3)) goto done;
            if (choice == 6) ShowList_DuL("L3", L3);
            else {
                DeleteBoth_DuL(L1, L2, L3);
                ShowList_DuL("L1 after removal", L1);
            }
            break;
    }
    ok = OK;
done:
    DestroyList_DuL(&L3); DestroyList_DuL(&L2); DestroyList_DuL(&L1);
    DestroyList_Sq(&Lc); DestroyList_Sq(&Lb); DestroyList_Sq(&La);
    return ok;
}

int main(void) {
    ElemType a[12], b[12];
    int n, m;
    FixedInput(a, &n, b, &m);
    puts("Linear-list coursework reference: choose 1-7 for the seven tasks.");
    for (;;) {
        long choice;
        int rc = read_number("0 show | 1 primes | 2 common hex | 3 sorted merge | 4 array delete\n"
                             "5 count common | 6 unique merge | 7 list delete | 8 random | 9 reset | 10 exit > ",
                             10, &choice);
        if (rc < 0 || (rc == 1 && choice == 10)) break;
        if (rc == 0) { puts("Enter a menu number from 0 to 10."); continue; }
        if (choice == 8) {
            long seed;
            rc = read_number("Seed (0-32767) > ", 32767, &seed);
            if (rc < 0) break;
            if (rc == 0) { puts("Invalid seed; input unchanged."); continue; }
            RandomInput(a, &n, b, &m, (unsigned)seed);
        } else if (choice == 9) {
            FixedInput(a, &n, b, &m);
            puts("Fixed sample restored.");
        } else if (!RunTask(choice, a, n, b, m)) {
            fputs("Could not allocate list storage.\n", stderr);
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}
