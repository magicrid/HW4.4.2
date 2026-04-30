#include <iostream>
#include <vector>

template <typename T>
class table {
private:
    std::vector<std::vector<T>> data;
    size_t rows, cols;

public:
    table(size_t r, size_t c) : rows(r), cols(c), data(r, std::vector<T>(c)) {}

    class Row 
    {
    private:
        std::vector<T>& row;
    public:
        Row(std::vector<T>& r) : row(r) {}

        T& operator[](size_t j) {
            return row[j];
        }
    };

    class ConstRow {
    private:
        const std::vector<T>& row;
    public:
        ConstRow(const std::vector<T>& r) : row(r) {}

        const T& operator[](size_t j) const {
            return row[j];
        }
    };

    Row operator[](size_t i) {
        return Row(data[i]);
    }

    ConstRow operator[](size_t i) const {
        return ConstRow(data[i]);
    }

    std::pair<size_t, size_t> Size() const {
        return { rows, cols };
    }
};

int main()
{
    auto test = table<int>(2, 3);

    test[0][0] = 4;

    std::cout << test[0][0] << std::endl;

    auto size = test.Size();
    std::cout << "Rows: " << size.first << ", Cols: " << size.second << std::endl;

    return EXIT_SUCCESS;
}

