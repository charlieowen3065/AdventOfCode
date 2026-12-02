#include "../../Basic/base.cpp"
using namespace std;

/**
 * Custom types, allowing for easy switching
 * (i.e switching from ints to longs)
*/
using cint = int;
using cfloat = double;

vector<long>
splitLongString_temp(std::string str, char delimiter)
{
    // Using str in a string stream
    std::stringstream ss(str);
    std::vector<long> res;
    std::string token;
    while (getline(ss, token, delimiter)) {
        if (token == "")
            continue;
        res.push_back(std::stoll(token));
    }
    return res;
}

std::vector<std::string> splitString_temp(std::string str, char delimiter)
{
    // Using str in a string stream
    std::stringstream ss(str);
    std::vector<std::string> res;
    std::string token;
    while (getline(ss, token, delimiter)) {
        if (token == "")
            continue;
        res.push_back(token);
    }
    return res;
}

pair<vector<vector<long>>, vector<string>>
get_values_and_operations(vector<string> & input_vector)
{
    vector<vector<long>> values;
    vector<string> operations;

    vector<long> values_i;

    for (string line : input_vector)
    {
        cout << line << endl;
        if ((line[0] == '*') or (line[1] == '+'))
        {
            operations = splitString_temp(line, ' ');
        }
        else
        {
            values_i = splitLongString_temp(line,' ');
            values.push_back(values_i);
        }
    }

    return make_pair(values, operations);
}

long
perform_operation(vector<vector<long>>& values, vector<string>& operations, int index)
{
    long n_values = values.size();
    long total;
    if (operations[index] == "*")
    {
        total = 1;
        cout << "VALUES (*): ";
        for (int i=0; i<n_values; i++)
        {
            cout << values[i][index] << ", ";
            total *= values[i][index];
        }
        cout << " = " << total << endl;
    }
    else if (operations[index] == "+")
    {
        total = 0;
        cout << "VALUES (+): ";
        for (int i=0; i<n_values; i++)
        {
            cout << values[i][index] << ", ";
            total += values[i][index];
        }
        cout << " = " << total << endl;
        cout << endl;
    }
    else
    {
        throw runtime_error("No such operator: " + operations[index]);
    }

    return total;
}

vector<string>
get_operations(vector<string> & input_vector)
{
    int n_lines = input_vector.size();
    vector<string> operations = splitString_temp(input_vector[n_lines-1], ' ');
    return operations;
}

long
get_proper_long(vector<long> v, int n_digits=3)
{
    if (n_digits == 3)
    {
        if (v[2] == 0)
        {
            if (v[1] == 0)
            {
                return v[0];
            }
            return 10*v[0] + v[1];
        }
        return 100 * v[0] + 10*v[1] + v[2];
    }

    if (v[3] == 0)
    {
        if (v[2] == 0)
        {
            if (v[1] == 0)
            {
                return v[0];
            }
            return 10*v[0] + v[1];
        }
        return 100*v[0] + 10*v[1] + v[2];
    }
    return 1000*v[0] + 100*v[1] + 10*v[2] + v[3];
}

vector<vector<long>>
get_problem_sets_OLD(vector<string> & input_vector, vector<string>& operations)
{
    int n_lines = input_vector.size();
    int n_chars = input_vector[0].size();
    int n_problems = operations.size();

    // Initialize
    vector<vector<vector<long>>> all_values;
    vector<vector<long>> line_values;
    vector<long> values_j;
    for (int i = 0; i < n_lines-1; i++)
    {
        line_values.clear();
        for (int j = 0; j < n_chars; j++)
        {
            if (j % 4 != 3)
            {
                if (input_vector[i][j] == ' ')
                {
                    values_j.push_back(0);
                }
                else
                {
                    long value = input_vector[i][j] - '0';
                    values_j.push_back(value);
                }
            }
            else  // column break
            {
                line_values.push_back(values_j);
                values_j.clear();
            }
        }
        line_values.push_back(values_j);
        values_j.clear();
        all_values.push_back(line_values);
    }

    for (int i=0; i<all_values.size(); i++)
    {
        cout << "LINE: " << i << endl;
        for (int j=0; j<all_values[0].size(); j++)
        {
            cout << "    Set: " << j << endl;
            for (int k=0; k<all_values[0][0].size(); k++)
            {
                cout << "        Digit: " << k << " = " << all_values[i][j][k] << endl;
            }
        }
    }

    int n_digits = all_values[0][0].size();
    vector<vector<long>> values;
    vector<long> line_values_2;

    vector<long> long_digits;

    cout << "all_values.size():       " << all_values.size() << endl;
    cout << "all_values[0].size():    " << all_values[0].size() << endl;
    cout << "all_values[0][0].size(): " << all_values[0][0].size() << endl;

    for (int digit_i=0; digit_i<n_digits; digit_i++)
    {
        cout << "digit_i: " << digit_i << endl;
        for (int set_i=0; set_i<n_problems; set_i++)
        {
            cout << "    set_i: " << set_i << endl;
            long_digits.clear();
            for (int line_i=0; line_i<n_digits; line_i++)
            {
                cout << "        line_i: " << line_i << endl;
                long_digits.push_back(all_values[line_i][set_i][digit_i]);
            }
            line_values_2.push_back(get_proper_long(long_digits, n_digits));
        }
        values.push_back(line_values_2);
        line_values_2.clear();
    }

    return values;

}

vector<vector<long>>
get_problem_sets(vector<string> & input_vector, vector<string>& operations)
{

    int n_lines = input_vector.size();
    int n_chars = input_vector[0].size();
    int n_problems = operations.size();

    vector<vector<long>> problem_sets;
    vector<long> set_values;
    vector<long> vertical_values;

    int set_i = 0;
    char I_ij;
    long v_ij;
    long v_j;
    bool blank_column;
    for (int j=0; j<n_chars; j++)
    {
        blank_column = true;
        vertical_values.clear();

        // Go through each vertical value in the j-th column
        for (int i=0; i<n_lines-1; i++)
        {
            I_ij = input_vector[i][j];
            if (I_ij == ' ') // blank => 0
            {
                vertical_values.push_back(0);
            }
            else  // Convert char to long
            {
                v_ij = I_ij - '0';
                vertical_values.push_back(v_ij);
                blank_column = false;
            }
        }

        // If the column is blank, move on
        if (blank_column)
        {
            set_i++;
            problem_sets.push_back(set_values);
            set_values.clear();
            continue;
        }

        // If column is not blank, make to a proper long
        v_j = get_proper_long(vertical_values, n_lines-1);
        set_values.push_back(v_j);
    }
    problem_sets.push_back(set_values);

    return problem_sets;
}

long
part1(vector<string> & input_vector)
{
    long sum = 0;

    // Get vector of values and vector of operations
    pair<vector<vector<long>>, vector<string>> values_operations = get_values_and_operations(input_vector);
    vector<vector<long>> values = values_operations.first;
    vector<string> operations = values_operations.second;

    int n_operations = operations.size();

    for (int index=0; index < n_operations; index++)
    {
        sum += perform_operation(values, operations, index);
    }

    return sum;
}

long
part2(vector<string> & input_vector)
{
    long sum = 0;

    vector<string> operations = get_operations(input_vector);
    vector<vector<long>> values = get_problem_sets(input_vector, operations);

    int n_operations = operations.size();
    int n_values;

    vector<long> problem_values;
    long problem_solution;

    for (int index=0; index < n_operations; index++)
    {
        if (operations[index] == "+")
            problem_solution = 0;
        else if (operations[index] == "*")
            problem_solution = 1;
        else
            throw runtime_error("No such operator: " + operations[index]);

        n_values = values[index].size();
        for (int vi=0; vi < n_values; vi++)
        {
            if (operations[index] == "+")
                problem_solution += values[index][vi];
            else if (operations[index] == "*")
                problem_solution *= values[index][vi];
        }
        sum += problem_solution;
    }

    return sum;
}

int
main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // long solution = part1(input_vector);
    long solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}