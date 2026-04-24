#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v=0): val(v), next(nullptr) {}
};

struct LinkedList {
    Node* head; // sentinel head for simplicity
    int len;

    LinkedList(): head(new Node()), len(0) {}

    void initialize() {
        int n; if(scanf("%d", &n)!=1) return; 
        int *a = new int[n];
        for(int i=0;i<n;i++) scanf("%d", &a[i]);
        // build list
        Node* cur = head;
        for(int i=0;i<n;i++){
            Node* nd = new Node(a[i]);
            cur->next = nd; cur = nd;
        }
        len = n;
        delete[] a;
    }

    // insert a value x after position i (1-indexed). If i==0, insert at beginning
    void insert(int i, int x) {
        if(i<0 || i>len) return; // out of range ignored
        Node* p = head;
        for(int k=0;k<i;k++) p = p->next; // p at position i
        Node* nd = new Node(x);
        nd->next = p->next;
        p->next = nd;
        len++;
    }

    // delete i-th node (1-indexed)
    void erase(int i) {
        if(i<1 || i>len) return;
        Node* prev = head;
        for(int k=1;k<i;k++) prev = prev->next;
        Node* del = prev->next;
        prev->next = del->next;
        delete del;
        len--;
    }

    // swap odd/even positions pairwise using O(1) extra space
    void swap_pairs() {
        // Use pointer manipulation with sentinel
        Node* prev = head;
        while(prev->next && prev->next->next){
            Node* a = prev->next;
            Node* b = a->next;
            a->next = b->next;
            b->next = a;
            prev->next = b;
            prev = a;
        }
    }

    // move first i nodes backward by x positions (cyclic within first i+x segment)
    // As per example: move first 2 back by 2: [a1 a2 | a3 a4] -> a3 a4 a1 a2 ...
    void moveback(int i, int x) {
        if(i<=0 || x<=0 || i>len) return;
        // We need to move the prefix of length i to after position i+x
        // So the order becomes: [i+1 .. i+x] + [1..i] + [i+x+1 .. end]
        // Precondition says won't exceed; i+x <= len
        if(i + x > len) return; // safety
        Node* prev0 = head;
        Node* first = head->next; // position 1
        if(i==len || x==0) return;
        // Find end of prefix (pos i)
        Node* end_prefix_prev = head; // node at position i-1
        for(int k=1;k<i;k++) end_prefix_prev = end_prefix_prev->next;
        Node* end_prefix = end_prefix_prev->next; // position i
        // Find segment after prefix of length x: positions i+1 .. i+x
        Node* seg_start_prev = end_prefix; // node at i
        Node* seg_end = end_prefix; // will advance x steps
        for(int k=0;k<x;k++) seg_end = seg_end->next; // now at position i+x
        Node* seg_start = end_prefix->next; // i+1
        Node* after_seg = seg_end->next; // i+x+1

        // Connect to form: seg_start..seg_end then prefix then rest
        // head -> first should point to seg_start
        prev0->next = seg_start;
        // prefix end should connect to after_seg
        end_prefix->next = after_seg;
        // seg_end should connect to prefix start
        seg_end->next = first;
    }

    int query(int i) {
        if(i<1 || i>len) return 0; // undefined, but safe
        Node* p = head->next;
        for(int k=1;k<i;k++) p = p->next;
        return p->val;
    }

    void printAll() {
        Node* p = head->next; bool firstout=true;
        while(p){
            if(!firstout) printf(" ");
            firstout=false;
            printf("%d", p->val);
            p = p->next;
        }
        printf("\n");
    }

    void ClearMemory() {
        Node* p = head;
        while(p){
            Node* nxt = p->next;
            delete p;
            p = nxt;
        }
        head = nullptr;
        len = 0;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    LinkedList List;
    int m, op, i, x;
    List.initialize();
    if(scanf("%d", &m)!=1){
        List.ClearMemory();
        return 0;
    }
    while(m--){
        scanf("%d", &op);
        if(op==1){
            scanf("%d%d", &i, &x);
            List.insert(i, x);
        } else if(op==2){
            scanf("%d", &i);
            List.erase(i);
        } else if(op==3){
            List.swap_pairs();
        } else if(op==4){
            scanf("%d%d", &i, &x);
            List.moveback(i, x);
        } else if(op==5){
            scanf("%d", &i);
            printf("%d\n", List.query(i));
        } else if(op==6){
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}
