#include <iostream>
using namespace std;

struct Node{
    int key;
    Node* next;
};

struct List{
    Node* head;
    Node* tail;
};

struct Hashtable{
    int M;
    double LOAD;
    int N;
    List* table;
};

void CreateHashTable(Hashtable& H, int M, double LOAD){
    H.M = M;
    H.N = 0;
    H.LOAD = LOAD;
    H.table = new List[M];
    for(int i = 0; i < M; i++){
        H.table[i].head = nullptr;
        H.table[i].tail = nullptr;
    }
}

int Hash(Hashtable H, int key){
    return ((key % H.M) + H.M) % H.M;
}

Node* CreateNode(int x){
    Node* p = new Node;
    p->key = x;
    p->next = NULL;
    return p;
}

void AddTail(List& L, int x){
    Node * p = CreateNode(x);
    if(L.head == NULL){
        L.head = L.tail = p;
    }else{
        L.tail->next = p;
        L.tail = p;
    }
}

void Add(Hashtable& H, int x) {
    if ((double)(H.N + 1) / H.M > H.LOAD)
        return;
    int h = Hash(H, x);
    AddTail(H.table[h], x);
    H.N++;
}

int Search(Hashtable H, int x) {
    int h = Hash(H, x);
    Node* p = H.table[h].head;
    int dem = 0;
    while (p != nullptr) {
        dem++;
        if (p->key == x)
            return dem;
        p = p->next;
    }
    return -1;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    Hashtable H;
    int M, N;
    double LOAD;
    cin >> M >> LOAD >> N;
    CreateHashTable(H, M, LOAD);
    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        Add(H, x);
    }
    int N2;
    cin >> N2;
    for (int i = 0; i < N2; i++) {
        int x;
        cin >> x;
        int kq = Search(H, x);
        if (kq == -1)
            cout << "KHONG\n";
        else
            cout << kq << "\n";
    }
    return 0;
}