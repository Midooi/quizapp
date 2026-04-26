
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <random>
#include <chrono>

struct Question {
    std::string prompt;
    std::vector<std::string> options; 
    int correctIndex;                 
    std::string explanation;
};

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

char askAnswer() {
    char ans;
    while (true) {
        std::cout << "Your answer (A/B/C/D, or Q to quit): ";
        if (!(std::cin >> ans)) {
            clearInput();
            std::cout << "Invalid input. Please try again.\n";
            continue;
        }
        ans = static_cast<char>(std::toupper(ans));
        if (ans == 'A' || ans == 'B' || ans == 'C' || ans == 'D' || ans == 'Q') {
            return ans;
        }
        std::cout << "Please enter A, B, C, D, or Q.\n";
    }
}

void printBanner() {
    std::cout << "============================================\n";
    std::cout << "          WELCOME TO THE C++ QUIZ           \n";
    std::cout << "============================================\n";
    std::cout << "Answer each question by typing A, B, C, or D.\n";
    std::cout << "Type Q at any time to quit early.\n\n";
}

std::string grade(double pct) {
    if (pct >= 90) return "Outstanding! ";
    if (pct >= 75) return "Great job! ";
    if (pct >= 50) return "Not bad. ";
    if (pct >= 25) return "Keep practicing. ";
    return "Better luck next time. ";
}

int main() {
    std::vector<Question> questions = {
        {
            "What is the capital of France?",
            {"Berlin", "Madrid", "Paris", "Rome"},
            2,
            "Paris has been the capital of France since the 10th century."
        },
        {
            "Which planet is known as the Red Planet?",
            {"Venus", "Mars", "Jupiter", "Saturn"},
            1,
            "Mars appears red due to iron oxide (rust) on its surface."
        },
        {
            "Who wrote the play 'Romeo and Juliet'?",
            {"Charles Dickens", "William Shakespeare", "Mark Twain", "Jane Austen"},
            1,
            "Shakespeare wrote it in the early part of his career (around 1595)."
        },
        {
            "What is 12 * 8?",
            {"86", "96", "108", "112"},
            1,
            "12 x 8 = 96."
        },
        {
            "Which language is primarily used for Apple iOS development?",
            {"Kotlin", "Swift", "Java", "C#"},
            1,
            "Swift was introduced by Apple in 2014."
        },
        {
            "What does 'HTTP' stand for?",
            {"HyperText Transfer Protocol", "High Transfer Text Protocol",
             "HyperText Transmission Process", "Hyper Transfer Type Protocol"},
            0,
            "HTTP = HyperText Transfer Protocol — the foundation of data on the Web."
        },
        {
            "Which keyword is used to define a constant in modern C++?",
            {"final", "static", "constexpr", "define"},
            2,
            "constexpr defines a compile-time constant; const is also valid for runtime constants."
        },
        {
            "What is the largest ocean on Earth?",
            {"Atlantic", "Indian", "Arctic", "Pacific"},
            3,
            "The Pacific Ocean covers more area than all of Earth's landmasses combined."
        }
    };

    // Shuffle questions for variety
    auto seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(questions.begin(), questions.end(),
                 std::default_random_engine(static_cast<unsigned>(seed)));

    printBanner();

    int score = 0;
    int answered = 0;
    const int total = static_cast<int>(questions.size());

    for (int i = 0; i < total; ++i) {
        const Question& q = questions[i];
        std::cout << "\nQuestion " << (i + 1) << " of " << total << ":\n";
        std::cout << q.prompt << "\n";
        for (size_t j = 0; j < q.options.size(); ++j) {
            char letter = static_cast<char>('A' + j);
            std::cout << "  " << letter << ") " << q.options[j] << "\n";
        }

        char ans = askAnswer();
        if (ans == 'Q') {
            std::cout << "\nQuitting early...\n";
            break;
        }

        ++answered;
        int chosen = ans - 'A';
        if (chosen == q.correctIndex) {
            std::cout << "Correct! " << q.explanation << "\n";
            ++score;
        } else {
            char correctLetter = static_cast<char>('A' + q.correctIndex);
            std::cout << "Wrong. The correct answer is " << correctLetter
                      << ") " << q.options[q.correctIndex] << ".\n";
            std::cout << q.explanation << "\n";
        }
    }

    std::cout << "\n============================================\n";
    std::cout << "             QUIZ COMPLETE                  \n";
    std::cout << "============================================\n";
    std::cout << "You answered " << answered << " question(s).\n";
    std::cout << "Final score: " << score << " / " << total << "\n";

    if (answered > 0) {
        double pct = (static_cast<double>(score) / total) * 100.0;
        std::cout.precision(1);
        std::cout << std::fixed;
        std::cout << "Accuracy: " << pct << "%\n";
        std::cout << grade(pct) << "\n";
    }

    return 0;
}
