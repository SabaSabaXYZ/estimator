#include <wx/wxprec.h>

#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

#include <cstdint>

class EstimatorApp : public wxApp {
  public:
    virtual bool OnInit();
};

class EstimatorFrame : public wxFrame {
  public:
    EstimatorFrame();
  private:
    void initializeMenu();
    void initializeGeneralLayout();
    void initializeEstimatePane(wxPanel *panel);
    void initializeAnalysisPane(wxPanel *panel);
    void onExit(wxCommandEvent &event);
};

enum WidgetId : uint8_t {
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
