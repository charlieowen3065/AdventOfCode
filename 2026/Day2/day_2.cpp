#include "../../Basic/base.cpp"
using namespace std;


int
move(int from, int to)
{
    int movement = ((to-from) + 6) % 6;
    return (movement != 0) ? movement : 6;
}

int
getNumberOfWaypoints(string program, char waypoint)
{
    int num = 0;
    for (char point : program)
    {
        if (point == waypoint) num += 1;
    }
    return num;
}

int
part1(vector<string> & input_vector)
{
    int sum = 0;

    map<char, int> waypoint_map = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    char prev_instruction = 'r';

    for (char instruction : input_vector[0])
    {
        sum += move(
            waypoint_map[prev_instruction],
            waypoint_map[instruction]
        );
        prev_instruction = instruction;
    }


    return sum;
}

int
part2(vector<string> & input_vector)
{
    int sum = 0;
    string program = input_vector[0];

    vector<char> waypoints = {'r', 'o', 'y', 'g', 'b', 'v'};
    map<char, int> waypoint_map = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    char current_instruction = 'r';
    vector<char> used_waypoints = {};
    int mvmt = 0;

    int max_dist = 0;
    char max_dist_instruction;

    for (int i=0; i<waypoints.size(); i++)
    {
        mvmt = getNumberOfWaypoints(program, current_instruction) - 1;

        if (i == 0)
        {
            mvmt += 1;
        }

        sum += mvmt * 6;
        used_waypoints.push_back(current_instruction);

        for (char pt : waypoints)
        {
            if (std::find(used_waypoints.begin(), used_waypoints.end(), pt) != used_waypoints.end())
                continue; // already used
            if (std::find(program.begin(), program.end(), pt) == program.end())
                continue; // not in program

            if (move(waypoint_map[current_instruction], waypoint_map[pt]) > max_dist)
            {
                max_dist = move(waypoint_map[current_instruction], waypoint_map[pt]);
                max_dist_instruction = pt;
            }
        }

        if (max_dist_instruction == ' ')
            break;

        sum += move(waypoint_map[current_instruction], waypoint_map[max_dist_instruction]);
        current_instruction = max_dist_instruction;

        max_dist = 0;
        max_dist_instruction = ' ';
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

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}