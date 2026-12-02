#include "../../Basic/base.cpp"
using namespace std;

void printMap(vector<string> input)
{
    for (auto i : input)
        cout << i << endl;
}

void printFullMap(vector<string> input, vector<vector<int>> antinodes)
{
    int c = 0;
    for (auto an_i : antinodes)
        if (input[an_i[0]][an_i[1]] == '.')
            input[an_i[0]][an_i[1]] = '#';
        else
            {input[an_i[0]][an_i[1]] = '@'; c++;}
    cout << "c: " << c << endl; 
    printMap(input);
}

map<char, vector<vector<int>>> getFrequencyMaps(vector<string> & input)
{
    map<char, vector<vector<int>>> outputMap;
    for (int i=0; i<input.size(); i++)
        for (int j=0; j<input.size(); j++)
            if (input[i][j] != '.')
                outputMap[input[i][j]].push_back({i, j});
    return outputMap;
}

vector<vector<int>> getTowerLocations(vector<string> & input)
{
    vector<vector<int>> towerLocations;
    for (int i=0; i<input.size(); i++)
        for (int j=0; j<input[0].size(); j++)
            if (input[i][j] != '.')
                towerLocations.push_back({i, j});
    return towerLocations;
}

vector<vector<int>> getValidSpots(vector<vector<int>> antinodeMap, int N, int M)
{
    vector<vector<int>> validAntinodesMap;
    for (auto set_i : antinodeMap)
        if ((set_i[0] >= 0) and (set_i[1] < N) and (set_i[1] >= 0) and (set_i[1] < M))
            if (find(validAntinodesMap.begin(), validAntinodesMap.end(), set_i) == validAntinodesMap.end())
                validAntinodesMap.push_back(set_i);
    return validAntinodesMap;
}

vector<vector<int>> getAntinodes(vector<int> node_i, vector<int> node_j)
{
    vector<int> top_node;
    vector<int> bottom_node;
    if (node_i[0] < node_j[0])
        {top_node = node_i; bottom_node = node_j;}
    else
        {top_node = node_j; bottom_node = node_i;}
    int dx = bottom_node[1] - top_node[1];
    int dy = bottom_node[0] - top_node[0];
    vector<int> v_above = {top_node[0]-dy, top_node[1]-dx};
    vector<int> v_below = {top_node[0]+2*dy, top_node[1]+2*dx};
    return {v_above, v_below};
}

bool isIn(vector<int> vec, int N, int M)
{
    if (vec[0] >= 0)
        if (vec[0] < N)
            if (vec[1] >= 0)
                if (vec[1] < M)
                    return true;
    return false;
}

vector<vector<int>> getAntinodeMap(map<char, vector<vector<int>>> nodeMap, vector<string> & input)
{
    vector<vector<int>> antinodes;
    for (auto map_i : nodeMap)
    {
        for (int i=0; i<map_i.second.size(); i++)
            for (int j=i+1; j<map_i.second.size(); j++)
            {
                vector<vector<int>> antinodes_ij = getAntinodes(map_i.second[i], map_i.second[j]);
                if (isIn(antinodes_ij[0], input.size(), input[0].size()))
                    antinodes.push_back(antinodes_ij[0]);
                if (isIn(antinodes_ij[1], input.size(), input[0].size()))
                    antinodes.push_back(antinodes_ij[1]);
            }
    }
    return antinodes;
}


int part1(vector<string> & input_vector)
{
    map<char, vector<vector<int>>> nodeMap = getFrequencyMaps(input_vector);
    vector<vector<int>> towerLocations = getTowerLocations(input_vector);
    cout << "N: " << nodeMap.size() << endl;
    vector<vector<int>> antinodeMap = getAntinodeMap(nodeMap, input_vector);
    vector<vector<int>> validAntinodeMap = getValidSpots(antinodeMap, input_vector.size(), input_vector[0].size());
    // printFullMap(input_vector, validAntinodeMap);
    cout << "n1: " << antinodeMap.size() << endl;
    cout << "n2: " << validAntinodeMap.size() << endl;
    int n = validAntinodeMap.size();
    return n;
}

vector<vector<int>> getSpotsInLine(vector<int> node_i, vector<int> node_j, vector<string> & input)
{
    vector<vector<int>> antinodeLocations;
    
    int dx = node_i[1] - node_j[1];
    int dy = node_i[0] - node_j[0];
    // get out in +x from node-i
    bool doContinue = true;
    int i = 0;
    while (doContinue) {
        if (isIn({node_i[0] + i*dy, node_i[1] + i*dx}, input.size(), input[0].size()))
            antinodeLocations.push_back({node_i[0] + i*dy, node_i[1] + i*dx});
        else
            doContinue = false;
        i++;
    }
    // get out in -x from node-i
    doContinue = true;
    i = -1;
    while (doContinue) {
        if (isIn({node_i[0] + i*dy, node_i[1] + i*dx}, input.size(), input[0].size()))
            antinodeLocations.push_back({node_i[0] + i*dy, node_i[1] + i*dx});
        else
            doContinue = false;
        i--;
    }
    return antinodeLocations;
}

vector<vector<int>> getPart2Antinodes(map<char, vector<vector<int>>> nodeMap, vector<string> & input)
{
    vector<vector<int>> antinodes;
    for (auto map_i : nodeMap)
        for (int i=0; i<map_i.second.size(); i++)
            for (int j=i+1; j<map_i.second.size(); j++)
            {
                vector<vector<int>> newNodes = getSpotsInLine(map_i.second[i], map_i.second[j], input);
                for (auto vec : newNodes)
                    antinodes.push_back(vec);
            }
    return antinodes;
}

int part2(vector<string> & input_vector)
{
    map<char, vector<vector<int>>> nodeMap = getFrequencyMaps(input_vector);
    vector<vector<int>> antinodes = getPart2Antinodes(nodeMap, input_vector);
    vector<vector<int>> validAntinodeMap = getValidSpots(antinodes, input_vector.size(), input_vector[0].size());
    // printFullMap(input_vector, validAntinodeMap);
    cout << "n1: " << antinodes.size() << endl;
    cout << "n2: " << validAntinodeMap.size() << endl;
    int n = validAntinodeMap.size();
    return n;
}

int main()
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