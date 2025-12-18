#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct parcel {
    int tracking_id;
    char sender[50];
    char receiver[50];
    float weight;
    int priority;
    struct parcel* next;
};

struct parcel* top = NULL;
// 1
void add() {
    struct parcel* n = (struct parcel*)malloc(sizeof(struct parcel));
    printf("id: "); 
    scanf("%d", &n->tracking_id); getchar();
    printf("sender: ");
    fgets(n->sender, 50, stdin); n->sender[strcspn(n->sender, "\n")] = 0;
    printf("receiver: ");
    fgets(n->receiver, 50, stdin); n->receiver[strcspn(n->receiver, "\n")] = 0;
    printf("weight: ");
    scanf("%f", &n->weight);
    printf("priority (1=H, 2=M, 3=L): ");
    scanf("%d", &n->priority);
    n->next = NULL;

    if (!top || n->priority < top->priority) {
        n->next = top; top = n;
    } else {
        struct parcel* p = top;
        while (p->next && p->next->priority <= n->priority) p = p->next;
        n->next = p->next; p->next = n;
    }
    printf("added!\n");
}
// 2
void dispatch() {
    if (!top) { printf("none to dispatch!\n"); return; }
    struct parcel* p = top; top = top->next;
    printf("dispatching:\nid:%d\nsender:%s\nreceiver:%s\nweight:%.2f\npriority:%d\n",
           p->tracking_id, p->sender, p->receiver, p->weight, p->priority);
    free(p);
}
// 3
void view() {
    if (!top) {
        printf("no parcel.\n");
        return; 
    }
    printf("next:\nid:%d\nsender:%s\nreceiver:%s\nweight:%.2f\npriority:%d\n",
           top->tracking_id, top->sender, top->receiver, top->weight, top->priority);
}
// 4
void display() {
    struct parcel* p = top;
    if (!p) { printf("none to show.\n"); return; }
    printf("all parcels:\n");
    while (p) {
        printf("\nid:%d\nsender:%s\nreceiver:%s\nweight:%.2f\npriority:%d\n",
               p->tracking_id, p->sender, p->receiver, p->weight, p->priority);
        p = p->next;
    }
}
// 5
void count() {
    int h = 0, m = 0, l = 0;
    struct parcel* p = top;
    while (p) {
        if (p->priority == 1) h++;
        else if (p->priority == 2) m++;
        else if (p->priority == 3) l++;
        p = p->next;
    }
    printf("count:\nhigh:%d\nmedium:%d\nlow:%d\n", h, m, l);
}
// 6
void search() {
    int id; printf("track id: "); scanf("%d", &id);
    struct parcel* p = top;
    while (p) {
        if (p->tracking_id == id) {
            printf("found:\nid:%d\nsender:%s\nreceiver:%s\nweight:%.2f\npriority:%d\n",
                   p->tracking_id, p->sender, p->receiver, p->weight, p->priority);
            return;
        }
        p = p->next;
    }
    printf("not found.\n");
}
// 7
void clear() {
    struct parcel* p;
    while (top) {
        p = top; top = top->next; free(p);
    }
}

int main() {
    int c;
    do {
        printf("\n1.add 2.dispatch 3.view 4.display 5.count 6.search 7.exit\nchoose: ");
        scanf("%d", &c);
        switch (c) {
            case 1: add(); break;
            case 2: dispatch(); break;
            case 3: view(); break;
            case 4: display(); break;
            case 5: count(); break;
            case 6: search(); break;
            case 7: clear(); printf("bye!\n"); break;
            default: printf("invalid\n");
        }
    } while (c != 7);
    return 0;
}
