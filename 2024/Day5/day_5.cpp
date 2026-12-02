#include "../../Basic/base.cpp"
using namespace std;

vector<vector<string>> 
splitRulesAndUpdates(vector<string> input)
{
    bool isRule = true; vector<string> Rules; vector<string> Updates;
    for (int i=0; i<input.size(); i++)
    {
        if (input[i]=="") {isRule = false; continue;}
        if (isRule) {Rules.push_back(input[i]);}
        else {Updates.push_back(input[i]);}
    }
    return {Rules, Updates};
}

map<int, vector<int>>
getLHSRules(vector<string> rules)
{
    map<int, vector<int>> rule_maps;
    for (string rule_i : rules)
    {
        vector<int> LHS_RHS = splitIntString(rule_i, '|');
        rule_maps[LHS_RHS[0]].push_back(LHS_RHS[1]);
    }
    return rule_maps;
} 

bool checkLine(string update, map<int, vector<int>> rule_map)
{
    vector<int> page_numbers = splitIntString(update, ',');
    for (int i=1; i<page_numbers.size(); i++)
    {
        vector<int> page_rules = rule_map[page_numbers[i]];
        for (int j=0; j<i; j++)
            if (find(page_rules.begin(), page_rules.end(), page_numbers[j]) != page_rules.end())
                return false; 
    }
    return true;
}

int getValidUpdateMiddleValue(string update_str, map<int, vector<int>> rule_map)
{
    if (!checkLine(update_str, rule_map))
        return 0;
    vector<int> update = splitIntString(update_str, ',');
    return update[update.size() / 2];
}


int part1(vector<string> input_vector)
{
    vector<vector<string>> Rules_Updates = splitRulesAndUpdates(input_vector);
    vector<string> Rules = Rules_Updates[0]; 
    vector<string> Updates = Rules_Updates[1];
    map<int, vector<int>> rule_map = getLHSRules(Rules);
    int sum = 0;
    for (string update: Updates)
        sum += getValidUpdateMiddleValue(update, rule_map);
    return sum;
}

pair<bool, vector<int>>
reorderUpdate(vector<int> update, map<int, vector<int>> rule_map)
{
    for (int i=1; i<update.size(); i++)
    {
        vector<int> page_rules = rule_map[update[i]];
        for (int j=0; j<i; j++)
            if (find(page_rules.begin(), page_rules.end(), update[j]) != page_rules.end())
            {
                swap(update[i], update[j]);
                return make_pair(false, update); 
            }
    }
    return make_pair(true, update);
}

int
getInvalidUpdateTrueMiddleValue(string update_str, map<int, vector<int>> rule_map)
{
    if (checkLine(update_str, rule_map))
        return 0;
    vector<int> update = splitIntString(update_str, ',');
    pair<bool, vector<int>> newOrder(false, update);
    while (!newOrder.first)
        newOrder = reorderUpdate(newOrder.second, rule_map);
    return newOrder.second[newOrder.second.size() / 2];
}

int part2(vector<string> input_vector)
{
    vector<vector<string>> Rules_Updates = splitRulesAndUpdates(input_vector);
    vector<string> Rules = Rules_Updates[0]; 
    vector<string> Updates = Rules_Updates[1];
    map<int, vector<int>> rule_map = getLHSRules(Rules);
    int sum = 0;
    for (string update: Updates)
        sum += getInvalidUpdateTrueMiddleValue(update, rule_map);
    return sum;
}

int main()
{
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // int solution = part1(input_vector);
    int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    return 0;
}