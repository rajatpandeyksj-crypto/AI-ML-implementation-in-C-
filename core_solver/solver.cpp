#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;


// Store question information
struct Question {
    string id;
    string type;
    string text;
    int marks;
    string difficulty;
    string bloom;
    int score;
};


// Calculate score of a question
int calculateScore(string difficulty, string bloom) {

    int score = 0;

    // Difficulty score
    if (difficulty == "Easy")
        score += 2;
    else if (difficulty == "Medium")
        score += 4;
    else if (difficulty == "Hard")
        score += 6;

    // Bloom's Taxonomy score
    if (bloom == "Remember" || bloom == "Understand")
        score += 2;
    else if (bloom == "Apply" || bloom == "Analyze")
        score += 4;
    else
        score += 5;

    return score;
}


int main() {

    // Input file and target marks
    string inputFile;
    int targetMarks;

    cout << "Enter input file name: ";
    cin >> inputFile;

    cout << "Enter target marks: ";
    cin >> targetMarks;


    // Open question file
    ifstream file(inputFile);

    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }


    // Store all questions
    vector<Question> questions;

    string line;

    // Read file line by line
    while (getline(file, line)) {

        if (line.empty())
            continue;

        stringstream ss(line);

        vector<string> data;
        string value;

        // Split data using |
        while (getline(ss, value, '|')) {
            data.push_back(value);
        }


        // Make sure question contains all 6 fields
        if (data.size() >= 6) {

            Question q;

            q.id = data[0];
            q.type = data[1];
            q.text = data[2];
            q.marks = stoi(data[3]);
            q.difficulty = data[4];
            q.bloom = data[5];

            // Calculate question score
            q.score = calculateScore(q.difficulty, q.bloom);

            questions.push_back(q);
        }
    }

    file.close();


    // Number of questions
    int n = questions.size();

    if (n == 0) {
        cout << "No questions found!" << endl;
        return 1;
    }


    // ---------------------------------
    // 0/1 KNAPSACK DP
    // ---------------------------------

    vector<vector<int>> dp(
        n + 1,
        vector<int>(targetMarks + 1, 0)
    );


    // Process every question
    for (int i = 1; i <= n; i++) {

        int marks = questions[i - 1].marks;
        int score = questions[i - 1].score;


        // Try every possible marks capacity
        for (int w = 0; w <= targetMarks; w++) {

            // Don't select the question
            dp[i][w] = dp[i - 1][w];


            // Select the question if it fits
            if (marks <= w) {

                dp[i][w] = max(
                    dp[i][w],
                    dp[i - 1][w - marks] + score
                );
            }
        }
    }


    // ---------------------------------
    // BACKTRACKING
    // ---------------------------------

    vector<Question> selected;

    int w = targetMarks;


    for (int i = n; i > 0 && w > 0; i--) {

        // Question was selected
        if (dp[i][w] != dp[i - 1][w]) {

            selected.push_back(questions[i - 1]);

            w = w - questions[i - 1].marks;
        }
    }


    // Backtracking gives reverse order
    reverse(selected.begin(), selected.end());


    // ---------------------------------
    // SAVE RESULT
    // ---------------------------------

    ofstream output("data/selected_questions.txt");


    for (Question q : selected) {

        output << q.id << "|"
               << q.type << "|"
               << q.text << "|"
               << q.marks << "|"
               << q.difficulty << "|"
               << q.bloom << endl;
    }


    output.close();


    cout << "\nQuestion paper generated successfully!" << endl;

    cout << "Number of questions selected: "
         << selected.size() << endl;


    return 0;
}
