#include "gui.hpp"
#include <limits>
#include <wx/gbsizer.h>
#include <wx/grid.h>
#include <wx/notebook.h>
#include <wx/sizer.h>
#include <wx/spinctrl.h>

const int gap = 6;

wxIMPLEMENT_APP(EstimatorApp);

bool EstimatorApp::OnInit() {
  EstimatorFrame *frame = new EstimatorFrame();
  frame->Show(true);
  return true;
}

EstimatorFrame::EstimatorFrame() : wxFrame(NULL, wxID_ANY, "Estimator") {
  m_model = new Model(this);
  initializeMenu();
  initializeGeneralLayout();
}

EstimatorFrame::~EstimatorFrame() {
  delete m_model;
}

void EstimatorFrame::update(const Model &model) {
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
  wxPanel *estimatePanel = new wxPanel(notebook);
  wxPanel *analysisPanel = new wxPanel(notebook);
  initializeEstimatePane(estimatePanel);
  initializeAnalysisPane(analysisPanel);
  notebook->AddPage(estimatePanel, "Estimate", true);
  notebook->AddPage(analysisPanel, "Analysis", false);
  sizer->Add(notebook, 1, wxEXPAND);
  SetSizerAndFit(sizer);
  Layout();
}

void EstimatorFrame::initializeEstimatePane(wxPanel *panel) {
  wxBoxSizer *panelSizer = new wxBoxSizer(wxVERTICAL);
  wxStaticBoxSizer *generalFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "General");
  wxStaticBoxSizer *addTaskFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "Add Task");
  wxGridBagSizer *addTaskGridBagSizer = new wxGridBagSizer(gap, gap);
  wxSpinCtrl *bufferField = new wxSpinCtrl(panel, BUFFER_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, std::numeric_limits<int>::max());
  wxTextCtrl *descriptionField = new wxTextCtrl(panel, DESCRIPTION_FIELD);
  wxSpinCtrl *hoursField = new wxSpinCtrl(panel, HOURS_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, std::numeric_limits<int>::max());
  wxButton *createTaskButton = new wxButton(panel, TASK_CREATE_BUTTON, "Create Task");
  generalFieldSetSizer->Add(new wxStaticText(panel, wxID_ANY, "Buffer:"), 0, wxALIGN_CENTER_VERTICAL);
  generalFieldSetSizer->AddSpacer(gap);
  generalFieldSetSizer->Add(bufferField, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, gap);
  addTaskGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Description:"), wxGBPosition(0, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addTaskGridBagSizer->Add(descriptionField, wxGBPosition(0, 1), wxDefaultSpan, wxEXPAND);
  addTaskGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Hours:"), wxGBPosition(1, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addTaskGridBagSizer->Add(hoursField, wxGBPosition(1, 1), wxDefaultSpan);
  addTaskGridBagSizer->Add(createTaskButton, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
  addTaskGridBagSizer->AddGrowableCol(1, 1);
  addTaskFieldSetSizer->Add(addTaskGridBagSizer, 1, wxEXPAND);
  wxGrid *taskGrid = new wxGrid(panel, TASK_TABLE);
  taskGrid->CreateGrid(0, 2);
  taskGrid->HideRowLabels();
  taskGrid->SetColLabelValue(0, "Description");
  taskGrid->SetColLabelValue(1, "Hours");
  taskGrid->SetColFormatNumber(1);
  taskGrid->SetColSize(0, 250);
  taskGrid->SetColSize(1, 80);
  panelSizer->Add(generalFieldSetSizer, 0, wxEXPAND | wxALL, gap);
  panelSizer->Add(addTaskFieldSetSizer, 0, wxEXPAND | wxALL, gap);
  panelSizer->Add(taskGrid, 1, wxEXPAND | wxALL, gap);
  panel->SetSizer(panelSizer);
}

void EstimatorFrame::initializeAnalysisPane(wxPanel *panel) {
  wxBoxSizer *panelSizer = new wxBoxSizer(wxVERTICAL);
  wxStaticBoxSizer *addQuestionFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "Add Question");
  wxGridBagSizer *addQuestionGridBagSizer = new wxGridBagSizer(gap, gap);
  wxTextCtrl *questionField = new wxTextCtrl(panel, QUESTION_FIELD);
  wxTextCtrl *answerField = new wxTextCtrl(panel, ANSWER_FIELD);
  wxButton *createQuestionButton = new wxButton(panel, QUESTION_CREATE_BUTTON, "Create Question");
  addQuestionGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Question:"), wxGBPosition(0, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addQuestionGridBagSizer->Add(questionField, wxGBPosition(0, 1), wxDefaultSpan, wxEXPAND);
  addQuestionGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Answer:"), wxGBPosition(1, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addQuestionGridBagSizer->Add(answerField, wxGBPosition(1, 1), wxDefaultSpan, wxEXPAND);
  addQuestionGridBagSizer->Add(createQuestionButton, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
  addQuestionGridBagSizer->AddGrowableCol(1, 1);
  addQuestionFieldSetSizer->Add(addQuestionGridBagSizer, 1, wxEXPAND);
  wxGrid *questionGrid = new wxGrid(panel, QUESTION_TABLE);
  questionGrid->CreateGrid(0, 2);
  questionGrid->HideRowLabels();
  questionGrid->SetColLabelValue(0, "Question");
  questionGrid->SetColLabelValue(1, "Answer");
  questionGrid->SetColFormatNumber(1);
  questionGrid->SetColSize(0, 250);
  questionGrid->SetColSize(1, 250);
  panelSizer->Add(addQuestionFieldSetSizer, 0, wxEXPAND | wxALL, gap);
  panelSizer->Add(questionGrid, 1, wxEXPAND | wxALL, gap);
  panel->SetSizer(panelSizer);
}

void EstimatorFrame::onExit(wxCommandEvent &event) {
  Close(true);
}
