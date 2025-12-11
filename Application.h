#ifndef APPLICATION_H
#define APPLICATION_H

#include <bobcat_ui/all.h>
#include <bobcat_ui/bobcat_ui.h>
#include <bobcat_ui/button.h>
#include <bobcat_ui/textbox.h>
#include <bobcat_ui/window.h>
#include <vector>

// Word and def. struct
struct WordEntry {
    std::string word;
    std::string definition;
};

class Application : public bobcat::Application_ {
    // Main menu items
    bobcat::Window *mainMenuWindow;
    bobcat::TextBox *defineAndConquer;
    bobcat::Button *startButton;
    bobcat::Button *helpButton;
    bobcat::Button *statisticsButton;

    // Help menu tiems
    bobcat::Window *instructionsWindow;
    bobcat::TextBox *instructionsTextBox;
    bobcat::Button *instructionsBackButton;

    // Game stats window
    bobcat::Window *gameStatsWindow;
    bobcat::Button *gameStatsBackButton;
    bobcat::TextBox *statsHeading;

    // Start button/game window items
    bobcat::Window *startWindow;
    bobcat::Button *startBackButton;
    bobcat::TextBox *startWordTextBox;
    bobcat::TextBox *currentScoreTextBox;
    bobcat::TextBox *currentScoreNumTextBox;
    bobcat::TextBox *currentRoundNumTextBox;
    int currentRound = 0;
    bobcat::TextBox *currentRoundText;

    // Game data
    std::vector<WordEntry> dictionary;
    std::vector<bobcat::Button*> definitionsButtons;
    std::vector<bobcat::TextBox*> scoreTextBoxes;
    WordEntry currentWord;
    int score = 0;
    const int maxQuestions = 30;

    // Functions (signature only)

    void handleMainMenuItemClick(bobcat::Widget *sender);
    void handleinstructionsBackButtonClick(bobcat::Widget *sender);
    void handleStatsBackButtonClick(bobcat::Widget *sender);
    void handleStatsButtonClick(bobcat::Widget *sender);
    void showScores();
    void handleStartButtonClick(bobcat::Widget *sender);
    void handleStartBackButtonClick(bobcat::Widget *sender);
    std::vector<std::string> generateDefinitionOptions(const WordEntry &correctWord);
    void handleDefinitionsOptionsClick(bobcat::Widget *sender);
    void loadNewQuestions();
    void restartGame();

public:
    Application();

    friend struct ::AppTest;
};

#endif
