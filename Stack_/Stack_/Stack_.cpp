#include <iostream>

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

int main()
{
    std::cout << "Hello World!\n";
}
