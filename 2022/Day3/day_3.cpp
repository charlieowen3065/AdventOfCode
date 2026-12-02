#include "../../Basic/base.cpp"
using namespace std;

vector<string> splitRucksack(string rucksack_str)
{
    int str_length = rucksack_str.length();
    int half_length = str_length / 2;
    

    return {"A", "B"};
}


int part1(vector<string> input_vector)
{
    

    return 0;
}

int part2(vector<string> input_vector)
{

    return 0;
}

int main()
{
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "M: " << input_vector[0] << endl;
    cout << "M: " << input_vector[0] << endl;

    cout << "Solution: " << solution << endl;

    return 0;
}