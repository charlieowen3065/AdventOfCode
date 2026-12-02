#include "../../Basic/base.cpp"
using namespace std;

class Point
{
private:
    int x;
    int y;
public:
    Point(int x, int y) : x(x), y(y) {}
    Point operator+(const Point & added) {
        return Point(x + added.x, y+added.y);
    }
};


bool 
isIn(int x, int y, vector<vector<char>> & input)
{
    if ((0<=x) and (x<input[0].size()) and (0<=y) and (y<input.size()))
        return true;
    return false;
}

set<pair<int, int>> 
CheckSurroundings(vector<vector<char>> & input, pair<int, int> currentLocation)
{
    set<pair<int, int>> inRegionSurroundingPoints;

}

vector<pair<int, int>> 
GetRegionIndicies(vector<vector<char>> & input, pair<int, int> startingIdx)
{
    set<pair<int, int>> regionIndicies;

}

int part1(vector<string> & input_vector)
{
    

    return 0;
}

int part2(vector<string> & input_vector)
{

    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}