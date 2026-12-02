#include "../../Basic/base.cpp"
using namespace std;


int singleScore_p1(string input_pair)
{
    // A,X == Rock
    // B,Y = Paper
    // C,Z = Scissors
    int score = 0;
    char opp = input_pair[0];
    char res = input_pair[2];

    if (res == 'X')
    {
        // ROCK
        score += 1;
        if (opp == 'A')
            score += 3;
        else if (opp == 'B')
            score += 0;
        else if (opp == 'C')
            score += 6;
    }
    else if (res == 'Y')
    {
        // PAPER
        score += 2;
        if (opp == 'B')
            score += 3;
        else if (opp == 'C')
            score += 0;
        else if (opp == 'A')
            score += 6;
    }
    else if (res == 'Z')
    {
        // SCISSORS
        score += 3;
        if (opp == 'C')
            score += 3;
        else if (opp == 'A')
            score += 0;
        else if (opp == 'B')
            score += 6;
    }
    return score;
}

int singleScore_p2(string input_pair)
{
    // A == Rock (1)
    // B = Paper (2)
    // C = Scissors (3)

    // X = Loss
    // Y = Draw
    // Z = Win

    int score = 0;
    char opp = input_pair[0];
    char res = input_pair[2];

    if (res == 'X')
    {
        score += 0;
        if (opp == 'A')
            score += 3;
        else if (opp == 'B')
            score += 1;
        else if (opp == 'C')
            score += 2;
    }
    else if (res == 'Y')
    {
        score += 3;
        if (opp == 'A')
            score += 1;
        else if (opp == 'B')
            score += 2;
        else if (opp == 'C')
            score += 3;
    }
    else if (res == 'Z')
    {
        score += 6;
        if (opp == 'A')
            score += 2;
        else if (opp == 'B')
            score += 3;
        else if (opp == 'C')
            score += 1;
    }

    return score;

}

int part1(vector<string> input_vector)
{
    int score = 0;

    for (string inp_pair : input_vector)
    {
        score += singleScore_p1(inp_pair);
        cout << "inp_pair: " << inp_pair << endl;
        cout << "s: " << score << endl;
    }

    return score;
}

int part2(vector<string> input_vector)
{

    int score = 0;

    for (string inp_pair : input_vector)
    {
        score += singleScore_p2(inp_pair);
        cout << "inp_pair: " << inp_pair << endl;
        cout << "s: " << score << endl;
    }

    return score;
}

int main()
{
    string input_filepath = "input_p1.txt";
    //string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part2(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    return 0;
}