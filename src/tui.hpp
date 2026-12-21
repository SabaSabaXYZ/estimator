#ifndef TUI_HPP
#define TUI_HPP

#include "model.hpp"

#include <ftxui/ftxui.hpp>

class Tui {
  public:
    Tui();
    void initialize();
  private:
    ftxui::Component drawUi();
    ftxui::Component initializeMenu();
    void onNew();
    void onOpen();
    void onSave();
    void onSaveAs();
    void onExit();
    void onUndo();
    void onRedo();
    void onAbout();
    void addTask();
    void addQuestion();
    void onBufferChange();
    void onTaskCellChange();
    void onQuestionCellChange();
    void deleteTask();
    void deleteQuestion();
    bool writeToFile(const std::string &path);
    std::shared_ptr<ModelManager> m_manager;
    int m_selectedTab;
};

#endif
