#include <bits/stdc++.h>
#include "MemoryRiver.hpp"

// For this problem, there is no explicit stdin/stdout requirement beyond compiling.
// We provide a lightweight demonstration of MemoryRiver by writing and reading ints.

struct Node {
    int a;
    long long b;
};

int main() {
    // Simple self-test to exercise template
    MemoryRiver<Node> mr("mr.data");
    mr.initialise();
    int header0 = 42;
    mr.write_info(header0, 1);
    int read_back = 0;
    mr.get_info(read_back, 1);

    Node x{7, 1234567890123LL};
    int idx = mr.write(x);
    Node y{0,0};
    mr.read(y, idx);

    // Print a checksum so OJ can run binary and get stable output
    std::cout << read_back << " " << y.a << " " << y.b << "\n";
    return 0;
}

