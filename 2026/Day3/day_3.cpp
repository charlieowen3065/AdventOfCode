#include "../../Basic/base.cpp"
using namespace std;

vector<int>
findAllTreesInX(string& row, int x0)
{
    vector<int> treeXs;
    for (int x=x0+1; x<row.size(); x++)
    {
        if (row[x] == '#')
        {
            treeXs.push_back(x);
        }
    }
    return treeXs;
}
vector<int>
findAllTreesInY(vector<string> & fullMap, int y0, int x0)
{
    vector<int> treeYs;
    for (int y=y0+1; y<fullMap.size(); y++)
    {
        if (fullMap[y][x0] == '#')
        {
            treeYs.push_back(y);
        }
    }
    return treeYs;
}

bool contains(const std::vector<int>& vec, int value)
{
    return std::find(vec.begin(), vec.end(), value) != vec.end();
}

vector<int>
findLengthWithTwoCorners(vector<int> xTrees,
                         vector<int> yTrees,
                         int x0,
                         int y0)
{
    vector<int> lengths;

    // Updates list such that y0 ~ the origin
    vector<int> updatedYTrees;
    for (int yi : yTrees)
    {
        updatedYTrees.push_back(yi-y0);
    }

    for (int xi : xTrees)
    {
        // checks list such that x0 ~ the origin
        if (contains(updatedYTrees, xi-x0))
        {
            lengths.push_back(xi-x0);
        }
    }
    return lengths;
}

int
part1(vector<string> & input_vector)
{
    int sum = 0;

    vector<int> xTrees;
    vector<int> yTrees;
    vector<int> cornerTrees;
    vector<int> lengths;

    int index = 0;
    for (int y=0; y<input_vector.size(); y++)
    {
        for (int x=0; x<input_vector[y].size(); x++)
        {
            if (input_vector[y][x] == '#')
            {
                xTrees = findAllTreesInX(input_vector[y], x);
                yTrees = findAllTreesInY(input_vector, y, x);

                lengths = findLengthWithTwoCorners(xTrees, yTrees, x, y);
                if (lengths.size()==0)
                    continue;

                for (int l : lengths)
                {
                    if (y+l >= input_vector.size() or x+l > input_vector[y].size())
                        break;

                    if (input_vector[y+l][x+l] == '#')
                    {
                        sum += 1;
                    }
                }

                index++;
            }
        }
    }

    return sum;
}

vector<int>
findCommonValues(vector<int>& v1, vector<int>& v2)
{
    vector<int> commmonValues = {};
    for (int v1_i : v1)
    {
        for (int v2_i : v2)
        {
            if (v1_i == v2_i)
                if (!(contains(commmonValues, v1_i)))
                    commmonValues.push_back(v1_i);
        }
    }

    return commmonValues;
}

int
part2(vector<string> & input_vector)
{
    int sum = 0;

    vector<Point> trees;

    int index = 0;
    for (int y=0; y<input_vector.size(); y++)
    {
        for (int x=0; x<input_vector[y].size(); x++)
        {
            if (input_vector[y][x] == '#')
            {
                trees.emplace_back((double)x,(double)y, 0.0, index);
                index ++;
            }
        }
    }

    map<double, map<int,vector<int>>> sameDistTrees;
    double d;
    for (Point& pt0 : trees)
    {
        for (Point& pt1 : trees)
        {
            if (pt0.index() == pt1.index()) continue;
            d = std::abs(pt0.distance_from_point(pt1));
            sameDistTrees[d][pt0.index()].push_back(pt1.index());
        }
    }

    vector<int> commonValues;
    for (auto& [dist, subMap] : sameDistTrees)
    {
        for (auto& [p0, set] : subMap)
        {
            for (int a = 0; a < set.size(); a++)
            {
                for (int b = a + 1; b < set.size(); b++)
                {
                    auto& sub1 = subMap[set[a]];
                    auto& sub2 = subMap[set[b]];

                    commonValues = findCommonValues(sub1, sub2);
                    commonValues.erase(std::remove(commonValues.begin(), commonValues.end(), p0), commonValues.end());

                    for (int c : commonValues)
                    {
                        double d1 = trees[p0].distance_from_point(trees[c]);
                        double d2 = trees[set[a]].distance_from_point(trees[set[b]]);
                        if (d1 == d2)
                        {
                            sum++;
                        }
                    }

                }
            }

        }
    }

    return sum/4; // does it for each corner => divide by 4

}

int
main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}