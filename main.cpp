#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cctype>
#include <limits> // For numeric_limits

using namespace std;

void playQuiz();
void viewScores();

int main() {
    int choice;

    do {
        cout << "\n===== QUIZ GAME =====\n";
        cout << "1. Play Quiz\n";
        cout << "2. View Scores\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                playQuiz();
                break;
            case 2:
                viewScores();
                break;
            case 3:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}

void playQuiz() {
    int level, timeLimit;
    string fileName;

    cout << "\nSelect Difficulty Level\n";
    cout << "1. Easy\n";
    cout << "2. Medium\n";
    cout << "3. Hard\n";
    cout << "Enter choice: ";
    cin >> level;

    if (level == 1) {
        fileName = "easy_questions.txt";
        timeLimit = 10;
    } 
    else if (level == 2) {
        fileName = "medium_questions.txt";
        timeLimit = 7;
    } 
    else if (level == 3) {
        fileName = "hard_questions.txt";
        timeLimit = 5;
    } 
    else {
        cout << "Invalid level!\n";
        return;
    }

    ifstream file(fileName.c_str());
    ofstream scoreFile("quiz_scores.txt", ios::app);

    if (!file) {
        cout << "Question file not found!\n";
        return;
    }

    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
    cout << "\nEnter your name: ";
    getline(cin, name);

    string question, A, B, C, D;
    char correct, answer;
    int score = 0;

    while (getline(file, question)) {

        if (!getline(file, A)) break;
        if (!getline(file, B)) break;
        if (!getline(file, C)) break;
        if (!getline(file, D)) break;

        if (!(file >> correct)) break; // Read correct answer
        file.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear newline

        cout << "\n" << question << endl;
        cout << A << endl;
        cout << B << endl;
        cout << C << endl;
        cout << D << endl;
        cout << "You have " << timeLimit << " seconds\n";
        cout << "Answer: ";

        time_t start = time(NULL);
        cin >> answer;
        time_t end = time(NULL);

        if (difftime(end, start) <= timeLimit &&
            tolower(answer) == tolower(correct)) {
            score++;
            cout << "Correct!\n";
        } else {
            cout << "Wrong or Time Up!\n";
        }
    }

    cout << "\nFinal Score: " << score << endl;
    scoreFile << name << " | Score: " << score << endl;

    file.close();
    scoreFile.close();
}

void viewScores() {
    ifstream file("quiz_scores.txt");
    string line;

    if (!file) {
        cout << "No scores found!\n";
        return;
    }

    cout << "\n===== SCOREBOARD =====\n";
    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}
