#include "../../Basic/base.cpp"
using namespace std;

int 
rotateGaurd(int gaurdDir)
{
    if (gaurdDir == 1) {return 2;}
    else if (gaurdDir == 2) {return -1;}
    else if (gaurdDir == -1) {return -2;}
    else if (gaurdDir == -2) {return 1;}
}

bool
isInLoop(set<vector<int>> & locs_and_dirs, vector<int> current_loc_dir, int counter)
{
    if (locs_and_dirs.find(current_loc_dir) == locs_and_dirs.end())
        return false;
    return true;
}

vector<int> 
findGaurdAndDirection(vector<string> & gaurdMap)
{
    // +1 == (-1, 0) -> ^
    // -1 == (+1, 0) -> v
    // +2 == (0, +1) -> >
    // -2 == (0, -1) -> <
    //  0 == gaurdNotFound
    vector<char> gaurdIds = {'^', 'v', '>', '<'};
    for (int i=0; i<gaurdMap.size(); i++)
        for (int j=0; j<gaurdMap[i].size(); j++)
        {
            char c_ij = gaurdMap[i][j];
            if (c_ij == gaurdIds[0]) {return {i, j, 1};}
            else if (c_ij == gaurdIds[1]) {return {i, j, -1};}
            else if (c_ij == gaurdIds[2]) {return {i, j, 2};}
            else if (c_ij == gaurdIds[3]) {return {i, j, -2};}
        }
    return {0,0,0};
}

bool
onMap(int N, int M, int i, int j)
{
    if ((i < 0) or (i >= N) or (j < 0) or (j >= M)) {return false;} 
    return true;
}

pair<set<vector<int>>, bool>
traverseSpace(vector<string> & gaurdMap, bool give_dir = false, bool check_loop = false, bool verbose = false)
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
    int counter = 0;
    while (true)
    {
        traversed_spaces.insert({gaurdLocation[0], gaurdLocation[1], gaurdDirection});
        next_location = {gaurdLocation[0] + gaurdMovements[gaurdDirection][0], gaurdLocation[1] + gaurdMovements[gaurdDirection][1]};
        if (!onMap((gaurdMap).size(), (gaurdMap)[0].size(), next_location[0], next_location[1]))
            break;
        next_space = (gaurdMap)[next_location[0]][next_location[1]];
        if (next_space == '.')
            gaurdLocation = next_location;
        else
            gaurdDirection = rotateGaurd(gaurdDirection);
                        
        if (check_loop) {
            vector<int> newVec = {gaurdLocation[0], gaurdLocation[1], gaurdDirection};
            if (isInLoop(traversed_spaces, newVec, counter)) 
            {
                inLoop = true; 
                break;
            }
        counter++;
        }
    }

    gaurdMap[gaurdStart[0]][gaurdStart[1]] = '^';

    if (give_dir)
        return make_pair(traversed_spaces, inLoop);
    
    set<vector<int>> travered_spaces_noDir;
    for (auto idx : traversed_spaces)
        travered_spaces_noDir.insert({idx[0], idx[1]});
    return make_pair(travered_spaces_noDir, inLoop);

}

bool
testObstacle(vector<int> obsLocDir, vector<string> & gaurdMap)
{
    cout << " *HERE1* ";
    bool isLoop;
    gaurdMap[obsLocDir[0]][obsLocDir[1]] = '#';

    // Traverse
    pair<set<vector<int>>, bool> output = traverseSpace(gaurdMap, true, true);
    if (output.second)
    { cout << " (LOOP)"; isLoop = true;} 
    else {isLoop = false;}

    gaurdMap[obsLocDir[0]][obsLocDir[1]] = '.';
    cout << " *HERE2* ";
    return isLoop;
}

int
testAllObstacles(set<vector<int>> gaurdSpaces, vector<string> & gaurdMap)
{
    int count = 0;
    int counter = 0;
    vector<int> initialSpace = findGaurdAndDirection(gaurdMap);
    gaurdSpaces.erase(initialSpace);
    for (auto set_i : gaurdSpaces)
    {
        cout << "TEST " << counter;
        counter++;
        if (testObstacle(set_i, gaurdMap))
        {
            cout << " [c = " << count << "]";
            count++;
        }
        cout << " [S] ";
        cout << endl;
    }
    cout << "OUTSIDE" << endl;
    return count;
}

int part1(vector<string> & input_vector)
{
    pair<set<vector<int>>, bool> traversed_spaces = traverseSpace(input_vector, false, false, false);
    return traversed_spaces.first.size();
}

int part2(vector<string> & input_vector)
{
    pair<set<vector<int>>, bool> traversed_spaces = traverseSpace(input_vector, false);
    cout << "INITIAL :: " << traversed_spaces.first.size() << endl;
    return testAllObstacles(traversed_spaces.first, input_vector);
    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << endl << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl << endl;

    return 0;
}