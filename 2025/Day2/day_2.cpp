#include "../../Basic/base.cpp"
using namespace std;

vector<long>
get_ids(string range)
{
    vector<string> first_last = splitString(range, '-');
    long first_i = std::stol(first_last[0]);
    long last_i = std::stol(first_last[1]);

    vector<long> ids;
    for (long i = first_i; i <= last_i; i++)
        ids.push_back(i);

    return ids;
}

long
invalid_id_doubles(long id)
{
    long L = to_string(id).length();

    if (L % 2 != 0)  // L is odd
        return 0;

    long first_half = stol(to_string(id).substr(0, L / 2));
    long last_half = stol(to_string(id).substr(L / 2));

    if (first_half == last_half)
        return id;

    return 0;
}

vector<long>
get_factors(long id_length)
{
    vector<long> factors;
    for (int i = 1; i * i <= id_length; ++i) {
        if (id_length % i == 0) {
            factors.push_back(i);
            if (i * i != id_length) {
                factors.push_back(id_length / i);
            }
        }
    }
    return factors;
}

bool allElementsEqual(const std::vector<long>& vec) {
    if (vec.empty()) {
        return true;
    }
    return std::all_of(vec.begin(), vec.end(), [&](long value) {
        return value == vec[0];
    });
}

string
split_string(string str, int start, int length)
{
    return str.substr(start, length);
}

bool
split_id_invalid(long id, long L, long factor)
{
    long n_splits = L / factor;
    vector<long> splits;
    int start_idx;
    string id_str = to_string(id);

    for (int i = 0; i < n_splits; i++)
    {
        start_idx = i * factor;
        long split_i = stol(split_string(id_str, start_idx, factor));
        splits.push_back(split_i);
    }

    if (allElementsEqual(splits) and splits.size() > 1)
        return true;
    return false;
}

long
invalid_id_multiples(long id)
{
    long L = to_string(id).length();

    vector<long> L_factors = get_factors(L);
    for (auto f : L_factors)
    {
        if (split_id_invalid(id, L, f))
        {
            return id;
        }
    }
    return 0;
}


long part1(vector<string> & input_vector)
{

    long sum = 0;

    vector<string> ranges = splitString(input_vector[0], ',');
    for (auto range : ranges)
    {
        for (auto id : get_ids(range))
        {
            sum += invalid_id_doubles(id);
        }
    }

    return sum;
}

long part2(vector<string> & input_vector)
{

    long sum = 0;

    vector<string> ranges = splitString(input_vector[0], ',');
    for (auto range : ranges)
    {
        for (auto id : get_ids(range))
        {
            sum += invalid_id_multiples(id);
        }
    }

    return sum;
}

int main()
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