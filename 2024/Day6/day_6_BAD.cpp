#include "../../Basic/base.cpp"
using namespace std;

map<int, vector<int>> gaurdMovements;
map<int, char> gaurdChar;
vector<char> gaurdIds;


void
printMap(vector<string> gaurdMap)
{
    for (string i : gaurdMap)
        cout << i << endl;
}


vector<int> 
findGaurdAndDirection(vector<string> gaurdMap)
{
    // +1 == (-1, 0) -> ^
    // -1 == (+1, 0) -> v
    // +2 == (0, +1) -> >
    // -2 == (0, -1) -> <
    //  0 == gaurdNotFound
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

int 
rotateGaurd(int gaurdDir)
{
    if (gaurdDir == 1)
        return 2;
    else if (gaurdDir == 2)
        return -1;
    else if (gaurdDir == -1)
        return -2;
    else if (gaurdDir == -2)
        return 1;
    return 0;
}

bool
isInLoop(vector<vector<int>> locs_and_dirs, vector<int> current_loc_dir, vector<vector<int>> prev_spaces = {{0}})
{ 
    vector<vector<int>> blank_vec = {{0}};
    if (find(locs_and_dirs.begin(), locs_and_dirs.end(), current_loc_dir) == locs_and_dirs.end())
        return false;
    else if (prev_spaces != blank_vec)
    {
        if(find(locs_and_dirs.begin(), locs_and_dirs.end(), current_loc_dir) != locs_and_dirs.end())
            return true;
    }
    return true;
}

bool 
staysOnScreen(vector<string> gaurdMap, vector<int> gaurd, vector<int> delta)
{
    int Ni = gaurdMap.size();
    int Nj = gaurdMap[0].size();
    int ni = gaurd[0] + delta[0];
    int nj = gaurd[1] + delta[1];
    if ((ni < 0) or (ni >= Ni))
        return false;
    if ((nj < 0) or (nj >= Nj))
        return false;
    return true;
}

vector<string> 
moveGaurd(vector<string> gaurdMap, vector<int> gaurdLocation, int gaurdDirection)
{
    
    int gi = gaurdLocation[0];
    int gj = gaurdLocation[1];
    int di = gaurdMovements[gaurdDirection][0];
    int dj = gaurdMovements[gaurdDirection][1];

    char objectInFront = gaurdMap[gi+di][gj+dj];
    if (objectInFront == '#')
    {
        gaurdDirection = rotateGaurd(gaurdDirection);
        di = gaurdMovements[gaurdDirection][0];
        dj = gaurdMovements[gaurdDirection][1];
    }

    gaurdMap[gi][gj] = '.';
    if (staysOnScreen(gaurdMap, {gi,gj}, {di,dj}))
        gaurdMap[gi+di][gj+dj] = gaurdChar[gaurdDirection];
    return gaurdMap;
}


pair<vector<vector<int>>, bool>
traverseSpace(vector<string> gaurdMap, bool give_dir = false, bool check_loop = false, vector<vector<int>> prev_spaces = {{0}})
{
    vector<vector<int>> travered_spaces;
    vector<int> current_space;
    vector<int> gaurd_location_direction;
    vector<string> currentGaurdMap = gaurdMap;
    bool continueRun = true;
    bool InLoop = false;
    while(continueRun)
    {
        // Get location and add to vector
        gaurd_location_direction = findGaurdAndDirection(currentGaurdMap);
        if (gaurd_location_direction[2] == 0)
            continueRun = false;
        else
        {
            current_space = {gaurd_location_direction[0], gaurd_location_direction[1], gaurd_location_direction[2]};
            if (check_loop)
                if (isInLoop(travered_spaces, current_space, prev_spaces))
                {
                    InLoop = true;
                    continueRun = false;
                }
            travered_spaces.push_back(current_space);
            currentGaurdMap = moveGaurd(currentGaurdMap, {gaurd_location_direction[0], gaurd_location_direction[1]}, gaurd_location_direction[2]);
        }
    }
    if (give_dir)
        return make_pair(travered_spaces, InLoop);
    
    vector<vector<int>> travered_spaces_noDir;
    for (auto idx : travered_spaces)
        travered_spaces_noDir.push_back({idx[0], idx[1]});
    return make_pair(travered_spaces_noDir, InLoop);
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
    
    pair<vector<vector<int>>, bool> traversed_spaces = traverseSpace(input_vector);
    return getUniqueSpaces(traversed_spaces.first).size();
}


bool
testObstacle(vector<vector<int>> path, int obs_number, vector<string> emptyGaurdMap)
{
    cout << "OBS: " << obs_number;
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

    vector<int> gaurdLocDir = path[obs_number];
    int gaurdDir = gaurdLocDir[2];
    vector<int> obstacleLocation = {gaurdLocDir[0]+gaurdMovements[gaurdDir][0], gaurdLocDir[1]+gaurdMovements[gaurdDir][1]};
    vector<string> gaurdMap = emptyGaurdMap;
    gaurdMap[obstacleLocation[0]][obstacleLocation[1]] = '#';
    gaurdMap[gaurdLocDir[0]][gaurdLocDir[1]] = gaurdChar[gaurdDir];

    vector<string> newGaurdMap = moveGaurd(gaurdMap, {gaurdLocDir[0], gaurdLocDir[1]}, gaurdDir);
    vector<int> newGaurdLocDir = findGaurdAndDirection(newGaurdMap);


    // Do initial check
    for (int i=0; i<obs_number; i++)
        if (newGaurdLocDir == path[i])
        {
            cout << " (GOOD - ic)";
            return true;
        }
    
    // Traverse
    pair<vector<vector<int>>, bool> output = traverseSpace(newGaurdMap, true, true, path);
    if (output.second)
    {
        cout << " (GOOD - rec)";
        return true;
    }

    cout << endl;
    return false;
}

int
testAllObstacles(vector<vector<int>> gaurdSpaces, vector<string> gaurdMap)
{
    vector<string> emptyGaurdMap = gaurdMap;
    emptyGaurdMap[gaurdSpaces[0][0]][gaurdSpaces[0][1]] = '.';
    int count = 0;
    for (int obs_i=1; obs_i<gaurdSpaces.size()-1; obs_i++)
        if (testObstacle(gaurdSpaces, obs_i, emptyGaurdMap))
        {
            cout << " [c = " << count << "]" << endl;
            count ++;
        }
    return count;
}


int part2(vector<string> input_vector)
{
    pair<vector<vector<int>>, bool> traversed_spaces_and_dirs = traverseSpace(input_vector, true);
    cout << "INITIAL" << endl;
    return testAllObstacles(traversed_spaces_and_dirs.first, input_vector);
}

int main()
{

    gaurdMovements[1]  = {-1,  0};
    gaurdMovements[-1] = {+1,  0};
    gaurdMovements[2]  = { 0,  1};
    gaurdMovements[-2] = { 0, -1};

    gaurdChar[1]  = '^';
    gaurdChar[-1] = 'v';
    gaurdChar[2]  = '>';
    gaurdChar[-2] = '<';

    gaurdIds = {'^', 'v', '>', '<'};

    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    return 0;
}