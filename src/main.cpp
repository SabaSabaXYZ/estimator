#include "gui.hpp"
#include <limits>
#include <wx/gbsizer.h>
#include <wx/notebook.h>
#include <wx/sizer.h>
#include <wx/spinctrl.h>

const int gap = 5;

wxIMPLEMENT_APP(EstimatorApp);

bool EstimatorApp::OnInit() {
  EstimatorFrame *frame = new EstimatorFrame();
  frame->Show(true);
  return true;
}

EstimatorFrame::EstimatorFrame() : wxFrame(NULL, wxID_ANY, "Estimator") {
  initializeMenu();
  initializeGeneralLayout();
}

void EstimatorFrame::initializeMenu() {
  wxMenu *menuFile = new wxMenu;
  menuFile->Append(wxID_NEW);
  menuFile->Append(wxID_OPEN);
  menuFile->AppendSeparator();
  menuFile->Append(wxID_SAVE);
  menuFile->Append(wxID_SAVEAS);
  menuFile->AppendSeparator();
  menuFile->Append(wxID_EXIT);
  wxMenuBar *menuBar = new wxMenuBar;
  menuBar->Append(menuFile, "&File");
  SetMenuBar(menuBar);
  CreateStatusBar();
  Bind(wxEVT_MENU, &EstimatorFrame::onExit, this, wxID_EXIT);
}

void EstimatorFrame::initializeGeneralLayout() {
  wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);
  wxNotebook *notebook = new wxNotebook(this, wxID_ANY);
  wxPanel *estimatePanel = new wxPanel(notebook, wxID_ANY);
  wxPanel *analysisPanel = new wxPanel(notebook, wxID_ANY);
  initializeEstimatePane(estimatePanel);
  initializeAnalysisPane(analysisPanel);
  notebook->AddPage(estimatePanel, "Estimate", true);
  notebook->AddPage(analysisPanel, "Analysis", false);
  sizer->Add(notebook, 1, wxEXPAND);
  SetSizer(sizer);
}

void EstimatorFrame::initializeEstimatePane(wxPanel *panel) {
  wxBoxSizer *panelSizer = new wxBoxSizer(wxVERTICAL);
  wxStaticBoxSizer *generalFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "General");
  wxStaticBoxSizer *addTaskFieldSetSizer = new wxStaticBoxSizer(wxVERTICAL, panel, "Add Task");
  wxGridBagSizer *addTaskGridBagSizer = new wxGridBagSizer(gap, gap);
  wxStaticBox *generalFieldSet = generalFieldSetSizer->GetStaticBox();
  wxStaticBox *addTaskFieldSet = addTaskFieldSetSizer->GetStaticBox();
  wxSpinCtrl *bufferField = new wxSpinCtrl(generalFieldSet, BUFFER_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, std::numeric_limits<int>::max());
  wxTextCtrl *descriptionField = new wxTextCtrl(addTaskFieldSet, DESCRIPTION_FIELD);
  wxSpinCtrl *hoursField = new wxSpinCtrl(addTaskFieldSet, HOURS_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, std::numeric_limits<int>::max());
  generalFieldSetSizer->Add(new wxStaticText(generalFieldSet, wxID_ANY, "Buffer"), 0, wxALIGN_CENTER_VERTICAL);
  generalFieldSetSizer->AddSpacer(gap);
  generalFieldSetSizer->Add(bufferField, 1, wxALIGN_CENTER_VERTICAL | wxEXPAND);
  addTaskGridBagSizer->Add(new wxStaticText(addTaskFieldSet, wxID_ANY, "Description"), wxGBPosition(0, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addTaskGridBagSizer->Add(descriptionField, wxGBPosition(0, 1), wxDefaultSpan, wxEXPAND);
  addTaskGridBagSizer->Add(new wxStaticText(addTaskFieldSet, wxID_ANY, "Hours"), wxGBPosition(1, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addTaskGridBagSizer->Add(hoursField, wxGBPosition(1, 1), wxDefaultSpan, wxEXPAND);
  addTaskGridBagSizer->AddGrowableCol(1, 1);
  addTaskFieldSetSizer->Add(addTaskGridBagSizer, 1, wxEXPAND | wxALL);
  panelSizer->Add(generalFieldSetSizer, 0, wxEXPAND | wxALL);
  panelSizer->Add(addTaskFieldSetSizer, 0, wxEXPAND | wxALL);
  panel->SetSizer(panelSizer);
}

void EstimatorFrame::initializeAnalysisPane(wxPanel *panel) {
}

void EstimatorFrame::onExit(wxCommandEvent &event) {
  Close(true);
}
