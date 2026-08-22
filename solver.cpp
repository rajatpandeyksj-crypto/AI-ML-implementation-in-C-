#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

struct Question {
    std::string id;
    std::string type;
    std::string question_text;
    int marks;
    std::string difficulty;
    std::string bloom_level;
    int score; // Quality/balance score calculated for DP optimization
};

// Map Bloom's taxonomy and difficulty to numerical weight/score
int calculateScore(const std::string& difficulty, const std::string& bloom) {
    int score = 0;
    if (difficulty == "Easy") score += 2;
    else if (difficulty == "Medium") score += 4;
    else if (difficulty == "Hard") score += 6;

    if (bloom == "Remember" || bloom == "Understand") score += 2;
    else if (bloom == "Apply" || bloom == "Analyze") score += 4;
    else score += 5;

    return score;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input_candidates_file> <target_total_marks>" << std::endl;
        return 1;
    }

    std::string input_file = argv[1];
    int target_marks = std::stoi(argv[2]);

    std::ifstream file(input_file);
    if (!file.is_is_open() && !file.good()) {
        std::cerr << "Error opening file: " << input_file << std::endl;
        return 1;
    }

    std::vector<Question> candidates;
    std::string line;

    // Read pipe-separated raw input candidates
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 6) {
            Question q;
            q.id = tokens[0];
            q.type = tokens[1];
            q.question_text = tokens[2];
            q.marks = std::stoi(tokens[3]);
            q.difficulty = tokens[4];
            q.bloom_level = tokens[5];
            q.score = calculateScore(q.difficulty, q.bloom_level);
            candidates.push_back(q);
        }
    }
    file.close();

    int n = candidates.size();
    if (n == 0) {
        std::cerr << "No valid questions found in input." << std::endl;
        return 1;
    }

    // 0/1 Knapsack Dynamic Programming Table
    // dp[i][w] = Max score using subset of first i questions with total marks <= w
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(target_marks + 1, 0));

    for (int i = 1; i <= n; ++i) {
        int weight = candidates[i - 1].marks;
        int value = candidates[i - 1].score;

        for (int w = 0; w <= target_marks; ++w) {
            if (weight <= w) {
                dp[i][w] = std::max(dp[i - 1][w], dp[i - 1][w - weight] + value);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // Backtrack to select the chosen questions
    std::vector<Question> selected;
    int w = target_marks;
    for (int i = n; i > 0 && w > 0; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected.push_back(candidates[i - 1]);
            w -= candidates[i - 1].marks;
        }
    }

    std::reverse(selected.begin(), selected.end());

    // Write selected questions to output file for Streamlit
    std::ofstream out_file("data/selected_questions.txt");
    for (const auto& q : selected) {
        out_file << q.id << "|"
                 << q.type << "|"
                 << q.question_text << "|"
                 << q.marks << "|"
                 << q.difficulty << "|"
                 << q.bloom_level << "\n";
    }
    out_file.close();

    std::cout << "[C++] Selection optimal solution written with " << selected.size() << " questions." << std::endl;
    return 0;
}
