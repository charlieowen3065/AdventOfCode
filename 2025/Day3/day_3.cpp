#include "../../Basic/base.cpp"
#include <cassert>
using namespace std;

vector<int>
get_voltages(string bank_string)
{
    vector<int> bank;
    int voltage;

    for (char voltage_char : bank_string)
    {
        voltage = voltage_char - '0';
        bank.push_back(voltage);
    }

    return bank;
}

int
get_largest_voltage(vector<int> bank)
{
    int n_voltages = bank.size();

    // Get largest first occurring digit
    int first_digit = 0;
    int first_index;

    for (int i = 0; i < n_voltages-1; i++)
    {
        if (bank[i] > first_digit)
        {
            first_digit = bank[i];
            first_index = i;
        }

        if (first_digit == 9)
        {
            break;
        }
    }

    // Get largest digit following this one
    int second_digit = 0;

    for (int i = first_index+1; i < n_voltages; i++)
    {
        if (bank[i] > second_digit)
        {
            second_digit = bank[i];
        }

        if (second_digit == 9)
        {
            break;
        }
    }

    return (first_digit * 10) + second_digit;

}

tuple<int, int>
get_largest_voltage_in_sub_bank(vector<int> bank, int start, int length)
{
    int largest_voltage = 0;
    int index = 0;
    for (int i = start; i <= length; i++)
    {
        // cout << "i: " << i << endl;
        if (bank[i] > largest_voltage)
        {
            largest_voltage = bank[i];
            index = i;
        }

        if (largest_voltage == 9)
        {
            break;
        }
    }

    return std::make_tuple(index, largest_voltage);
}

long
get_largest_12_digit_voltage(vector<int> bank)
{
    int start_index = 0;
    int index = 0;
    int digit;
    vector<int> digits;

    for (int i = 0; i < 12; i++)
    {
        int length = bank.size() - (12 - i);
        tuple<int, int> ith_set = get_largest_voltage_in_sub_bank(bank, start_index, length);

        index = get<0>(ith_set);
        digit = get<1>(ith_set);

        start_index = index + 1;

        digits.push_back(digit);
    }

    long voltage = 0;
    for (int d : digits)
        voltage = voltage * 10 + d;

    return voltage;
}

int part1(vector<string> & input_vector)
{
    int sum = 0;

    vector<int> bank;
    for (string bank_string : input_vector)
    {
        bank = get_voltages(bank_string);
        sum += get_largest_voltage(bank);
    }

    return sum;
}

long part2(vector<string> & input_vector)
{
    long sum = 0;

    vector<int> bank;
    for (string bank_string : input_vector)
    {
        bank = get_voltages(bank_string);
        sum += get_largest_12_digit_voltage(bank);
        // sum += get_largest_12_digit_voltage_CORRECT(bank);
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
    long solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}
