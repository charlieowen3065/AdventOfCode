#include "../../Basic/base.cpp"
using namespace std;


int
part1(vector<string> & input_vector)
{
    int sum = 0;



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