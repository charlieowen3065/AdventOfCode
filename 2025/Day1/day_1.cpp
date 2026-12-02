#include "../../Basic/base.cpp"
using namespace std;

long MAX_VALUE = 100;
long FIRST_POINT = 50;
long DESIRED_VALUE = 0;

long mod(long a, long b) {
    return (a % b + b) % b;
}

long
turnDial(long starting_position, char direction, long movement)
{
    if (direction == 'R')
        return mod((starting_position + movement), MAX_VALUE);
    return mod((starting_position - movement), MAX_VALUE);
}

long
countPasses_old(long starting_position, char direction, long movement)
{
    int new_full_pos;
    if (direction == 'R')
        new_full_pos = starting_position + movement;
    else
        new_full_pos = starting_position - movement;

    // cout << "new_full_pos: " << new_full_pos << endl;
    if (new_full_pos > 0 && new_full_pos < 100)
    {
        return 0;
    }

    if (starting_position == 0 and movement < 100)
    {
        return 0;
    }

    if (new_full_pos < 0)
    {
        if (starting_position == 0)
            new_full_pos = (-1 * new_full_pos + 100) - 1;
        else
            new_full_pos = (-1 * new_full_pos + 100);
    }

    float div = new_full_pos / MAX_VALUE;
    int n_counts = (int)div;

    if (n_counts == 0 && new_full_pos == 0)
        n_counts = 1;

    return n_counts;
}

int
countPasses(int starting_position, char direction, int movement)
{
    int n_counts = 0;

    float div = (float)movement / (float)MAX_VALUE;
    int n_d = (int)div;
    float f_d = 100.0*(div - (float)n_d);
    int n_r = (int)f_d;

    if (direction == 'R')
        n_r = n_r;
    else
        n_r = -1 * n_r;

    int remainder_pos = starting_position + n_r; // position if only the remainder is considered

    n_counts += n_d;
    if ((remainder_pos > 99 and starting_position != 100) or (remainder_pos <= 0 and starting_position != 0))
    {
        n_counts += 1;
    }

    // cout << endl;
    // cout << "INSTRUCTION: " << direction << movement << endl;
    // cout << "start: " << starting_position << endl;
    // cout << "div:   " << div << endl;
    // cout << "n_d:   " << n_d << endl;
    // cout << "n_r:   " << n_r << endl;
    // cout << "r_pos: " << remainder_pos << endl;
    // cout << "START: " << starting_position << endl;
    // cout << "ENDING: " << remainder_pos << endl;
    // cout << "DELTA: " << n_d << endl;
    // cout << "SIGN: " << (starting_position/abs(starting_position))
    //      << " | " << (remainder_pos/abs(remainder_pos))  << endl;
    // cout << "N COUNTS: " << n_counts << endl;
    // cout << endl;

    // cout << "INSTRUCTION: " << direction << movement << endl;
    // cout << "START: " << starting_position << " || ENDING: " << remainder_pos << endl;
    // cout << "DELTA: " << n_d << " || "
    //         "SIGN: " << (starting_position/abs(starting_position))
    //         << " | " << (remainder_pos/abs(remainder_pos))  << endl;
    // cout << "N COUNTS: " << n_counts << endl;
    // cout << endl;

    cout << "INSTRUCTION: " << direction << movement << " | START: " << starting_position << endl;
    cout << "N COUNTS: " << n_counts << endl;
    cout << endl;

    return n_counts;
}

int part1(vector<string> & input_vector)
{
    int n_zeros = 0;
    long current_position = FIRST_POINT;
    long new_position;

    for (auto inp : input_vector)
    {
        char direction = inp[0];
        std::string values = inp.substr(1);
        long movement = stoi(values);

        new_position = turnDial(current_position, direction, movement);
        if (new_position == 0)
            n_zeros++;
        current_position = new_position;
    }

    return n_zeros;
}

int part2_OLD(vector<string> & input_vector)
{
    int n_passes = 0;
    long current_position = FIRST_POINT;
    long new_position;

    std::vector<int> true_n = {1,0,1,0,1,1,0,1,0,1};
    int i = 0;

    for (auto inp : input_vector)
    {
        char direction = inp[0];
        std::string values = inp.substr(1);
        long movement = stoi(values);

        // n_passes += countPasses(current_position, direction, movement);
        int n_temp = countPasses(current_position, direction, movement);
        // cout << "N :" << n_temp << " | " << true_n[i] << endl;
        i++;
        n_passes += n_temp;
        current_position = turnDial(current_position, direction, movement);
    }

    return n_passes;

    return 0;
}

int part2(vector<string> & input_vector)
{
    int wheel = 50;
    int sum = 0;
    bool isZero;

    for (auto inp : input_vector)
    {
        isZero = !wheel;
        char direction = inp[0];
        std::string values = inp.substr(1);
        long movement = stoi(values);

        wheel += (direction == 'L') ? -movement : movement;

        if (wheel < 0 && !isZero) sum++;
        sum += abs(wheel) / 100;
        if (!wheel) sum++;

        wheel = ((wheel % 100) + 100) % 100;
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
