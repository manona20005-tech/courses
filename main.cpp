#include<iostream>
#include<vector>
#include<string>
#include<cstdlib>
#include<ctime>
#include<cctype>
using namespace std;

void startGame();
void playHangman(const vector<string>& WordList, string difficulty);

int main() {

	cout << "=====================================\n";
	cout << "      * HANGMAN GAME (C++) *       \n";
	cout << "=====================================\n";

	char choice;

	do {
		startGame();
		cout << "/n Do you want to play again ? (y/n) ";
			cin >> choice;
			choice = tolower(choice);

	} while (choice == 'y');

		cout << "\nThanks for playing! Goodbye 👋\n";

	return 0;
}

void startGame() {

vector<string> EasyWords{"apple", "mango", "pear", "grape", "lemon" };
vector<string> MediumWords = { "banana", "cherry", "orange", "papaya", "peach" };
vector<string> HardWords = { "pomegranate", "strawberry", "blackberry", "watermelon", "pineapple" };

string difficulty;
cout << "\nChoose difficulty level (Easy / Medium / Hard): ";
cin >> difficulty;

for (auto& ch : difficulty)
ch = tolower(ch);

if (difficulty == "easy") {
	playHangman(EasyWords, "Easy");
}
else if (difficulty == "medium") {
	playHangman(MediumWords, "Medium");
}
else if (difficulty == "hard") {
	playHangman(HardWords, "Hard");
}
else {
	cout << "Invalid choice! Defaulting to Easy.\n";
	playHangman(EasyWords, "Easy");
}
}

void playHangman(const vector<string>& WordList, string difficulty) {
	srand(time(0));
	string secretWord = WordList[rand() % WordList.size()];
	string guessedWord(secretWord.length(), '_');

	int chances = secretWord.length() + 2;
	bool WordGuessed = false;
	vector<char> usedLetters;
	cout << "\n****************************************\n";
	cout << "Difficulty: " << difficulty << endl;
	cout << "Word has " << secretWord.length() << " letters." << endl;
	cout << "You have " << chances << " chances.\n";
	cout << "\n****************************************\n";

    while (chances > 0 && !WordGuessed) {
        cout << "\nWord: " << guessedWord << endl;
        cout << "Chances left: " << chances << endl;
        cout << "Used letters: ";
        for (char c : usedLetters) cout << c << " ";
        cout << "\nEnter your guess (single letter): ";

        char guess;
        cin >> guess;
        guess = tolower(guess);


        bool alreadyUsed = false;
        for (char c : usedLetters) {
             if (c == guess) {
                alreadyUsed = true;
                break;
            }
        }

        if (alreadyUsed) {
            cout << "You already guessed that letter! Try again.\n";
            continue;
        }

        usedLetters.push_back(guess);

        bool correctGuess = false;
        for (int i = 0; i < secretWord.length(); i++) {
            if (tolower(secretWord[i]) == guess) {
                guessedWord[i] = secretWord[i];
                correctGuess = true;
            }
        }

        if (correctGuess) {
            cout << " True guess! Letter '" << guess << "' is in the word.\n";
        }
        else {
            cout << "Wrong guess! Letter '" << guess << "' is not in the word.\n";
            chances--;
        }

        if (guessedWord == secretWord) {
            WordGuessed = true;
        }
    }

    cout << "\n***************************************************\n";
    if (WordGuessed) {
        cout << " Congratulations! You guessed the word: " << secretWord << endl;
    }
    else {
        cout << " You've exhausted all your chances.! The word is: " << secretWord << endl;
    }
    cout << "\n***************************************************\n";
}



