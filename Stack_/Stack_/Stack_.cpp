#include <iostream>

#include <string>
#include <vector>
#include <stack>

//Helper struct for the hanoi problem
struct Task {
    bool isMove;
    int n;
    char src, dst, helper;
};

//Task for the Hanoi towers
void hanoi(int n, char source, char target, char helper) {
    
    std::stack<Task> st;
    st.push({ false, n, source, target, helper });

    while (!st.empty()) {
        Task t = st.top();
        st.pop();

        if (t.isMove) {
            std::cout << "Move disk " << t.n << " from " << t.src << " to " << t.dst << "\n";
        }
        else {
            if (t.n == 0) {
                continue;
            }
            st.push({ false, t.n - 1, t.helper, t.dst, t.src });
            st.push({ true, t.n, t.src, t.dst, 0 });
            st.push({ false, t.n - 1, t.src, t.helper, t.dst });
        }
    }
}

//Additional things for the merge and quick sort tasks
void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

struct Range {
    int lo;
    int hi;
};

int partition(std::vector<int>& a, int lo, int hi) {
    int mid = lo + (hi - lo) / 2;
    swapInts(a[mid], a[hi]);
    int pivot = a[hi];
    int i = lo;

    for (int j = lo; j < hi; ++j) {
        if (a[j] < pivot) {
            swapInts(a[i], a[j]);
            ++i;
        }
    }
    swapInts(a[i], a[hi]);
    return i;
}

void quickSortIterative(std::vector<int>& a) {
    if (a.size() < 2) {
        return;
    }
    std::stack<Range> st;
    Range first = { 0, (int)a.size() - 1 };

    st.push(first);

    while (!st.empty()) {
        Range cur = st.top();
        st.pop();

        if (cur.lo >= cur.hi) {
            continue;
        }

        int p = partition(a, cur.lo, cur.hi);

        Range left = { cur.lo, p - 1 };
        Range right = { p + 1, cur.hi };

        if (p - cur.lo > cur.hi - p) {
            st.push(left);
            st.push(right);
        }
        else {
            st.push(right);
            st.push(left);
        }
    }
}

//Merge sort
void merge(std::vector<int>& a, std::vector<int>& tmp, int l, int m, int r) {
    int i = l; 
    int j = m + 1;
    int k = l;

    while (i <= m && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k] = a[i];
            ++i;
        }
        else {
            tmp[k] = a[j];
            ++j;
        }
        ++k;
    }

    while (i <= m) {
        tmp[k] = a[i];
        ++i;
        ++k;
    }

    while (j <= r) {
        tmp[k] = a[j];
        ++j;
        ++k;
    }

    for (k = l; k <= r; ++k) {
        a[k] = tmp[k];
    }
}

struct Frame {
    int l;
    int r;
    bool ready;
};

void MergeSortIterative(std::vector<int>& a) {
    if (a.size() < 2) {
        return;
    }

    std::vector<int> tmp(a.size());

    std::stack<Frame> st;
    Frame first = { 0, (int)a.size() - 1, false };
    st.push(first);

    while (!st.empty()) {
        Frame f = st.top();
        st.pop();
        if (f.l >= f.r) {
            continue;
        }
        int m = f.l + (f.r - f.l) / 2;
        if (!f.ready) {
            Frame self = { f.l, f.r, true };
            Frame right = { m + 1,  f.r, false };
            Frame left = { f.l, m, false };

            st.push(self);
            st.push(right);
            st.push(left);
        }
        else {
            merge(a, tmp, f.l, m, f.r);
        }
    }

}

//Task for double parentheses
void printDoubleParentheses(const std::string& s) {
    int n = s.size();
    std::stack<int> st;
    int lastOpen = -1;

    for (int i = 0; i < n; ++i) {
        if (s[i] == '(') {
            st.push(i);
        }
        else if (s[i] == ')') {
            int open = st.top();
            st.pop();
            if (s[i - 1] == ')' && lastOpen == open + 1) {
                std::cout << "Double parentheses at: " << open << " and: " << i << "\n";
            }
            lastOpen = open;
        }
    }
}

void printVector(std::vector<int>& a) {
    for (int i = 0; i < a.size(); ++i) {
        std::cout << a[i] << " ";
    }
    std::cout << "\n";
}

int main()
{
    std::cout << "Hanoi: " << "\n";
    hanoi(2, 'A', 'C', 'B');

    std::vector<int> a = { 9, 23, 4, 6, 17, 5 };
    quickSortIterative(a);
    std::cout << "Quick sort: ";
    printVector(a);

    std::vector<int> b = { 2, 4, 9, 3, 7, 20, 17 };
    MergeSortIterative(b);
    std::cout << "Merge sort: ";
    printVector(b);

    std::cout << "Double parentheses in ((x+y)+((z))):\n";
    printDoubleParentheses("((x+y)+((z)))");
}
