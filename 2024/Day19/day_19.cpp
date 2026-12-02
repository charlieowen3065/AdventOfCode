#include "../../Basic/base.cpp"
using namespace std;

pair<vector<string>, vector<string>>
getPatternsAndDesigns(vector<string> & input)
{
    vector<string> patterns = splitString(input[0], ',');
    vector<string> designs;
    for (auto i=2; i<input.size(); i++)
        designs.push_back(input[i]);
    
    return make_pair(patterns, designs);
}

bool
designPossible(vector<string> patterns, string design)
{
    // Get all the possible starting patterns
    vector<string> startingPatterns;
    for (string pattern : patterns)
    {
        bool doAdd = true;
        int place = 0;
        for (char stripe : pattern)
        {
            if (stripe != design[place]) {doAdd = false; break;}
            place++;
        }
        if (doAdd)
            startingPatterns.push_back(pattern);
    }
    // If not possible starting patterns, return false
    if (startingPatterns.size() == 0)
        return false;
    
    

}

int part1(vector<string> & input_vector)
{
    

    return 0;
}

int part2(vector<string> & input_vector)
{

    return 0;
}

int main()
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