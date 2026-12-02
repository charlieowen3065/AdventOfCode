#include "../../Basic/base.cpp"
using namespace std;

vector<long>
getNewNumbers(long v1, long v2)
{
    long o3 = stoll(to_string(v1)+to_string(v2)+"LL");
    return {v1+v2, v1*v2, o3};
}

vector<long>
getNextNumbers(vector<long> vec1, long vIn)
{
    vector<long> vec_out;
    for (long v : vec1)
        for (long a : getNewNumbers(v, vIn))
            vec_out.push_back(a);
    return vec_out;
}

long
canBeDone(string input)
{
    vector<long> initial_split = splitLongString(input, ' '); 

    vector<long> input_values;
    for (long i=1; i<initial_split.size(); i++)
        input_values.push_back(initial_split[i]);
    
    long final_value = initial_split[0];

    vector<long> check_values = {input_values[0]};
    vector<long> new_check = {};
    for(long level = 0; level < input_values.size()-1; level++)
    {
        for (long vi : getNextNumbers(check_values, input_values[level+1]))
        {
            new_check.push_back(vi);
        }
        check_values = new_check;
        new_check = {};
    }

    if (find(check_values.begin(), check_values.end(), final_value) == check_values.end())
        return 0;
    else
        return final_value;
}



long part1(vector<string> & input_vector)
{
    long sum = 0;
    for (string inp : input_vector)
       sum += canBeDone(inp);
    return sum;
}

long part2(vector<string> & input_vector)
{

    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    long solution = part1(input_vector);
    // long solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}