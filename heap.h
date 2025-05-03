template <typename Comparable>
class BinaryHeap {
    public:

    // void insert(Comparable &x);
    // void deleteMin();
    // void makeEmpty();
    private:
    int current_size;
    vector <Comparable> array;

    void insert(const Comparable &x) {
        if(current_size == array.size() - 1) {
            array.resize(array.size() * 2);
        }

        // Percolate up
        int hole = ++current_size;
        Comparable copy = x;

        array[0] = std::move(copy);
        for(; x < array[hole / 2]; hole /= 2) {
            array[hole] = std::move(array[hole / 2]);
        }
        array[hole] = std::move(array[0]);
    }
};