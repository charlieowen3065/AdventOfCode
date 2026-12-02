#include "../../Basic/base.cpp"
using namespace std;

vector<int> compteSpacing(vector<int> vec)
{
    vector<int> spaces;
    int N = vec.size();
    for (int i=0; i<N-1; i++)
    {
        spaces.push_back(vec[i+1]-vec[i]);
    }

    return spaces;
}

bool isSafe(vector<int> level_spacing)
{
    // 1 <= delta <= 3;
    // abs(sum[x]) == sum[abs(x)]
    vector<int> abs_space;
    int abs_sum = 0;
    int sum_abs = 0;
    for (int space_i : level_spacing)
    {
        abs_space.push_back(abs(space_i));
        abs_sum += space_i; 
        sum_abs += abs(space_i);
    }
    
    if ((*min_element(abs_space.begin(), abs_space.end()) < 1) or (*max_element(abs_space.begin(), abs_space.end()) > 3))
    {
        // cout << "!(1 <= delta <= 3)" << endl;
        return false;
    }
    
    if (sum_abs != abs(abs_sum))
    {
        // cout << "abs(sum[x]) != sum[abs(x)]" << endl;
        // cout << "  abs(sum[x]): " << abs(abs_sum) << " | sum[abs(x)]: " << sum_abs << endl;
        return false;
    }
    else
        return true;
}

vector<int> copyWithout_i(vector<int> vec, int index)
{
    vector<int> vector_without_i;
    for (int i=0; i<vec.size(); i++)
        if (i != index)
            vector_without_i.push_back(vec[i]);
    return vector_without_i;
}

bool areAnySafe(vector<int> original_levels)
{
    int N = original_levels.size();
    vector<int> new_levels;
    vector<int> new_spacing;
    for (int el_remove=0; el_remove<N; el_remove++)
    {
        new_levels = copyWithout_i(original_levels, el_remove);
        new_spacing = compteSpacing(new_levels);
        if (isSafe(new_spacing))
            return true;
    }
    return false;
}


int part1(vector<string> input_vector)
{
    int num_safe_reports = 0;
    for (string report : input_vector)
    {
        vector<string> levels_strs = splitString(report, ' ');
        vector<int> levels;
        for (string level : levels_strs)
            levels.push_back(stoi(level));
        vector<int> spacing = compteSpacing(levels);
        bool safe = isSafe(spacing);
        if (safe)
            num_safe_reports += 1;

    }

    return num_safe_reports;
}

int part2(vector<string> input_vector)
{
    int count = 0;
    int num_safe_reports = 0;
    for (string report : input_vector)
    {
        // cout << "Report #" << count+1 << endl;
        // Get vector of levels
        vector<string> levels_strs = splitString(report, ' ');
        vector<int> levels;
        for (string level : levels_strs)
            levels.push_back(stoi(level));
        
        // Check if original is safe
        vector<int> spacing = compteSpacing(levels);
        bool safe = isSafe(spacing);
        if (safe)
            num_safe_reports += 1;
        else if (areAnySafe(levels))
            num_safe_reports += 1;
        
        
        // cout << endl;
        count += 1;
    }

    return num_safe_reports;

    return 0;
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