#include "../../Basic/base.cpp"
using namespace std;

int topCalories(vector<string> input_vector)
{
    int max_cal = 0;
    int current_cal = 0;

    for (string vi: input_vector) {
        if (vi != "")
            current_cal += stoi(vi);
        else
        {
            if (current_cal > max_cal)
            {
                max_cal = current_cal;
            }

            current_cal = 0;
        }
    }

    return max_cal;
}

vector<int> quickSort(vector<int> vec)
{
    std::sort(vec.begin(), vec.end(), std::greater<int>());
    return vec;
}

vector<int> topThreeCalories(vector<string> input_vector)
{
    vector<int> top_three_cals = {0, 0, 0};
    
    int check_cal = top_three_cals[2];
    int current_cal = 0;

    for (string vi: input_vector) {
        if (vi != "")
            current_cal += stoi(vi);
        else
        {
            cout << "current_cal: " << current_cal << endl;
            if (current_cal > check_cal)
            {
                top_three_cals[2] = current_cal;
                check_cal = current_cal;
                top_three_cals = quickSort(top_three_cals);
            }

            current_cal = 0;
        }
    }

    return top_three_cals;
}

int main() {

    string input_filepath = "input_p1.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);
    // int nCals = topCalories(input_vector);
    // cout << "Max Calories: " << nCals << endl;
    vector<int> topCals = topThreeCalories(input_vector);
    cout << "Cal #1: " << topCals[0] << endl;
    cout << "Cal #2: " << topCals[1] << endl;
    cout << "Cal #3: " << topCals[2] << endl;
    cout << "Total : " << topCals[0] + topCals[1] + topCals[2] << endl;
    

    return 0;
}



