#include "../../Basic/base.cpp"
using namespace std;

vector<vector<int>>
get_paper_roll_map(vector<string>& input_map)
{
    vector<vector<int>> paper_roll_map;

    for (string row : input_map)
    {
        vector<int> map_row;
        for (char obj : row)
        {
            if (obj == '.')
                map_row.push_back(0);
            else if (obj == '@')
                map_row.push_back(1);
            else
                throw runtime_error("BAD CHAR DEFINITION");
        }
        paper_roll_map.push_back(map_row);
    }

    return paper_roll_map;
}

int
number_adjacent_rolls(vector<vector<int>>& paper_roll_map, int row, int col)
{
    int n_adjacent_rolls = 0;

    int n_rows = paper_roll_map.size();
    int n_cols = paper_roll_map[0].size();

    // Top row
    if (row > 0)
    {
        if (col > 0)
            if (paper_roll_map[row-1][col-1] == 1) n_adjacent_rolls++;  // Left

        if (paper_roll_map[row-1][col] == 1) n_adjacent_rolls++;  // Center

        if (col < n_cols - 1)
            if (paper_roll_map[row-1][col+1] == 1) n_adjacent_rolls++;  // Right
    }

    // Middle row
    if (col > 0)
        if (paper_roll_map[row][col-1] == 1) n_adjacent_rolls++;  // Left
    if (col < n_cols - 1)
        if (paper_roll_map[row][col+1] == 1) n_adjacent_rolls++;  // Right

    // Bottom row
    if (row < n_rows - 1)
    {
        if (col > 0)
            if (paper_roll_map[row+1][col-1] == 1) n_adjacent_rolls++;  // Left

        if (paper_roll_map[row+1][col] == 1) n_adjacent_rolls++;  // Center

        if (col < n_cols - 1)
            if (paper_roll_map[row+1][col+1] == 1) n_adjacent_rolls++;  // Right
    }

    return n_adjacent_rolls;
}

int part1(vector<string> & input_vector)
{

    int sum = 0;

    vector<vector<int>> paper_roll_map = get_paper_roll_map(input_vector);

    int n_rows = paper_roll_map.size();
    int n_cols = paper_roll_map[0].size();

    for (int i = 0; i < n_rows; i++)
    {
        for (int j = 0; j < n_cols; j++)
        {
            if ((paper_roll_map[i][j] == 1) and (number_adjacent_rolls(paper_roll_map, i, j) < 4))
            {
                sum += 1;
            }
        }
    }

    return sum;
}

vector<vector<int>>
update_map(vector<vector<int>> paper_roll_map, int& total_removed)
{
    // Copy vector to updated map
    vector<vector<int>> updated_map = paper_roll_map;

    int n_rows = paper_roll_map.size();
    int n_cols = paper_roll_map[0].size();

    for (int i = 0; i < n_rows; i++)
    {
        for (int j = 0; j < n_cols; j++)
        {
            if (paper_roll_map[i][j] == 0)
                continue;

            if (number_adjacent_rolls(paper_roll_map, i, j) < 4)
            {
                total_removed += 1;
                updated_map[i][j] = 0;
            }
        }
    }

    return updated_map;
}

int part2(vector<string> & input_vector)
{

    int sum = 0;
    int prev_sum;
    int diff;

    vector<vector<int>> paper_roll_map = get_paper_roll_map(input_vector);

    int MAX_ITER = 10000000;
    for (int i=0; i<MAX_ITER; i++)
    {
        prev_sum = sum;
        paper_roll_map = update_map(paper_roll_map, sum);
        diff = sum - prev_sum;

        if (diff == 0)
            break;
    }

    return sum;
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