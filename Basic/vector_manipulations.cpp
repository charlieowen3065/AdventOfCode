#include "includes.h"

std::vector<int> copyWithout_i(std::vector<int> vec, int index)
{
    std::vector<int> vector_without_i;
    for (int i=0; i<vec.size(); i++)
        if (i != index)
            vector_without_i.push_back(vec[i]);
    return vector_without_i;
}

std::vector<int> quickSort(std::vector<int> vec)
{
    std::sort(vec.begin(), vec.end(), std::greater<int>());
    return vec;
}