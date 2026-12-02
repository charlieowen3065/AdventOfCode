#include "includes.h"

std::vector<std::string> loadInputFile(const std::string& filePath) {
    std::vector<std::string> lines;
    std::ifstream file(filePath); // Open the file for reading

    if (!file.is_open()) {
        std::cerr << "Error: Could not open the file: " << filePath << std::endl;
        return lines; // Return an empty vector if the file can't be opened
    }

    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line); // Add each line to the vector
    }

    file.close(); // Close the file
    return lines;
}

std::vector<std::string> splitString(std::string str, char delimiter)
{
    // Using str in a string stream
    std::stringstream ss(str);
    std::vector<std::string> res;
    std::string token;
    while (getline(ss, token, delimiter)) {
        res.push_back(token);
    }
    return res;
}

std::vector<int> splitIntString(std::string str, char delimiter)
{
    // Using str in a string stream
    std::stringstream ss(str);
    std::vector<int> res;
    std::string token;
    while (getline(ss, token, delimiter)) {
        res.push_back(std::stoi(token));
    }
    return res;
}

std::vector<long> splitLongString(std::string str, char delimiter)
{
    // Using str in a string stream
    std::stringstream ss(str);
    std::vector<long> res;
    std::string token;
    while (getline(ss, token, delimiter)) {
        std::cout << "token: " << token << std::endl;
        res.push_back(std::stoll(token));
    }
    return res;
}

std::vector<int> findRepeatedStringIndicies(std::string str, std::string target)
{
    std::vector<int> positions;
    bool keep_searching = true;
    std::string sub_str = str;
    int pos_shift = 0;
    int target_length = target.size();
    while (keep_searching)
    {
        std::size_t idx = sub_str.find(target);
        if (idx != std::string::npos)
        {
            positions.push_back((int)idx + pos_shift);
            sub_str.erase(0, (int)idx + target_length);
            pos_shift += (int)idx + target_length;
        }
        else
            keep_searching = false;
    }
    return positions;
}