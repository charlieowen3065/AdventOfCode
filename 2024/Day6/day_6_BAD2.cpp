#include "../../Basic/base.cpp"
using namespace std;

void
printMap(vector<string> gaurdMap)
{
    for (string i : gaurdMap)
        cout << i << endl;
}

bool
isInLoop(set<vector<int>> locs_and_dirs, vector<int> current_loc_dir)
{ 
    if (locs_and_dirs.find(current_loc_dir) == locs_and_dirs.end())
        return false;
    return true;
}

vector<int> 
findGaurdAndDirection(vector<string> * gaurdMap)
{
    // +1 == (-1, 0) -> ^
    // -1 == (+1, 0) -> v
    // +2 == (0, +1) -> >
    // -2 == (0, -1) -> <
    //  0 == gaurdNotFound
    vector<char> gaurdIds = {'^', 'v', '>', '<'};
    for (int i=0; i<(*gaurdMap).size(); i++)
        for (int j=0; j<gaurdMap[i].size(); j++)
        {
            char c_ij = (*gaurdMap)[i][j];
            if (c_ij == gaurdIds[0]) {return {i, j, 1};}
            else if (c_ij == gaurdIds[1]) {return {i, j, -1};}
            else if (c_ij == gaurdIds[2]) {return {i, j, 2};}
            else if (c_ij == gaurdIds[3]) {return {i, j, -2};}
        }
    return {0,0,0};
}

int 
rotateGaurd(int gaurdDir)
{
    if (gaurdDir == 1) {return 2;}
    else if (gaurdDir == 2) {return -1;}
    else if (gaurdDir == -1) {return -2;}
    else if (gaurdDir == -2) {return 1;}
    return 0;
}

bool
onMap(int N, int M, int i, int j)
{
    if ((i < 0) or (i >= N) or (j < 0) or (j >= M)) {return false;} 
    return true;
}

pair<set<vector<int>>, bool>
traverseSpace(vector<string> * gaurdMap, bool give_dir = false, bool check_loop = false, bool verbose = false)
{
    // Initalize Variables
    set<vector<int>> traversed_spaces;
    vector<int> next_location;
    vector<int> gaurdData;
    char next_space;

    map<int, vector<int>> gaurdMovements;
    gaurdMovements[1]  = {-1,  0};
    gaurdMovements[-1] = {+1,  0};
    gaurdMovements[2]  = { 0,  1};
    gaurdMovements[-2] = { 0, -1};

    vector<int> gaurdStart = findGaurdAndDirection(gaurdMap);
    vector<int> gaurdLocation = {gaurdStart[0], gaurdStart[1]};
    gaurdMap[gaurdStart[0]][gaurdStart[1]] = '.';
    int gaurdDirection = gaurdStart[2];
    bool inLoop = false;

    while (true)
    {
        gaurdData = {gaurdLocation[0], gaurdLocation[1], gaurdDirection};
        traversed_spaces.insert({gaurdLocation[0], gaurdLocation[1], gaurdDirection});
        next_location = {gaurdLocation[0] + gaurdMovements[gaurdDirection][0], gaurdLocation[1] + gaurdMovements[gaurdDirection][1]};
        if (!onMap((*gaurdMap).size(), (*gaurdMap)[0].size(), next_location[0], next_location[1]))
            break;
        next_space = (*gaurdMap)[next_location[0]][next_location[1]];
        if (next_space == '.')
            gaurdLocation = next_location;
        else
            gaurdDirection = rotateGaurd(gaurdDirection);
        
        // if(verbose) {vector<string> NgMap = gaurdMap; NgMap[gaurdLocation[0]][gaurdLocation[1]] = 'G'; printMap(NgMap); cout << endl;}

        if (check_loop) {
            vector<int> newVec = {gaurdLocation[0], gaurdLocation[1], gaurdDirection};
            if (isInLoop(traversed_spaces, newVec)) 
            {inLoop = true; break;}
        }
    }
    if (give_dir)
        return make_pair(traversed_spaces, inLoop);
    
    set<vector<int>> travered_spaces_noDir;
    for (auto idx : traversed_spaces)
        travered_spaces_noDir.insert({idx[0], idx[1]});
    return make_pair(travered_spaces_noDir, inLoop);

}


vector<vector<int>>
getUniqueSpaces(vector<vector<int>> indices)
{
    vector<vector<int>> usedIndices;
    for (auto idx : indices)
        if (find(usedIndices.begin(), usedIndices.end(), idx) == usedIndices.end())
            usedIndices.push_back(idx);
    return usedIndices;
}

int part1(vector<string> input_vector)
{
    
    pair<set<vector<int>>, bool> traversed_spaces = traverseSpace(&input_vector, false, false, false);
    return traversed_spaces.first.size();
}

bool
testObstacle(vector<int> gaurdLocDir, vector<string> * emptyGaurdMap)
{
    map<int, vector<int>> gaurdMovements;
    gaurdMovements[1]  = {-1,  0};
    gaurdMovements[-1] = {+1,  0};
    gaurdMovements[2]  = { 0,  1};
    gaurdMovements[-2] = { 0, -1};
    map<int, char> gaurdChar;
    gaurdChar[1]  = '^';
    gaurdChar[-1] = 'v';
    gaurdChar[2]  = '>';
    gaurdChar[-2] = '<';

    int gaurdDir = gaurdLocDir[2];
    vector<int> obstacleLocation = {gaurdLocDir[0]+gaurdMovements[gaurdDir][0], gaurdLocDir[1]+gaurdMovements[gaurdDir][1]};
    emptyGaurdMap[obstacleLocation[0]][obstacleLocation[1]] = '#';
    emptyGaurdMap[gaurdLocDir[0]][gaurdLocDir[1]] = gaurdChar[gaurdDir];

    // Traverse
    pair<set<vector<int>>, bool> output = traverseSpace(emptyGaurdMap, true, true);
    if (output.second)
    {
        cout << " (GOOD - rec)";
        return true;
    }
    cout << endl;
    return false;
}

int
testAllObstacles(set<vector<int>> gaurdSpaces, vector<string> * gaurdMap)
{
    vector<string> * emptyGaurdMap = gaurdMap;
    vector<int> gaurdStart = findGaurdAndDirection(gaurdMap);
    emptyGaurdMap[gaurdStart[0]][gaurdStart[1]] = '.';
    int count = 0;
    int counter = 0;
    for (auto seti : gaurdSpaces)
    {
        cout << "TEST " << counter;
        counter ++;
        if (testObstacle(seti, emptyGaurdMap))
        {
            cout << " [c = " << count << "]" << endl;
            count ++;
        }
    }
    return count;
}

int part2(vector<string> * input_vector)
{
    pair<set<vector<int>>, bool> traversed_spaces = traverseSpace(input_vector, true);
    cout << "INITIAL" << endl;
    return testAllObstacles(traversed_spaces.first, input_vector);
    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(&input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}