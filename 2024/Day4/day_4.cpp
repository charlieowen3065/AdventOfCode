#include "../../Basic/base.cpp"
using namespace std;


int searchHorizontal(vector<string> inputFile)
{
    int number_xmas = 0;
    vector<string> viable_strings = {"XMAS", "SAMX"};

    // Count occurances
    for (string line : inputFile)
    {
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[0])).size();
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[1])).size();
    }

    return number_xmas;
}

int searchVertcial(vector<string> inputFile)
{
    int number_xmas = 0;
    vector<string> viable_strings = {"XMAS", "SAMX"};

    // Restructure input file -> transpose
    vector<string> verticalInputFile;
    int Nlines = inputFile.size();
    int Nchars = inputFile[0].size();
    for (int j=0; j<Nchars; j++)
    {
        string vertical_line;
        for (int i=0; i<Nlines; i++)
        {
            vertical_line += inputFile[i][j];
        }
        verticalInputFile.push_back(vertical_line);
    }
    // Count occurances
    for (string line : verticalInputFile)
    {
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[0])).size();
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[1])).size();
    }


    return number_xmas;
}

int searchSouthWest(vector<string> inputFile)
{
    /*
    SouthWest
    .....X.      .....S.
    ....M..      ....A..
    ...A...   or ...M...
    ..S....      ..X....
    */
    int number_xmas = 0;
    vector<string> viable_strings = {"XMAS", "SAMX"};

    // ---- Restructure input file ---- //
    vector<string> southwestInputFile;
    int Nlines = inputFile.size(); int N = Nlines-1;
    int Nchars = inputFile[0].size(); int M = Nchars-1;
    // Get the starting indcies for each new row
    vector<vector<int>> starting_indicies;
    for (int n=0; n<Nlines+Nchars-1; n++)
    {
        if (n < Nlines)
            starting_indicies.push_back({n, 0});
        else
            starting_indicies.push_back({N, n-N});
    }

    // Get the set of indicies for each new line
    // idx(n) = (R-i, i) if ((R-i >= min-row) and (i <= max-column))
    vector<vector<vector<int>>> sw_indicies;
    int MIN_i = 0; int MAX_j = M+1;
    for (vector<int> starting_point : starting_indicies)
    {
        vector<vector<int>> row_indices;
        bool addIndex = true;
        vector<int> idx = starting_point;
        while (addIndex)
        {
            row_indices.push_back(idx);
            idx = {idx[0]-1, idx[1]+1};
            if ((idx[0] >= MIN_i) and (idx[1] <= MAX_j))
                continue;
            else
                addIndex = false;
        }
        sw_indicies.push_back(row_indices);
    }

    // Setup new matrix
    for (vector<vector<int>> row_indices : sw_indicies)
    {
        string row_line;
        for (vector<int> idx : row_indices)
            row_line += inputFile[idx[0]][idx[1]];
        southwestInputFile.push_back(row_line);
    }

    // Count occurances
    for (string line : southwestInputFile)
    {
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[0])).size();
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[1])).size();
    }

    return number_xmas;
}

int searchSouthEast(vector<string> inputFile)
{
    /*
    SouthEast
    ..X....      ..S....
    ...M...      ...A...
    ....A..   or ....M..
    .....S.      .....X.
    */
    int number_xmas = 0;
    vector<string> viable_strings = {"XMAS", "SAMX"};

    // ---- Restructure input file ---- //
    vector<string> southeastInputFile;
    int Nlines = inputFile.size(); int N = Nlines-1;
    int Nchars = inputFile[0].size(); int M = Nchars-1;
    // Get the starting indcies for each new row
    vector<vector<int>> starting_indicies;
    for (int n=0; n<Nlines+Nchars-1; n++)
    {
        if (n < Nlines)
            starting_indicies.push_back({N-n, 0});
        else
            starting_indicies.push_back({0, n-N});
    }
    
    // Get the set of indicies for each new line
    // idx(n) = (R+i, i) if ((R+i <= max-row) and (i <= max-column))
    vector<vector<vector<int>>> se_indicies;
    int MAX_i = N+1; int MAX_j = M+1;
    for (vector<int> starting_point : starting_indicies)
    {
        vector<vector<int>> row_indices;
        bool addIndex = true;
        vector<int> idx = starting_point;
        while (addIndex)
        {
            row_indices.push_back(idx);
            idx = {idx[0]+1, idx[1]+1};
            if ((idx[0] <= MAX_i) and (idx[1] <= MAX_j))
                continue;
            else
                addIndex = false;
        }
        se_indicies.push_back(row_indices);
    }

    // Setup new matrix
    for (vector<vector<int>> row_indices : se_indicies)
    {
        string row_line;
        for (vector<int> idx : row_indices)
            row_line += inputFile[idx[0]][idx[1]];
        southeastInputFile.push_back(row_line);
    }
    
    // Count occurances
    for (string line : southeastInputFile)
    {
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[0])).size();
        number_xmas += (findRepeatedStringIndicies(line, viable_strings[1])).size();
    }

    return number_xmas;
}

int part1(vector<string> input_vector)
{
    int number_xmas = 0;

    number_xmas += searchHorizontal(input_vector);
    number_xmas += searchVertcial(input_vector);
    number_xmas += searchSouthWest(input_vector);
    number_xmas += searchSouthEast(input_vector);

    return number_xmas;
}

vector<vector<int>> findMiddleIndicesOfMAS_SouthWest(vector<string> inputFile)
{
    /*
    SouthWest
    .....X.      .....S.
    ....M..      ....A..
    ...A...   or ...M...
    ..S....      ..X....
    */
    vector<string> viable_strings = {"MAS", "SAM"};

    // ---- Restructure input file ---- //
    vector<string> southwestInputFile;
    int Nlines = inputFile.size(); int N = Nlines-1;
    int Nchars = inputFile[0].size(); int M = Nchars-1;
    // Get the starting indcies for each new row
    vector<vector<int>> starting_indicies;
    for (int n=0; n<Nlines+Nchars-1; n++)
    {
        if (n < Nlines)
            starting_indicies.push_back({n, 0});
        else
            starting_indicies.push_back({N, n-N});
    }

    // Get the set of indicies for each new line
    // idx(n) = (R-i, i) if ((R-i >= min-row) and (i <= max-column))
    vector<vector<vector<int>>> sw_indicies;
    int MIN_i = 0; int MAX_j = M+1;
    for (vector<int> starting_point : starting_indicies)
    {
        vector<vector<int>> row_indices;
        bool addIndex = true;
        vector<int> idx = starting_point;
        while (addIndex)
        {
            row_indices.push_back(idx);
            idx = {idx[0]-1, idx[1]+1};
            if ((idx[0] >= MIN_i) and (idx[1] <= MAX_j))
                continue;
            else
                addIndex = false;
        }
        sw_indicies.push_back(row_indices);
    }

    // Setup new matrix
    for (vector<vector<int>> row_indices : sw_indicies)
    {
        string row_line;
        for (vector<int> idx : row_indices)
            row_line += inputFile[idx[0]][idx[1]];
        southwestInputFile.push_back(row_line);
    }

    // Get (NEW MATRIX) indices
    vector<vector<int>> mid_indices_NEWMATRIX;
    int row_number = 0;
    for (auto line : southwestInputFile)
    {
        vector<int> mas_starts = findRepeatedStringIndicies(line, viable_strings[0]);
        vector<int> sam_starts = findRepeatedStringIndicies(line, viable_strings[1]);
        if (mas_starts.size() > 0)
            for (auto i : mas_starts)
                mid_indices_NEWMATRIX.push_back({row_number, i+1});
        if (sam_starts.size() > 0)
            for (auto i : sam_starts)
                mid_indices_NEWMATRIX.push_back({row_number, i+1});
        row_number++;
    }

    // Relate new indices to original indicies
    vector<vector<int>> valid_mas_sam_centers_original;
    for (vector<int> mid_points : mid_indices_NEWMATRIX)
    {
        valid_mas_sam_centers_original.push_back(sw_indicies[mid_points[0]][mid_points[1]]);
    }

    return valid_mas_sam_centers_original;
}

vector<vector<int>> findMiddleIndicesOfMAS_SouthEast(vector<string> inputFile)
{
    /*
    SouthEast
    ..X....      ..S....
    ...M...      ...A...
    ....A..   or ....M..
    .....S.      .....X.
    */
    int number_xmas = 0;
    vector<string> viable_strings = {"MAS", "SAM"};

    // ---- Restructure input file ---- //
    vector<string> southeastInputFile;
    int Nlines = inputFile.size(); int N = Nlines-1;
    int Nchars = inputFile[0].size(); int M = Nchars-1;
    // Get the starting indcies for each new row
    vector<vector<int>> starting_indicies;
    for (int n=0; n<Nlines+Nchars-1; n++)
    {
        if (n < Nlines)
            starting_indicies.push_back({N-n, 0});
        else
            starting_indicies.push_back({0, n-N});
    }
    
    // Get the set of indicies for each new line
    // idx(n) = (R+i, i) if ((R+i <= max-row) and (i <= max-column))
    vector<vector<vector<int>>> se_indicies;
    int MAX_i = N+1; int MAX_j = M+1;
    for (vector<int> starting_point : starting_indicies)
    {
        vector<vector<int>> row_indices;
        bool addIndex = true;
        vector<int> idx = starting_point;
        while (addIndex)
        {
            row_indices.push_back(idx);
            idx = {idx[0]+1, idx[1]+1};
            if ((idx[0] <= MAX_i) and (idx[1] <= MAX_j))
                continue;
            else
                addIndex = false;
        }
        se_indicies.push_back(row_indices);
    }

    // Setup new matrix
    for (vector<vector<int>> row_indices : se_indicies)
    {
        string row_line;
        for (vector<int> idx : row_indices)
            row_line += inputFile[idx[0]][idx[1]];
        southeastInputFile.push_back(row_line);
    }

    // Get (NEW MATRIX) indices
    vector<vector<int>> mid_indices_NEWMATRIX;
    int row_number = 0;
    for (auto line : southeastInputFile)
    {
        vector<int> mas_starts = findRepeatedStringIndicies(line, viable_strings[0]);
        vector<int> sam_starts = findRepeatedStringIndicies(line, viable_strings[1]);
        if (mas_starts.size() > 0)
            for (auto i : mas_starts)
                mid_indices_NEWMATRIX.push_back({row_number, i+1});
        if (sam_starts.size() > 0)
            for (auto i : sam_starts)
                mid_indices_NEWMATRIX.push_back({row_number, i+1});
        row_number++;
    }

    // Relate new indices to original indicies
    vector<vector<int>> valid_mas_sam_centers_original;
    for (vector<int> mid_points : mid_indices_NEWMATRIX)
    {
        valid_mas_sam_centers_original.push_back(se_indicies[mid_points[0]][mid_points[1]]);
    }

    return valid_mas_sam_centers_original;
}

int part2(vector<string> input_vector)
{

    vector<vector<int>> SW_mid_indicies = findMiddleIndicesOfMAS_SouthWest(input_vector);
    vector<vector<int>> SE_mid_indicies = findMiddleIndicesOfMAS_SouthEast(input_vector);

    int num_XMAS = 0;
    for (vector<int> SW_midpoint : SW_mid_indicies)
        if (find(SE_mid_indicies.begin(), SE_mid_indicies.end(), SW_midpoint) != SE_mid_indicies.end())
            num_XMAS ++;

    return num_XMAS;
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