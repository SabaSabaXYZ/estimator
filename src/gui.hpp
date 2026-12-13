#ifndef GUI_HPP
#define GUI_HPP

#include <wx/wxprec.h>

#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

#include "model.hpp"
#include "observer.hpp"

class EstimatorApp : public wxApp {
  public:
    virtual bool OnInit();
};

class EstimatorFrame : public wxFrame, public Observer<Model> {
  public:
    EstimatorFrame();
    ~EstimatorFrame();
    void update(const Model &model) override;
  private:
    void initializeMenu();
    void initializeGeneralLayout();
    void initializeEstimatePane(wxPanel *panel);
    void initializeAnalysisPane(wxPanel *panel);
    void onExit(wxCommandEvent &event);
    Model *m_model;
};

enum WidgetId : unsigned char {
  BUFFER_FIELD = 1,
  DESCRIPTION_FIELD,
  HOURS_FIELD,
  QUESTION_FIELD,
  ANSWER_FIELD,
  TASK_CREATE_BUTTON,
  QUESTION_CREATE_BUTTON,
  TASK_TABLE,
  QUESTION_TABLE
};

#endif
