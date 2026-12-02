#include "../../Basic/base.cpp"
using namespace std;


vector<int> findPotentialMulsInValidRegions(string line)
{
    vector<int> positions_in_valid_regions;

    vector<int> do_positions   = findRepeatedStringIndicies(line, "do()");
    vector<int> dont_positions = findRepeatedStringIndicies(line, "don't()");
    vector<int> mul_positions   = findRepeatedStringIndicies(line, "mul(");

    vector<vector<int>> valid_regions;
    int region_start = 0;
    int region_end;
    bool inValidRegion = true;
    for (int i=0; i<line.size(); i++)
    {
        if (inValidRegion) // Look for 'don't's
        {
            if (find(dont_positions.begin(), dont_positions.end(), i) != dont_positions.end())
            {
                region_end = i;
                inValidRegion = false;
                valid_regions.push_back({region_start, region_end});
            }
        } else // Look for 'do's
        {
            if (find(do_positions.begin(), do_positions.end(), i) != do_positions.end())
            {
                region_start = i;
                inValidRegion = true;
            }
        }
    }
    if (inValidRegion)
        valid_regions.push_back({region_start, (int)line.size()+1});

    for (int mul_pos : mul_positions)
        for (vector<int> region_pair : valid_regions)
            if ((region_pair[0] < mul_pos) and (mul_pos < region_pair[1]))
                positions_in_valid_regions.push_back(mul_pos); 

    return positions_in_valid_regions;
}

vector<string> validateMultiplications(string line, vector<int> potential_positions)
{
    vector<string> valid_multiplications;
    for (int position : potential_positions)
    {
        int mult_start = position;
        int exp_start = position + 3;
        int mult_end;
        if (line[exp_start] != '(')
            continue;
        
        int n_commas = 0;
        bool is_valid = false;
        int current_pos = exp_start+1;
        char current_char = line[current_pos];
        bool do_break = false;
        vector<char> valid_ints = {'1', '2', '3', '4', '5', '6', '7', '8', '9', '0'};

        if (find(valid_ints.begin(), valid_ints.end(), current_char) == valid_ints.end())
            continue; // First character is not an int
        
        while ((current_char != ')') and (n_commas < 2) and (!do_break))
        {
            if (current_char == ',')
                n_commas += 1;
            else
            {
                if (find(valid_ints.begin(), valid_ints.end(), current_char) == valid_ints.end())
                    do_break = true;
            }
            current_pos++;
            current_char = line[current_pos];
        }

        if ((n_commas == 1) and (do_break == false))
            if (current_char == ')')
                is_valid = true;

        if (!is_valid)
            continue;
        
        mult_end = current_pos;
        string valid_mult = line.substr(mult_start, mult_end - mult_start + 1);
        valid_multiplications.push_back(valid_mult);
    }

    return valid_multiplications;
}


int multiplyInputs(vector<string> inputs)
{
    // Input ~ mul(*,*)
    int sum = 0;

    for (string input : inputs)
    {
        string inner_values = input.substr(4, input.size() - 4 - 1);
        vector<int> values;
        for (string v_i : splitString(inner_values, ','))
            values.push_back(stoi(v_i));
        sum += values[0] * values[1];

    }
    return sum;
}

int part1(vector<string> input_vector)
{
    vector<string> validMultiplications;
    int sum = 0;
    for (string line : input_vector)
    {
        validMultiplications = validateMultiplications(line, findRepeatedStringIndicies(line, "mul"));
        sum += multiplyInputs(validMultiplications);
    }

    return sum;
}

int part2(vector<string> input_vector)
{
    vector<string> validMultiplications;
    int sum = 0;
    
    for (string line : input_vector)
    {
        validMultiplications = validateMultiplications(line, findPotentialMulsInValidRegions(line));
        sum += multiplyInputs(validMultiplications);
    }

    return sum;
}

int main()
{
    string input_filepath = "input.txt";
    //string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    return 0;
}