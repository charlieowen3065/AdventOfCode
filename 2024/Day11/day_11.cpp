#include "../../Basic/base.cpp"
using namespace std;

vector<string> splitStone(string stone)
{
    long long N = stone.size();
    string LHS = "";
    string RHS = "";
    for (long long i=0; i<N/2; i++)
        LHS += stone[i];
    for (long long i=N/2; i<N; i++)
        RHS += stone[i];
    return {to_string(stoll(LHS)), to_string(stoll(RHS))};
}

vector<string> followRule(string stone)
{
    // cout << "STONE " << stone << endl;
    vector<string> outStone;
    if (stone == "0")
        outStone = {"1"};
    else if (stone.size() % 2 == 0)
        outStone = splitStone(stone);
    else
    {
        long long stone_v = stoll(stone)*(long)2024; outStone = {to_string(stone_v)};
    }
    // cout << "  NEW: ";
    // for (auto s : outStone)
    //     cout << s << " ";
    // cout << endl;

    return outStone;
}

vector<string> blink(vector<string> currentInput)
{
    vector<string> newInput;
    for (string inp : currentInput)
        for (auto newInp : followRule(inp))
            newInput.push_back(newInp);
    return newInput;
}

long long part1(vector<string> & input_vector)
{
    vector<string> currentInput = splitString(input_vector[0], ' ');
    cout << endl << "INITIAL" << endl;
    for (auto s : currentInput)
        cout << s << " ";
    cout << endl;
    long long nBlinks = 25;
    for (long long i=0; i<nBlinks; i++)
    {
        currentInput = blink(currentInput);
        cout << endl << "POST BLINK " << i+1 << endl;
    }

    return currentInput.size();
}

vector<int> followRuleForDigit(string digit, int maxBlinks)
{
    cout << "START: " << digit << endl;
    vector<string> stones = {digit};
    vector<int> numStones = {1};
    for (int i=0; i<maxBlinks; i++)
    {
        stones = blink(stones);
        numStones.push_back(stones.size());
    }
    cout << "END" << endl;
    return numStones;
}

map<string, vector<int>> getStoneLivesForDigits(int maxBlinks)
{
    vector<string> digits = {"1", "2", "3", "4", "5", "6", "7", "8", "9"};
    map<string, vector<int>> digitLives;
    for (string digit : digits)
        digitLives[digit] = followRuleForDigit(digit, maxBlinks);
    return digitLives;
}

long long part2(vector<string> & input_vector)
{
    int nBlinks = 75;
    map<string, vector<int>> digitLives = getStoneLivesForDigits(nBlinks);
    cout << "DONE" << endl;
    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // long long solution = part1(input_vector);
    long long solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}