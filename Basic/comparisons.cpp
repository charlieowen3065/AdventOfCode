#include "includes.h"

int absDistance(int v1, int v2)
{
    return abs(v1 - v2);
}

int euclideanDistance(std::vector<float> v1, std::vector<float> v2)
{
    std::vector<float> square_distances;
    for (int i=0; i<v1.size(); i++)
        square_distances.push_back((v1[i]-v2[i])*(v1[i]-v2[i]));
    float sum = 0;
    for (float i : square_distances)
        sum += i;
    return std::sqrt(sum);
}

int euclideanDistance(std::vector<int> v1, std::vector<int> v2)
{
    std::vector<int> square_distances;
    for (int i=0; i<v1.size(); i++)
        square_distances.push_back((v1[i]-v2[i])*(v1[i]-v2[i]));
    int sum = 0;
    for (int i : square_distances)
        sum += i;
    return std::sqrt(sum);
}

bool withinTolerance(long double a, long double b, float tol)
{
    std::cout << "a-b: " << a-b << std::endl;
    if (abs(a - b) < tol)
        return true;
    return false;
}

