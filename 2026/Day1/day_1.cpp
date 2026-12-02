#include "../../Basic/base.cpp"
using namespace std;


int
part1(vector<string> & input_vector)
{
    int sum = 0;

    map<int, int> id_map;
    int id;
    for (auto id_str : input_vector)
    {
        id = std::stoi(id_str);
        if (id_map.find(id) != id_map.end())
        {
            id_map[id] += 1;
        }
        else
        {
            id_map[id] = 1;
        }
    }

    vector<int> top_3 = {0, 0, 0};

    for (const auto& [id_i, num_id_i] : id_map)
    {
        if (num_id_i > id_map[top_3[0]])
        {
            top_3[2] = top_3[1];
            top_3[1] = top_3[0];
            top_3[0] = id_i;
        }
        else if (num_id_i > id_map[top_3[1]])
        {
            top_3[2] = top_3[1];
            top_3[1] = id_i;
        }
        else if (num_id_i > id_map[top_3[2]])
        {
            top_3[2] = id_i;
        }
    }

    sum = top_3[0] * top_3[1] * top_3[2];

    return sum;
}

int
part2(vector<string> & input_vector)
{
    int sum = 0;

    map<int, int> id_map;
    int id;
    for (auto id_str : input_vector)
    {
        id = std::stoi(id_str);
        if (id_map.find(id) != id_map.end())
        {
            id_map[id] += 1;
        }
        else
        {
            id_map[id] = 1;
        }
    }

    vector<int> bottom_3 = {1000, 1000, 1000};

    int n1 = 1000;
    int n2 = 1000;
    int n3 = 1000;

    for (const auto& [id_i, num_id_i] : id_map)
    {

        if (num_id_i < 1) // Added to avoid a bug
            continue;

        if (num_id_i < n1)
        {
            bottom_3[2] = bottom_3[1];
            bottom_3[1] = bottom_3[0];
            bottom_3[0] = id_i;
        }
        else if (num_id_i < n2)
        {
            bottom_3[2] = bottom_3[1];
            bottom_3[1] = id_i;
        }
        else if (num_id_i < n3)
        {
            bottom_3[2] = id_i;
        }
        n1 = id_map[bottom_3[0]];
        n2 = id_map[bottom_3[1]];
        n3 = id_map[bottom_3[2]];

    }

    sum = bottom_3[0] * bottom_3[1] * bottom_3[2];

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