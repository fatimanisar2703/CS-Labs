#include <iostream>
using namespace std;

struct Operation {
    char sym;
    int  operand;
};

// Operation Stack
class OpStack {
    int* data;
    int topIdx;
    int capacity;
public:
    OpStack(int cap) : topIdx(-1), capacity(cap) { data = new int[cap > 0 ? cap : 1]; }
    ~OpStack() { delete[] data; }
    void push(int opIndex) { data[++topIdx] = opIndex; }
    void pop() { topIdx--; }
    int  size() const { return topIdx + 1; }
    int  at(int i) const { return data[i]; }   // i = 0 is bottom of stack
};

Operation* ops;
int numOps;
long long target, Mmax;
int K;
long long startValue;
long long solutions = 0;

// Applies operation; returns false if the operation is invalid (e.g. /0)
bool apply(long long v, const Operation& o, long long& result) {
    if (o.sym == '+') result = v + o.operand;
    else if (o.sym == '-') result = v - o.operand;
    else if (o.sym == '*') result = v * o.operand;
    else if (o.sym == '/') {
        if (o.operand == 0) return false;
        result = v / o.operand;          // integer division
    } else return false;
    return true;
}

void printSolution(OpStack& st) {
    solutions++;
    cout << "Solution " << solutions << " (" << st.size() << " ops): ";
    if (st.size() == 0) cout << "(no operations needed)";
    long long v = startValue;
    cout << v;
    for (int i = 0; i < st.size(); i++) {
        const Operation& o = ops[st.at(i)];
        long long nv;
        apply(v, o, nv);
        cout << " --(" << o.sym << o.operand << ")--> " << nv;
        v = nv;
    }
    cout << "\n";
}

void search(long long cur, int depth, OpStack& st) {
    if (cur == target) printSolution(st);   // record, but keep exploring (<= K ops)
    if (depth == K) return;                 // operation budget exhausted

    for (int i = 0; i < numOps; i++) {
        long long next;
        if (!apply(cur, ops[i], next)) continue;
        // Pruning: intermediate value must stay within [0, Mmax]
        if (next < 0 || next > Mmax) continue;

        st.push(i);                         // do
        search(next, depth + 1, st);        // recurse
        st.pop();                           // undo
    }
}

int main() {
    cout << "Enter start state S_start: ";
    cin >> startValue;
    cout << "Enter target state S_target: ";
    cin >> target;
    cout << "Enter maximum number of operations K: ";
    cin >> K;
    cout << "Enter overflow bound M_max: ";
    cin >> Mmax;
    cout << "Enter number of allowed operations: ";
    cin >> numOps;

    ops = new Operation[numOps > 0 ? numOps : 1];
    cout << "Enter each operation as: <symbol> <number>   (symbols: + - * /), e.g. + 3\n";
    for (int i = 0; i < numOps; i++) {
        cout << "Operation " << i + 1 << ": ";
        cin >> ops[i].sym >> ops[i].operand;
    }

    if (startValue < 0 || startValue > Mmax) {
        cout << "Start state is outside the allowed range [0, " << Mmax << "].\n";
        delete[] ops;
        return 0;
    }

    OpStack st(K);
    cout << "\nSequences of at most " << K << " operations from " << startValue
         << " to " << target << ":\n";
    search(startValue, 0, st);
    if (solutions == 0) cout << "No valid sequence exists.\n";
    else cout << "\nTotal sequences found: " << solutions << "\n";

    delete[] ops;
    return 0;
}