#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* =====================================================
   1) SPARSE MATRIX
   ===================================================== */
void sparseMatrix() {
    int mat[3][3] = {
        {0,0,3},
        {0,0,0},
        {5,0,0}
    };

    int sparse[10][3];
    int i, j, k = 1;

    /* Matris boyutu */
    sparse[0][0] = 3;
    sparse[0][1] = 3;

    /* 0 olmayan elemanlarý bul */
    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            if(mat[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = mat[i][j];
                k++;
            }
        }
    }

    /* Non-zero eleman sayýsý */
    sparse[0][2] = k - 1;
}

/* =====================================================
   2) TOWER OF HANOI
   ===================================================== */
void hanoi(int n, char from, char aux, char to) {
    if(n == 1) {
        printf("%c -> %c\n", from, to);
        return;
    }

    hanoi(n - 1, from, to, aux);
    printf("%c -> %c\n", from, to);
    hanoi(n - 1, aux, from, to);
}

/* =====================================================
   3) INFIX TO POSTFIX (SHUNTING YARD)
   ===================================================== */
char stack[20];
int top = -1;

/* Operatör önceliði */
int precedence(char c) {
    if(c == '+' || c == '-') return 1;
    if(c == '*' || c == '/') return 2;
    return 0;
}

void infixToPostfix(char infix[]) {
    char postfix[20];
    int i, k = 0;
    char c;

    for(i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if(isalnum(c)) {
            postfix[k++] = c;
        } else {
            while(top != -1 && precedence(stack[top]) >= precedence(c)) {
                postfix[k++] = stack[top--];
            }
            stack[++top] = c;
        }
    }

    while(top != -1)
        postfix[k++] = stack[top--];

    postfix[k] = '\0';
    printf("Postfix: %s\n", postfix);
}

/* =====================================================
   4) MAX HEAP
   ===================================================== */
void heapify(int a[], int n, int i) {
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;
    int temp;

    if(left < n && a[left] > a[largest])
        largest = left;

    if(right < n && a[right] > a[largest])
        largest = right;

    if(largest != i) {
        temp = a[i];
        a[i] = a[largest];
        a[largest] = temp;
        heapify(a, n, largest);
    }
}

/* =====================================================
   5) DOUBLY LINKED LIST (STRUCT)
   ===================================================== */
struct DNode {
    int data;
    struct DNode *prev;
    struct DNode *next;
};

/* =====================================================
   6) CIRCULAR LINKED LIST (STRUCT)
   ===================================================== */
struct CNode {
    int data;
    struct CNode *next;
};

/* =====================================================
   7) ARRAY INSERT - DELETE
   ===================================================== */
void arrayOps() {
    int arr[10] = {1,2,3,4,5};
    int n = 5;
    int pos = 2;
    int val = 99;
    int i;

    /* Ekleme */
    for(i = n; i > pos; i--)
        arr[i] = arr[i - 1];

    arr[pos] = val;
    n++;

    /* Silme */
    for(i = pos; i < n - 1; i++)
        arr[i] = arr[i + 1];

    n--;
}

/* =====================================================
   8) GRAPH - CLUSTER (CONNECTED COMPONENTS)
   ===================================================== */
int graph[5][5] = {
    {0,1,0,0,0},
    {1,0,1,0,0},
    {0,1,0,0,0},
    {0,0,0,0,1},
    {0,0,0,1,0}
};

int visited[5] = {0};

void dfsCluster(int v) {
    int i;
    visited[v] = 1;

    for(i = 0; i < 5; i++) {
        if(graph[v][i] && !visited[i])
            dfsCluster(i);
    }
}

/* =====================================================
   9) DFS & BFS
   ===================================================== */
void DFS(int v) {
    int i;
    visited[v] = 1;

    for(i = 0; i < 5; i++) {
        if(graph[v][i] && !visited[i])
            DFS(i);
    }
}

void BFS(int start) {
    int queue[10];
    int front = 0, rear = 0;
    int i, v;

    visited[start] = 1;
    queue[rear++] = start;

    while(front < rear) {
        v = queue[front++];

        for(i = 0; i < 5; i++) {
            if(graph[v][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

/* =====================================================
   10) TREE USING ARRAY
   ===================================================== */
void treeArray() {
    int tree[7] = {1,2,3,4,5,6,7};
    int i;

    for(i = 0; i < 7; i++)
        printf("%d ", tree[i]);

    printf("\n");
}

/* =====================================================
   MAIN
   ===================================================== */
int main() {
    int heap[] = {4,10,3,5,1};
    int i;

    sparseMatrix();
    hanoi(3, 'A', 'B', 'C');
    infixToPostfix("A+B*C");

    /* Heap oluþturma */
    for(i = 5/2 - 1; i >= 0; i--)
        heapify(heap, 5, i);

    arrayOps();

    /* Cluster sayýmý */
    for(i = 0; i < 5; i++)
        if(!visited[i])
            dfsCluster(i);

    treeArray();

    return 0;
}

