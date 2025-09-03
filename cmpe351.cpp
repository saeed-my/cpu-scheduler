/* This is code developed by <Saeed Musa> */
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

struct Proc{
    int bt, pr, qid, wt;
    Proc* next;
};

struct Q{
    int id; Proc* head; Proc* tail; Q* next;
};

Q* get(Q*& head, int id) {
    Q* cur = head;
    while (cur) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    Q* nq = new Q{ id, 0, 0, head };
    head = nq;
    return nq;
}

void simulateFCFSOrder(Proc* head, int algoID, int qid, ofstream& out) {
    int time = 0, sum = 0, cnt = 0;
    Proc* p = head;
    out << qid << ":" << algoID << ":";
    cout << qid << ":" << algoID << ":";
    while (p) {
        p->wt = time;
        out << p->wt << ":";
        cout << p->wt << ":";
        sum += p->wt;
        time += p->bt;
        p = p->next;
        cnt++;
    }
    double awt = cnt ? (double)sum / cnt : 0;
    out << awt << "\n";
    cout << awt << "\n";
}

void fcfs(Q* q, ofstream& out) {
    simulateFCFSOrder(q->head, 1, q->id, out);
}

void sjf(Q* q, ofstream& out) {
    Proc* sorted = 0;
    for (Proc* p = q->head; p; p = p->next) {
        Proc* cp = new Proc{ p->bt, p->pr, p->qid, 0, 0 };
        if (!sorted || cp->bt < sorted->bt) {
            cp->next = sorted;
            sorted = cp;
        }
        else {
            Proc* c = sorted;
            while (c->next && c->next->bt <= cp->bt) c = c->next;
            cp->next = c->next;
            c->next = cp;
        }
    }
    simulateFCFSOrder(sorted, 2, q->id, out);
}

void prio(Q* q, ofstream& out) {
    Proc* sorted = 0;
    for (Proc* p = q->head; p; p = p->next) {
        Proc* cp = new Proc{ p->bt, p->pr, p->qid, 0, 0 };
        if (!sorted || cp->pr < sorted->pr) {
            cp->next = sorted;
            sorted = cp;
        }
        else {
            Proc* c = sorted;
            while (c->next && c->next->pr <= cp->pr) c = c->next;
            cp->next = c->next;
            c->next = cp;
        }
    }
    simulateFCFSOrder(sorted, 3, q->id, out);
}

int main(int argc, char* argv[]) {
    ifstream in(argv[1]);
    ofstream out(argv[2]);
    Q* head = 0;
    string line;
    while (getline(in, line)) {
        int bt, pr, qid;
        char s1, s2;
        istringstream ss(line);
        if (!(ss >> bt >> s1 >> pr >> s2 >> qid) || s1 != ':' || s2 != ':') continue;
        Proc* p = new Proc{ bt, pr, qid, 0, 0 };
        Q* q = get(head, qid);
        if (!q->head) q->head = q->tail = p;
        else {
            q->tail->next = p;
            q->tail = p;
        }
    }

    for (Q* q = head; q; q = q->next) {
        fcfs(q, out);
        sjf(q, out);
        prio(q, out);
    }

    return 0;
}


