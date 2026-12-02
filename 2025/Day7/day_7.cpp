#include "../../Basic/base.cpp"
using namespace std;

/**
 * Custom types, allowing for easy switching
 * (i.e switching from ints to longs)
*/

vector<int>
initialize_state(string inital_line)
{
    vector<int> state;
    for (char space : inital_line)
    {
        if (space == '.')
        {
            state.push_back(0);
        }
        else if (space == 'S')
        {
            state.push_back(1);
        }
        else
        {
            string space_str(1, space);
            throw runtime_error("No such defined character: " + space_str);
        }
    }
    return state;
}

int
count_hit_splitters(vector<int>& state, string& line)
{
    int n_dx = line.size();  // # open spaces for possible beams

    int n_splitters_hit = 0;

    for (int i=0; i<n_dx; i++)
    {
        if (line[i] == '.')
            continue;
        if (state[i] == 0)
            continue;
        if (state[i] == 8)
            continue;
        n_splitters_hit += 1;
    }

    return n_splitters_hit;
}

void
run_loop(vector<int>& state, string& line)
{
    int n_dx = line.size();  // # open spaces for possible beams

    for (int i=0; i<n_dx; i++)
    {
        if (line[i] == '.')
            continue;
        if (state[i] == 0)
            continue;
        // else, beam has hit splitter
        state[i] = 0;
        if (i != 0)
            state[i-1] = 1;
        if (i != n_dx-1)
            state[i+1] = 1;
    }
}

string
visualize_state(vector<int> state)
{
    string state_string;

    stringstream ss;
    for (int s_i : state)
    {
        if (s_i == 1)
            ss << "|";
        else if (s_i == 0)
            ss << ".";
        else
            throw runtime_error("No such state[i]: " + to_string(s_i));
    }

    state_string = ss.str();

    return state_string;
}

int
part1(vector<string> & input_vector)
{
    int sum = 0;

    int n_dx = input_vector[0].size();  // # open spaces for possible beams
    int n_lines = input_vector.size();

    vector<int> state = initialize_state(input_vector[0]);
    for (int i=1; i<n_lines; i++)
    {
        sum += count_hit_splitters(state, input_vector[i]);
        run_loop(state, input_vector[i]);
    }


    return sum;
}

int
part2(vector<string> & input_vector)
{
    int sum = 0;

    int n_dx = input_vector[0].size();  // # open spaces for possible beams
    int n_lines = input_vector.size();

    vector<vector<int>> all_states;

    vector<int> state = initialize_state(input_vector[0]);
    for (int i=1; i<n_lines; i++)
    {
        run_loop(state, input_vector[i]);
        all_states.push_back(state);
    }


    cout << "CORRECT" << endl;
    for (auto state_i : all_states)
        cout << visualize_state(state_i) <<  endl;

    cout << endl << "UPSIDE DOWN" << endl;
    for (int i=all_states.size()-1; i >= 0; i--)
    {
        cout << visualize_state(all_states[i]) <<  endl;
    }

    return sum;
}

int
main()
{
    auto start = chrono::high_resolution_clock::now();
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";
    // string input_filepath = "input_simpler.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}