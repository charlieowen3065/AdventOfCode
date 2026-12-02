#include "../../Basic/base.cpp"
using namespace std;

pair<vector<pair<long, long>>, vector<long>>
get_ranges_and_values(vector<string> & input_vector)
{
    vector<pair<long, long>> ranges;
    vector<long> values;

    int n_rows = input_vector.size();

    int counter = 0;
    for (int i=0; i<n_rows; i++)
    {
        counter ++;
        if (input_vector[i] == "")
            break;
        vector<string> split = splitString(input_vector[i], '-');
        pair<long, long> range_pair_i = make_pair(stol(split[0]), stol(split[1]));
        ranges.push_back(range_pair_i);
    }
    for (int i=counter; i<n_rows; i++)
    {
        long value = stol(input_vector[i]);
        values.push_back(value);
    }

    return make_pair(ranges, values);
}

bool
is_in_valid_range(vector<pair<long, long>>& ranges, long& value)
{
    for (pair<long, long> range : ranges)
    {
        if ((value >= range.first) && (value <= range.second))
            return true;
    }
    return false;
}

bool
ranges_overlap(pair<long, long> range_1, pair<long, long> range_2)
{
    if ((range_1.first <= range_2.second) and (range_2.first <= range_1.second))
        return true;
    return false;
}

pair<long, long>
get_new_encompassing_range(pair<long, long> range_1, pair<long, long> range_2)
{
    long min_value = min(range_1.first, range_2.first);
    long max_value = max(range_1.second, range_2.second);
    return make_pair(min_value, max_value);
}

vector<pair<long, long>>
combine_overlapping_ranges(vector<pair<long, long>>& ranges)
{
    vector<pair<long, long>> unique_ranges = {ranges[0]};

    int n_ranges = ranges.size();
    int n_unique_ranges;
    int n_overlap;

    for (int i=0; i<n_ranges; i++)
    {
        n_unique_ranges = unique_ranges.size();
        n_overlap = 0;
        for (int j=0; j<n_unique_ranges; j++)
        {
            if (ranges_overlap(ranges[i], unique_ranges[j]))
            {
                unique_ranges[j] = get_new_encompassing_range(ranges[i], unique_ranges[j]);
                n_overlap ++;
            }
        }
        if (n_overlap == 0)
        {
            unique_ranges.push_back(ranges[i]);
        }
    }

    return unique_ranges;
}

long
count_ranges(vector<pair<long, long>>& ranges)
{
    long n = 0;

    for (auto range : ranges)
        n += (range.second - range.first + 1);

    return n;
}


int part1(vector<string> & input_vector)
{

    int sum = 0;

    pair<vector<pair<long, long>>, vector<long>> extracted = get_ranges_and_values(input_vector);
    vector<pair<long, long>> ranges = extracted.first;
    vector<long> values = extracted.second;

    for (long value : values)
        if (is_in_valid_range(ranges, value))
            sum++;

    return sum;
}

long part2(vector<string> & input_vector)
{

    pair<vector<pair<long, long>>, vector<long>> extracted = get_ranges_and_values(input_vector);
    vector<pair<long, long>> ranges = extracted.first;

    vector<pair<long, long>> unique_ranges = combine_overlapping_ranges(ranges);
    int n_ranges = unique_ranges.size();
    int prev_n_ranges;
    int diff;

    int MAX_ITER = 100;
    for (int i=0; i<MAX_ITER; i++)
    {
        prev_n_ranges = n_ranges;
        unique_ranges = combine_overlapping_ranges(unique_ranges);
        n_ranges = unique_ranges.size();

        diff = prev_n_ranges - n_ranges;
        if (diff == 0)
            break;
    }
    long sum = count_ranges(unique_ranges);
    return sum;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    long solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}