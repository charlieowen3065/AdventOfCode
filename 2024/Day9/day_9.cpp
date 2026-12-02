#include "../../Basic/base.cpp"
using namespace std;

int ctoi(char c) {return (int)c - 48;}

long bruteForce(string & input)
{
    vector<string> newString;
    int input_value = 0;
    int nFreeSpaces = 0;
    int nOccupiedSpaces = 0;
    for (int i=0; i<input.size(); i++)
    {
        if (i%2==0)
            {for (int j=0; j<ctoi(input[i]); j++) {newString.push_back(to_string(input_value));} input_value++; nOccupiedSpaces++;}
        else
            {for (int j=0; j<ctoi(input[i]); j++) {newString.push_back(".");} nFreeSpaces++;}
    }

    int currentSpot = 0;
    int backSpot = newString.size()-1;
    int takenFreeSpaceCounter = 0;
    while((takenFreeSpaceCounter < nFreeSpaces) and (currentSpot < backSpot))
    {
        if (newString[currentSpot] != ".")
            {currentSpot++; continue;}
        if (newString[backSpot] == ".")
            {backSpot--; continue;}
        
        newString[currentSpot] = newString[backSpot];
        newString[backSpot] = ".";
        currentSpot ++; backSpot--;
    }

    long sum = 0;
    for (int i=0; i<newString.size(); i++)
        if (newString[i] == ".")
            sum += 0;
        else
            {sum += (long)i*stol(newString[i]); cout << "SUM : " << sum << endl;}
    return sum;
}

long bruteForcePart2(string & input)
{
    vector<pair<int, int>> newString;
    int input_value = 0;
    int nFreeSpaces = 0;
    int nOccupiedSpaces = 0;
    for (int i=0; i<input.size(); i++)
    {
        int N = ctoi(input[i]);
        if (i%2==0)
            {newString.push_back(make_pair(input_value, N)); input_value++; nOccupiedSpaces++;}
        else
            {newString.push_back(make_pair(-1, N)); nFreeSpaces++;}
    }

    // cout << "INPUT : " << endl;
    // cout << input << endl;
    cout << "NEW STRING : " << endl;
    for (auto pi : newString)
        for (int i=0; i<pi.second; i++)
            cout << pi.first << " ";
    cout << endl;

    int value;
    int nVals;
    int frontValue;
    int frontNvals;
    for (int j=newString.size()-1; j>0; j--)
    {
        value = newString[j].first;
        nVals = newString[j].second;
        if (value == -1)
            continue;
        else
        {
            for (int i=0; i<j; i++)
            {
                frontValue = newString[i].first;
                frontNvals = newString[i].second;
                if (frontValue != -1)
                    continue;
                if (frontNvals < nVals)
                    continue;
                
                // Move and split
                int new_value = value;
                int new_N = nVals;
                int split_N = frontNvals - nVals;

                newString[j] = make_pair(-1, nVals);
                newString[i] = make_pair(new_value, new_N);
                newString.insert(newString.begin()+i+1, make_pair(-1, split_N));
                break;
            }
        }
    }

    // cout << "NEW STRING : " << endl;
    // for (auto pi : newString)
    //     for (int i=0; i<pi.second; i++)
    //         cout << pi.first << ".";
    // cout << endl;

    long spot=0;
    long sum = 0;
    for (int i=0; i<newString.size(); i++)
    {
        int N = newString[i].second;
        int v = newString[i].first;
        for(int j=0; j<N; j++)
        {
            if (v == -1)
                sum += 0;
            else
            {
                sum += spot * (long)v;
                // cout << "spot = " << spot << " | v = " << v << " | partial = " << spot*v << endl;
                // cout << "sum = " << sum << endl;
            }
            spot++;
        }
    }

    return sum;
}


vector<string> getFrontandBackLines(char front, char back)
{
    string frontstring = "";
    string backstring = "";
    for (int i=0; i<ctoi(front); i++)
        frontstring += front;
    for (int i=0; i<ctoi(back); i++)
        backstring += back;
    return {frontstring, backstring};
}


int getSummation(string input)
{
    int Nchars = input.size();
    int Nfree_front = 0;
    int Nfree_back = 0;
    string newline = "";
    string backlog = "";
    
    bool isFile;
    char frontchar;
    char backchar;
    for (int i = 0; i<Nchars/2; i++)
    {
        if (i % 2 == 0) {isFile = true;}
        else {isFile = false;}

        frontchar = input[i];
        backchar = input[(Nchars-1)-i];

        if (!isFile){
            Nfree_front += ctoi(frontchar);
            Nfree_back += ctoi(backchar);
            // for (int i)
        }
        

    }
}

long part1(vector<string> & input_vector)
{
    
    long sum = bruteForce(input_vector[0]);
    return sum;
}

long part2(vector<string> & input_vector)
{
    long sum = bruteForcePart2(input_vector[0]);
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