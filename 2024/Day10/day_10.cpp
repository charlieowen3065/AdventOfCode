#include "../../Basic/base.cpp"
using namespace std;

vector<vector<int>> makeInput(vector<string> & input)
{
    vector<vector<int>> trailMap;
    for (int i=0; i<input.size(); i++)
    {
        vector<int> newVec = {};
        for (int j=0; j<input[i].size(); j++)
            newVec.push_back((int)input[i][j]-(int)'0');
        trailMap.push_back(newVec);
    }
    return trailMap;
}   

vector<pair<int, int>> potentialTrailHeads(vector<vector<int>> & input)
{
    vector<pair<int, int>> potentialHeads;
    for (int i=0; i<input.size(); i++)
        for (int j=0; j<input[0].size(); j++)
            if (input[i][j] == 0)
                potentialHeads.push_back(make_pair(i, j));
    return potentialHeads;
}

bool checkSpot(vector<vector<int>> & input, int i, int j, int target)
{
    if ((i >= 0) and (i < input.size()) and (j >= 0) and (j < input.size()))
        if (input[i][j] == target)
            return true;
    return false;
}

pair<int, vector<pair<int, int>>> checkSurroundings(vector<vector<int>> & input, pair<int, int> currentSpot)
{
    vector<pair<int,int>> goodPaths;
    int currentValue = input[currentSpot.first][currentSpot.second];
    int nextValue = currentValue + 1;
    if (checkSpot(input, currentSpot.first - 1, currentSpot.second, nextValue))
        goodPaths.push_back(make_pair(currentSpot.first - 1, currentSpot.second));
    if (checkSpot(input, currentSpot.first + 1, currentSpot.second, nextValue))
        goodPaths.push_back(make_pair(currentSpot.first + 1, currentSpot.second));
    if (checkSpot(input, currentSpot.first, currentSpot.second - 1, nextValue))
        goodPaths.push_back(make_pair(currentSpot.first, currentSpot.second - 1));
    if (checkSpot(input, currentSpot.first, currentSpot.second + 1, nextValue))
        goodPaths.push_back(make_pair(currentSpot.first, currentSpot.second + 1));
    return make_pair(nextValue, goodPaths);
}

int traverseTrailHead(vector<vector<int>> & input, pair<int, int> trailHead)
{
    vector<pair<int, int>> currentLocations;
    vector<pair<int, int>> goodLocations;
    currentLocations.push_back(trailHead);
    bool doContinue = true;
    int num_paths = 0;
    while (doContinue)
    {
        vector<pair<int, int>> checkLocations = currentLocations;
        for (pair<int, int> spot : checkLocations)
        {
            pair<int, vector<pair<int, int>>> nextLocations = checkSurroundings(input, spot);
            currentLocations.erase(currentLocations.begin());
            if (nextLocations.first == 9)
                for (auto loc_i : nextLocations.second)
                    goodLocations.push_back(loc_i);
            else
                for (auto loc_i : nextLocations.second)
                    currentLocations.push_back(loc_i);
        }
        if (currentLocations.size() == 0)
            doContinue = false;
    }
    cout << "N: " << goodLocations.size() << endl;
    return goodLocations.size();
}

int transverseAllTrailHeads(vector<vector<int>> & input)
{
    int sum = 0;
    vector<pair<int, int>> heads = potentialTrailHeads(input);
    for (auto head: heads)
        sum += traverseTrailHead(input, head);
    return sum;
}

int part1(vector<string> & input_vector)
{
    vector<vector<int>> trailMap = makeInput(input_vector);
    int sum = transverseAllTrailHeads(trailMap);

    return sum;
}

int part2(vector<string> & input_vector)
{

    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}