#ifndef GUI_HPP
#define GUI_HPP

#include "model.hpp"
#include "observer.hpp"

#include <wx/wxprec.h>

#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

#include <wx/filename.h>
#include <wx/grid.h>
#include <wx/spinctrl.h>

class EstimatorApp : public wxApp {
  public:
    virtual bool OnInit() override;
    virtual bool OnExceptionInMainLoop() override;
};

class EstimatorFrame : public wxFrame, public Observer {
  public:
    EstimatorFrame();
    void update() override;
  private:
    void initializeMenu();
    void initializeGeneralLayout();
    void initializeEstimatePane(wxPanel *panel);
    void initializeAnalysisPane(wxPanel *panel);
    void initializeSummaryPane(wxPanel *panel);
    void onNew(wxCommandEvent &event);
    void onOpen(wxCommandEvent &event);
    void onSave(wxCommandEvent &event);
    void onSaveAs(wxCommandEvent &event);
    void onExit(wxCommandEvent &event);
    void onUndo(wxCommandEvent &event);
    void onRedo(wxCommandEvent &event);
    void onAbout(wxCommandEvent &event);
    void addTask(wxCommandEvent &event);
    void addQuestion(wxCommandEvent &event);
    void onBufferChange(wxCommandEvent &event);
    void onTaskCellChange(wxGridEvent &event);
    void onQuestionCellChange(wxGridEvent &event);
    void onTaskGridRightClick(wxGridEvent &event);
    void onQuestionGridRightClick(wxGridEvent &event);
    void onTaskGridRowMove(wxGridEvent &event);
    void onQuestionGridRowMove(wxGridEvent &event);
    void onClosing(wxCloseEvent &event);
    void updateStatusText();
    void updateGrids();
    void updateBuffer();
    void updateUndoRedo();
    void updateSummary();
    void resizeGrid(wxSizeEvent &event);
    bool writeToFile(const wxString &path);
    std::shared_ptr<ModelManager> m_manager;
    wxSpinCtrl *m_bufferField;
    wxTextCtrl *m_descriptionField;
    wxSpinCtrl *m_hoursField;
    wxTextCtrl *m_questionField;
    wxTextCtrl *m_answerField;
    wxTextCtrl *m_summaryField;
    wxGrid *m_taskGrid;
    wxGrid *m_questionGrid;
    wxFileName *m_filename;
    wxMenuItem *m_undoItem;
    wxMenuItem *m_redoItem;
};

enum WidgetId {
  BUFFER_FIELD = wxID_HIGHEST + 1,
  DESCRIPTION_FIELD,
  HOURS_FIELD,
  QUESTION_FIELD,
  ANSWER_FIELD,
  SUMMARY_FIELD,
  TASK_CREATE_BUTTON,
  QUESTION_CREATE_BUTTON,
  TASK_TABLE,
  QUESTION_TABLE,
  DELETE_ROW_ACTION
};

#endif
