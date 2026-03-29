#pragma once
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <typeinfo>
#include <initializer_list>
#include <utility>

template <typename T>
class ExtArray
{
private:
    std::vector<T> extended_array;
    size_t _size;

public:
    ExtArray(std::initializer_list<T> l) : extended_array(l), _size(l.size()) {}

    ExtArray(int size) : _size(size) {
        extended_array.resize(_size);
    }

    T& operator[](size_t index) {
        return extended_array[index];
    }

    size_t size() const {
        return _size;
    }

    
    double mean() const {
        if (_size == 0) return 0;

        double sum = 0;
        for (const auto& v : extended_array)
            sum += v;
        return sum / _size;
    }

  
    double mean(size_t start, size_t end) const {
        if (_size == 0) return 0;
        if (start >= end || end > _size)
            throw std::invalid_argument("Invalid range");

        double sum = 0;
        for (size_t i = start; i < end; ++i)
            sum += extended_array[i];
        return sum / (end - start);
    }

    
    double median() const {
        if (_size == 0) return 0;

        std::vector<T> temp_array(extended_array.begin(), extended_array.end());
        std::sort(temp_array.begin(), temp_array.end());

        if (_size % 2 == 1)
            return temp_array[_size / 2];
        else
            return static_cast<double>(temp_array[_size / 2 - 1] + temp_array[_size / 2]) / 2;
    }


    std::pair<T, int> mode() const {
        if (_size == 0) return { T(), 0 };

        T mode_value = extended_array[0];
        int max_count = 0;

        for (size_t i = 0; i < _size; ++i) {
            int count = 0;
            for (size_t j = 0; j < _size; ++j) {
                if (extended_array[j] == extended_array[i])
                    ++count;
            }
            if (count > max_count) {
                max_count = count;
                mode_value = extended_array[i];
            }
        }
        return { mode_value, max_count };
    }


    int checkSum() const {
        if (typeid(T) != typeid(int) && typeid(T) != typeid(bool))
            throw std::bad_typeid();

        int count = 0;
        for (size_t i = 0; i < _size; ++i) {
            if constexpr (std::is_same_v<T, int>) {
                if (extended_array[i] != 0 && extended_array[i] != 1)
                    throw std::logic_error("Invalid value in int array");
            }
            if (extended_array[i])
                ++count;
        }
        return count;
    }
};