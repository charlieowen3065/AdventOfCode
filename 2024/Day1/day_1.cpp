#include "../../Basic/base.cpp"
using namespace std;


vector<int> split_strings(string full_string)
{
    vector<int> new_strings;
    vector<string> base_vec = splitString(full_string, ' ');
    for (auto i : base_vec)
        if (i != "")
            new_strings.push_back(stoi(i));

    return new_strings;
}

int count_occuraces(int base_value, vector<int> vec)
{
    int number_of_occurances = 0;

    for (auto i : vec)
        if (i == base_value)
            number_of_occurances+=1;

    return number_of_occurances;
}

int part1(vector<string> input_vector)
{
    vector<int> LHS;
    vector<int> RHS;

    for (string str_i : input_vector)
    {
        vector<int> values = split_strings(str_i);
        // cout << "@(" << str_i << "): L = " << values[0] << " | R = " << values[1] << endl;

        
        LHS.push_back(values[0]);
        RHS.push_back(values[1]);
    }

    vector<int> LHS_sorted = quickSort(LHS);
    vector<int> RHS_sorted = quickSort(RHS);
    
    int total_distance = 0;
    for (int i=0; i<LHS.size(); i++)
    {
        // cout << "@(" << i << "): L = " << LHS_sorted[i] << " | R = " << RHS_sorted[i] << " | D = " << distance(LHS_sorted[i], RHS_sorted[i]) << endl;
        total_distance += absDistance(LHS_sorted[i], RHS_sorted[i]);
    }
    return total_distance;
}

int part2(vector<string> input_vector)
{
    vector<int> LHS;
    vector<int> RHS;

    for (string str_i : input_vector)
    {
        vector<int> values = split_strings(str_i);
        
        LHS.push_back(values[0]);
        RHS.push_back(values[1]);
    }

    int solution = 0;

    vector<int> LHS_sorted = quickSort(LHS);
    vector<int> RHS_sorted = quickSort(RHS);

    map<int, int> occurances_map;  // <value, number of occurances>
    for (int base_value : LHS_sorted)
    {
        if (occurances_map.find(base_value) == occurances_map.end()) // Not in map
        {
            int count = count_occuraces(base_value, RHS_sorted);
            solution += base_value * count;
            occurances_map[base_value] = count;
            // cout << "HERE (1)" << endl;
            // cout << "Value: " << base_value << " | Count: " << count << endl;
        } else {
            solution += base_value * occurances_map[base_value];
            // cout << "HERE (2)" << endl;
            // cout << "Value: " << base_value << " | Count: " << occurances_map[base_value] << endl;
        }
    }


    return solution;
}

int main()
{
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    return 0;
}