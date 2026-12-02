#include "../../Basic/base.cpp"
using namespace std;

tuple<vector<int>, vector<vector<int>>, vector<int>>
get_machine_inputs(string & input_line)
{
    vector<string> first_split = splitString(input_line, ' ');

    // First string -> indicator lights
    vector<int> indicator_lights;
    for (int i=1; i<first_split[0].size()-1; i++)
    {
        if (first_split[0][i] == '.')
            indicator_lights.push_back(-1);
        else if (first_split[0][i] == '#')
            indicator_lights.push_back(1);
        else
            throw runtime_error("No defined light-type " + first_split[0][i]);
    }

    // Last string -> joltages
    string joltages_string = first_split[-1].substr(1, first_split[-1].length()-2);
    vector<int> joltages = splitIntString(joltages_string, ',');

    // Middle strings -> buttons
    vector<vector<int>> buttons;
    string button_i_str;
    vector<int> button_i;
    for (int i=1; i<first_split.size()-1; i++)
    {
        button_i_str = first_split[i].substr(1, first_split[i].length()-2);
        button_i = splitIntString(button_i_str, ',');
        buttons.push_back(button_i);
    }

    return make_tuple(indicator_lights, buttons, joltages);
}

void
press_button(vector<int>& indicator_lights, vector<int>& button)
{
    for (int light_i : button)
        indicator_lights[light_i] * -1;
}

int
get_fewest_presses(vector<int>& indicator_light_final, vector<vector<int>>& buttons)
{
    int n_lights = indicator_light_final.size();
    vector<int> indicator_light;
    for (int i=0; i<n_lights; i++)
        indicator_light.push_back(0);
}


int
part1(vector<string> & input_vector)
{
    int sum = 0;

    int n_machines = input_vector.size();
    tuple<vector<int>, vector<vector<int>>, vector<int>> inputs;
    vector<int> indicator_lights;
    vector<vector<int>> buttons;

    for (int i=0; i<n_machines; i++)
    {
        inputs = get_machine_inputs(input_vector[i]);
        indicator_lights = get<0>(inputs);
        buttons = get<1>(inputs);



    }


    return sum;
}

int
part2(vector<string> & input_vector)
{
    int sum = 0;



    return sum;
}

int
main()
{
    auto start = chrono::high_resolution_clock::now();
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}