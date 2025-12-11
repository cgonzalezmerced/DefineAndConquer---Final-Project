#include <Application.h>
#include <FL/Enumerations.H>
#include <bobcat_ui/bobcat_ui.h>
#include <bobcat_ui/textbox.h>
#include <bobcat_ui/window.h>
#include <fstream>
#include <string>

using namespace std;
using namespace bobcat;

Application::Application() {

    // SEED RANDOM NUMBER
    srand(time(nullptr));

    // READ FILE
    ifstream file("../assets/common_english_words.csv");
    {
        if (!file.is_open()) {
            cout << ("Failed loading: assets/common_english_words.csv") << endl;
        } else {
            cout << "File loaded successfully" << endl;
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string word, definition;
            if (getline(ss, word, ',') && getline(ss, definition)) {
                dictionary.push_back({word, definition});
            }
        }
        file.close();
        cout << "Loaded " << dictionary.size() << " words." << endl;
    }

    // Main Menu Window
    mainMenuWindow = new Window(100, 100, 400, 400, "Define & Conquer");
    defineAndConquer = new TextBox(25, 125, 350, 20, "Define & Conquer");
    startButton = new Button(25, 150, 350, 20, "Start");
    helpButton = new Button(25, 175, 350, 20, "Help");
    statisticsButton = new Button(25, 200, 350, 20, "Game Stats");

    defineAndConquer->labelsize(24);
    defineAndConquer->align(FL_ALIGN_CENTER);
    defineAndConquer->labelfont(FL_BOLD);

    mainMenuWindow->end();

    // Help Window
    instructionsWindow = new Window(100, 100, 400, 400, "Instructions");
    instructionsBackButton = new Button(10, 10, 45, 15, "Back");

    instructionsTextBox = new TextBox(
        10, 100, 250, 50,
        "Here are your instructions: \n\n"
        " 1. A word will appear on screen,\n"
        "select its correct definition from the options below \n \n"
        "2. You will be notified if your answer was right or not.\n \n"
        "3. At the end, your total score will\n"
        "be displayed and recorded in the stats option.");

    instructionsWindow->end();

    // Game stats window
    gameStatsWindow = new Window(100, 100, 400, 400, "Game Stats");
    gameStatsBackButton = new Button(10, 10, 45, 15, "Back");
    statsHeading = new TextBox(8, 33, 20, 20, "Here are your overall scores: ");

    statsHeading->labelfont(FL_BOLD);
    statsHeading->labelsize(18);

    gameStatsWindow->end();

    // Game Window
    startWindow = new Window(100, 100, 400, 400, "Define & Conquer");
    startBackButton = new Button(10, 10, 45, 15, "Back");
    startWordTextBox = new TextBox(175, 75, 50, 50, "");
    currentScoreTextBox = new TextBox(150, 300, 25, 50, "Score:       / 30");
    currentScoreNumTextBox = new TextBox(200, 300, 15, 50, "...");
    currentRoundNumTextBox = new TextBox(265, 125, 50, 20, "...");
    currentRoundText = new TextBox(150, 125, 50, 20, "Current Round: ");

    startWordTextBox->align(FL_ALIGN_CENTER);
    startWordTextBox->labelsize(24);
    startWordTextBox->labelfont(FL_BOLD);

    startWindow->end();

    mainMenuWindow->show();

    ON_CLICK(helpButton, Application::handleMainMenuItemClick);
    ON_CLICK(instructionsBackButton,
             Application::handleinstructionsBackButtonClick);
    ON_CLICK(statisticsButton, Application::handleStatsButtonClick);
    ON_CLICK(startButton, Application::handleStartButtonClick);
    ON_CLICK(startBackButton, Application::handleStartBackButtonClick);
    ON_CLICK(gameStatsBackButton, Application::handleStatsBackButtonClick);
}

// Define other functions here

void Application::handleMainMenuItemClick(Widget *sender) {
    if (sender == helpButton) {
        instructionsWindow->show();
        mainMenuWindow->hide();
    } else if (sender == startButton) {
    }
}

void Application::handleinstructionsBackButtonClick(Widget *sender) {
    instructionsWindow->hide();
    mainMenuWindow->show();
}

void Application::handleStatsButtonClick(Widget *sender) {
    mainMenuWindow->hide();
    showScores();
    gameStatsWindow->show();
}
void Application::showScores() {
    ifstream file("../assets/score.txt");
    if (!file.is_open()) {
        cout << "Could not open score.txt" << endl;
        return;
    }

    string line;
    int y = 60;
    while (getline(file, line)) {
        TextBox *scoreText = new TextBox(15, y, 300, 20, line);
        scoreText->align(FL_ALIGN_LEFT);
        gameStatsWindow->add(scoreText);
        scoreTextBoxes.push_back(scoreText);
        y += 25;
    }

    file.close();
    gameStatsWindow->redraw();
}

void Application::handleStatsBackButtonClick(Widget *sender) {
    gameStatsWindow->hide();
    mainMenuWindow->show();
}

void Application::handleStartButtonClick(bobcat::Widget *sender) {

    if (dictionary.empty()) {
        cout << "Dictionary is empty — check if CSV loaded correctly!" << endl;
        return;
    }

    int randomIndex = rand() % dictionary.size();
    WordEntry chosen = dictionary[randomIndex];
    currentWord = chosen;

    startWordTextBox->label(chosen.word);

    vector<string> options = generateDefinitionOptions(chosen);

    for (auto *btn : definitionsButtons) {
        startWindow->add(btn);
    }

    mainMenuWindow->hide();
    startWindow->show();
    restartGame();
}

void Application::handleStartBackButtonClick(bobcat::Widget *sender) {

    startWindow->hide();
    mainMenuWindow->show();
}

vector<string>
Application::generateDefinitionOptions(const WordEntry &correctWord) {
    vector<string> options;

    int randomIndex = rand() % dictionary.size();
    string randomDefinition = dictionary[randomIndex].definition;

    if (randomDefinition != correctWord.definition) {
        options.push_back(randomDefinition);
    }
    options.push_back(correctWord.definition);

    if (rand() % 2 == 0) {
        string temp = options[0];
        options[0] = options[1];
        options[1] = temp;
    }

    for (size_t i = 0; i < min(options.size(), size_t(4)); i++) {
        Button *btn = new Button(30, 150 + (i * 80), 340, 70, options[i]);
        definitionsButtons.push_back(btn);
        startWindow->add(btn);

        ON_CLICK(btn, Application::handleDefinitionsOptionsClick);

        btn->align(FL_ALIGN_CENTER);
        btn->align(FL_ALIGN_WRAP | FL_ALIGN_CENTER);
    }

    return options;
}
void Application::handleDefinitionsOptionsClick(bobcat::Widget *sender) {

    string selectedDefinition = sender->label();

    if (selectedDefinition == currentWord.definition) {
        showMessage("Correct!");
        score++;
        currentRound++;
    } else {
        showMessage("Incorrect.");
        currentRound++;
    }

    currentRoundNumTextBox->label(to_string(currentRound));

    currentScoreNumTextBox->label(to_string(score));

    loadNewQuestions();
}

void Application::loadNewQuestions() {

    for (auto *btn : definitionsButtons) {
        startWindow->remove(btn);
        delete btn;
    }

    definitionsButtons.clear();

    int randomIndex = rand() % dictionary.size();
    currentWord = dictionary[randomIndex];

    startWordTextBox->label(currentWord.word);

    vector<string> options = generateDefinitionOptions(currentWord);
    for (auto *btn : definitionsButtons) {

        startWindow->add(btn);
    }

    if (currentRound == maxQuestions) {
        showMessage("Game Over!\n"
                    "You've completed all 30 questions.\n"
                    "You answered: " +
                    to_string(score) + " out of " + to_string(maxQuestions) +
                    " correctly.");

        startWindow->hide();
        mainMenuWindow->show();

        ofstream file("../assets/score.txt", ios::app);
        if (file.is_open()) {
            file << "Score: " << score << "/" << maxQuestions << '\n';
            file.close();
        } else {
            cout << "Score.txt failed to open..." << '\n';
        }

        return;
    }

    startWindow->redraw();
}

void Application::restartGame() {
    score = 0;
    currentRound = 0;

    currentScoreNumTextBox->label("0");
    startWordTextBox->label("...");

    for (auto *btn : definitionsButtons) {
        startWindow->remove(btn);
        delete btn;
    }

    definitionsButtons.clear();

    loadNewQuestions();
}
