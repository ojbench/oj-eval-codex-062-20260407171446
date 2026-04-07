// MemoryRiver.hpp - file-based storage class without space reclamation
#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <fstream>
#include <string>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;

template<class T, int info_len = 2>
class MemoryRiver {
private:
    fstream file;
    string file_name;
    int sizeofT = sizeof(T);

    std::streamoff header_bytes() const { return static_cast<std::streamoff>(info_len) * sizeof(int); }

public:
    MemoryRiver() = default;

    MemoryRiver(const string& file_name) : file_name(file_name) {}

    void initialise(string FN = "") {
        if (FN != "") file_name = FN;
        file.open(file_name, std::ios::out | std::ios::binary | std::ios::trunc);
        int tmp = 0;
        for (int i = 0; i < info_len; ++i)
            file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.close();
    }

    // Read the n-th (1-based) int from header into tmp
    void get_info(int &tmp, int n) {
        if (n > info_len || n <= 0) return;
        file.open(file_name, std::ios::in | std::ios::binary);
        file.seekg(static_cast<std::streamoff>(n - 1) * sizeof(int), std::ios::beg);
        file.read(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.close();
    }

    // Write tmp into the n-th (1-based) int position in header
    void write_info(int tmp, int n) {
        if (n > info_len || n <= 0) return;
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(static_cast<std::streamoff>(n - 1) * sizeof(int), std::ios::beg);
        file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.close();
    }

    // Append object t at the end and return its starting byte index
    int write(T &t) {
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        // move to end to append
        file.seekp(0, std::ios::end);
        std::streamoff pos = file.tellp();
        if (pos < header_bytes()) {
            // Ensure we never write over header; if file just initialized, pos==header_bytes().
            file.seekp(header_bytes(), std::ios::beg);
            pos = file.tellp();
        }
        file.write(reinterpret_cast<char *>(&t), sizeof(T));
        file.close();
        return static_cast<int>(pos);
    }

    // Update the object at given starting byte index
    void update(T &t, const int index) {
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(static_cast<std::streamoff>(index), std::ios::beg);
        file.write(reinterpret_cast<char *>(&t), sizeof(T));
        file.close();
    }

    // Read the object at given starting byte index into t
    void read(T &t, const int index) {
        file.open(file_name, std::ios::in | std::ios::binary);
        file.seekg(static_cast<std::streamoff>(index), std::ios::beg);
        file.read(reinterpret_cast<char *>(&t), sizeof(T));
        file.close();
    }

    // Delete is a no-op without space reclamation
    void Delete(int) {
        // Intentionally left blank
    }
};

#endif //BPT_MEMORYRIVER_HPP

