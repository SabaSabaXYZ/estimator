#include "gui.hpp"
#include <limits>
#include <string>
#include <wx/filedlg.h>
#include <wx/gbsizer.h>
#include <wx/notebook.h>
#include <wx/sizer.h>
#include <wx/stdpaths.h>

const int gap = 6;
const wxString invalidValueTitle = "Invalid Value";
const wxString emptyDescription = "Please enter a non-empty description.";
const wxString nonPositiveHours = "Please enter a positive hour amount.";
const wxString emptyQuestion = "Please enter a non-empty question.";
const wxString deleteRowLabel = "Delete Row";
const wxString openFileTitle = "Open File";
const wxString saveFileTitle = "Save File";

wxIMPLEMENT_APP(EstimatorApp);

bool EstimatorApp::OnInit() {
  try {
    wxApp::SetAppearance(Appearance::System);
    wxSetWorkingDirectory(wxStandardPaths::Get().GetDocumentsDir());
    EstimatorFrame *frame = new EstimatorFrame();
    frame->Show(true);
    return true;
  } catch (const std::exception &exception) {
    wxLogError("Unhandled std::exception: %s", exception.what());
  } catch (...) {
    wxLogError("Unhandled unknown exception");
  }
  return false;
}

bool EstimatorApp::OnExceptionInMainLoop() {
  try {
    throw;
  } catch (const std::exception &exception) {
    wxLogError("Unhandled std::exception: %s", exception.what());
  } catch (...) {
    wxLogError("Unhandled unknown exception");
  }
  return false;
}

EstimatorFrame::EstimatorFrame() : wxFrame(NULL, wxID_ANY, "Estimator"), m_manager(std::make_shared<ModelManager>()) {
  m_filename = new wxFileName();
  m_manager->subscribe(this);
  initializeMenu();
  initializeGeneralLayout();
  Bind(wxEVT_CLOSE_WINDOW, &EstimatorFrame::onClosing, this);
  update();
}

void EstimatorFrame::initializeMenu() {
  wxMenu *menuFile = new wxMenu();
  menuFile->Append(wxID_NEW);
  menuFile->Append(wxID_OPEN);
  menuFile->AppendSeparator();
  menuFile->Append(wxID_SAVE);
  menuFile->Append(wxID_SAVEAS);
  menuFile->AppendSeparator();
  menuFile->Append(wxID_EXIT);
  wxMenu *menuEdit = new wxMenu();
  m_undoItem = menuEdit->Append(wxID_UNDO);
  m_redoItem = menuEdit->Append(wxID_REDO);
  wxMenu *menuHelp = new wxMenu();
  menuHelp->Append(wxID_ABOUT);
  wxMenuBar *menuBar = new wxMenuBar();
  menuBar->Append(menuFile, "&File");
  menuBar->Append(menuEdit, "&Edit");
  menuBar->Append(menuHelp, "&Help");
  SetMenuBar(menuBar);
  CreateStatusBar(4);
  Bind(wxEVT_MENU, &EstimatorFrame::onNew, this, wxID_NEW);
  Bind(wxEVT_MENU, &EstimatorFrame::onOpen, this, wxID_OPEN);
  Bind(wxEVT_MENU, &EstimatorFrame::onSave, this, wxID_SAVE);
  Bind(wxEVT_MENU, &EstimatorFrame::onSaveAs, this, wxID_SAVEAS);
  Bind(wxEVT_MENU, &EstimatorFrame::onExit, this, wxID_EXIT);
  Bind(wxEVT_MENU, &EstimatorFrame::onUndo, this, wxID_UNDO);
  Bind(wxEVT_MENU, &EstimatorFrame::onRedo, this, wxID_REDO);
  Bind(wxEVT_MENU, &EstimatorFrame::onAbout, this, wxID_ABOUT);
}

void EstimatorFrame::initializeGeneralLayout() {
  wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);
  wxNotebook *notebook = new wxNotebook(this, wxID_ANY);
  wxPanel *estimatePanel = new wxPanel(notebook);
  wxPanel *analysisPanel = new wxPanel(notebook);
  wxPanel *summaryPanel = new wxPanel(notebook);
  initializeEstimatePane(estimatePanel);
  initializeAnalysisPane(analysisPanel);
  initializeSummaryPane(summaryPanel);
  notebook->AddPage(estimatePanel, "Estimate", true);
  notebook->AddPage(analysisPanel, "Analysis", false);
  notebook->AddPage(summaryPanel, "Summary", false);
  sizer->Add(notebook, 1, wxEXPAND);
  SetSizerAndFit(sizer);
  Layout();
}

void EstimatorFrame::initializeEstimatePane(wxPanel *panel) {
  wxBoxSizer *panelSizer = new wxBoxSizer(wxVERTICAL);
  wxStaticBoxSizer *generalFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "General");
  wxStaticBoxSizer *addTaskFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "Add Task");
  wxGridBagSizer *addTaskGridBagSizer = new wxGridBagSizer(gap, gap);
  m_bufferField = new wxSpinCtrl(panel, BUFFER_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, std::numeric_limits<int>::max());
  m_descriptionField = new wxTextCtrl(panel, DESCRIPTION_FIELD);
  m_hoursField = new wxSpinCtrl(panel, HOURS_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, std::numeric_limits<int>::max());
  wxButton *createTaskButton = new wxButton(panel, TASK_CREATE_BUTTON, "Create Task");
  generalFieldSetSizer->Add(new wxStaticText(panel, wxID_ANY, "Buffer:"), 0, wxALIGN_CENTER_VERTICAL);
  generalFieldSetSizer->AddSpacer(gap);
  generalFieldSetSizer->Add(m_bufferField, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, gap);
  addTaskGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Description:"), wxGBPosition(0, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addTaskGridBagSizer->Add(m_descriptionField, wxGBPosition(0, 1), wxDefaultSpan, wxEXPAND);
  addTaskGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Hours:"), wxGBPosition(1, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addTaskGridBagSizer->Add(m_hoursField, wxGBPosition(1, 1), wxDefaultSpan);
  addTaskGridBagSizer->Add(createTaskButton, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
  addTaskGridBagSizer->AddGrowableCol(1, 1);
  addTaskFieldSetSizer->Add(addTaskGridBagSizer, 1, wxEXPAND);
  m_taskGrid = new wxGrid(panel, TASK_TABLE);
  m_taskGrid->CreateGrid(0, 2);
  m_taskGrid->DisableDragColSize();
  m_taskGrid->EnableDragRowMove();
  m_taskGrid->SetDefaultRenderer(new wxGridCellAutoWrapStringRenderer());
  m_taskGrid->SetDefaultEditor(new wxGridCellAutoWrapStringEditor());
  m_taskGrid->SetTabBehaviour(wxGrid::Tab_Leave);
  m_taskGrid->SetColLabelValue(0, "Description");
  m_taskGrid->SetColLabelValue(1, "Hours");
  m_taskGrid->SetColFormatNumber(1);
  m_taskGrid->Bind(wxEVT_SIZE, &EstimatorFrame::resizeGrid, this);
  m_taskGrid->Bind(wxEVT_GRID_CELL_CHANGED, &EstimatorFrame::onTaskCellChange, this);
  m_taskGrid->Bind(wxEVT_GRID_CELL_RIGHT_CLICK, &EstimatorFrame::onTaskGridRightClick, this);
  m_taskGrid->Bind(wxEVT_GRID_LABEL_RIGHT_CLICK, &EstimatorFrame::onTaskGridRightClick, this);
  m_taskGrid->Bind(wxEVT_GRID_ROW_MOVE, &EstimatorFrame::onTaskGridRowMove, this);
  panelSizer->Add(generalFieldSetSizer, 0, wxEXPAND | wxALL, gap);
  panelSizer->Add(addTaskFieldSetSizer, 0, wxEXPAND | wxALL, gap);
  panelSizer->Add(m_taskGrid, 1, wxEXPAND | wxALL, gap);
  panel->SetSizer(panelSizer);
  Bind(wxEVT_SPINCTRL, &EstimatorFrame::onBufferChange, this, BUFFER_FIELD);
  Bind(wxEVT_COMMAND_BUTTON_CLICKED, &EstimatorFrame::addTask, this, TASK_CREATE_BUTTON);
}

void EstimatorFrame::initializeAnalysisPane(wxPanel *panel) {
  wxBoxSizer *panelSizer = new wxBoxSizer(wxVERTICAL);
  wxStaticBoxSizer *addQuestionFieldSetSizer = new wxStaticBoxSizer(wxHORIZONTAL, panel, "Add Question");
  wxGridBagSizer *addQuestionGridBagSizer = new wxGridBagSizer(gap, gap);
  m_questionField = new wxTextCtrl(panel, QUESTION_FIELD);
  m_answerField = new wxTextCtrl(panel, ANSWER_FIELD);
  wxButton *createQuestionButton = new wxButton(panel, QUESTION_CREATE_BUTTON, "Create Question");
  addQuestionGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Question:"), wxGBPosition(0, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addQuestionGridBagSizer->Add(m_questionField, wxGBPosition(0, 1), wxDefaultSpan, wxEXPAND);
  addQuestionGridBagSizer->Add(new wxStaticText(panel, wxID_ANY, "Answer:"), wxGBPosition(1, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
  addQuestionGridBagSizer->Add(m_answerField, wxGBPosition(1, 1), wxDefaultSpan, wxEXPAND);
  addQuestionGridBagSizer->Add(createQuestionButton, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
  addQuestionGridBagSizer->AddGrowableCol(1, 1);
  addQuestionFieldSetSizer->Add(addQuestionGridBagSizer, 1, wxEXPAND);
  m_questionGrid = new wxGrid(panel, QUESTION_TABLE);
  m_questionGrid->CreateGrid(0, 2);
  m_questionGrid->DisableDragColSize();
  m_questionGrid->EnableDragRowMove();
  m_questionGrid->SetDefaultRenderer(new wxGridCellAutoWrapStringRenderer());
  m_questionGrid->SetDefaultEditor(new wxGridCellAutoWrapStringEditor());
  m_questionGrid->SetTabBehaviour(wxGrid::Tab_Leave);
  m_questionGrid->SetColLabelValue(0, "Question");
  m_questionGrid->SetColLabelValue(1, "Answer");
  m_questionGrid->Bind(wxEVT_SIZE, &EstimatorFrame::resizeGrid, this);
  m_questionGrid->Bind(wxEVT_GRID_CELL_CHANGED, &EstimatorFrame::onQuestionCellChange, this);
  m_questionGrid->Bind(wxEVT_GRID_CELL_RIGHT_CLICK, &EstimatorFrame::onQuestionGridRightClick, this);
  m_questionGrid->Bind(wxEVT_GRID_LABEL_RIGHT_CLICK, &EstimatorFrame::onQuestionGridRightClick, this);
  m_questionGrid->Bind(wxEVT_GRID_ROW_MOVE, &EstimatorFrame::onQuestionGridRowMove, this);
  panelSizer->Add(addQuestionFieldSetSizer, 0, wxEXPAND | wxALL, gap);
  panelSizer->Add(m_questionGrid, 1, wxEXPAND | wxALL, gap);
  panel->SetSizer(panelSizer);
  Bind(wxEVT_COMMAND_BUTTON_CLICKED, &EstimatorFrame::addQuestion, this, QUESTION_CREATE_BUTTON);
}

void EstimatorFrame::initializeSummaryPane(wxPanel *panel) {
  wxBoxSizer *panelSizer = new wxBoxSizer(wxVERTICAL);
  m_summaryField = new wxTextCtrl(panel, SUMMARY_FIELD, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY | wxTE_RICH2);
  panelSizer->Add(m_summaryField, 1, wxEXPAND | wxALL, gap);
  panel->SetSizer(panelSizer);
}

void EstimatorFrame::update() {
  updateStatusText();
  updateGrids();
  updateBuffer();
  updateUndoRedo();
  updateSummary();
}

void EstimatorFrame::updateSummary() {
  const std::unique_ptr<Model> &model = m_manager->getModel();
  m_summaryField->ChangeValue(wxString(model->toText()).Trim());
}

void EstimatorFrame::updateUndoRedo() {
  m_undoItem->Enable(m_manager->hasUndo());
  m_redoItem->Enable(m_manager->hasRedo());
}

void EstimatorFrame::updateStatusText() {
  const std::unique_ptr<Model> &model = m_manager->getModel();
  SetStatusText("File: " + m_filename->GetFullName(), 0);
  SetStatusText("Subtotal: " + std::to_string(model->getSubtotal()) + " hours", 1);
  SetStatusText("Total: " + std::to_string(model->getTotal()) + " hours", 2);
  SetStatusText("Analysis Completion: " + std::to_string(model->getAnalysisCompletion()) + "%", 3);
}

void EstimatorFrame::updateGrids() {
  const std::unique_ptr<Model> &model = m_manager->getModel();
  std::string subtotal = "Subtotal: " + std::to_string(model->getSubtotal());
  const std::vector<Task> &tasks = model->getTasks();
  const std::vector<Question> &questions = model->getQuestions();
  const int tasksLength = tasks.size();
  const int questionsLength = questions.size();
  const int taskGridRowCount = m_taskGrid->GetNumberRows();
  const int questionGridRowCount = m_questionGrid->GetNumberRows();
  if (tasksLength > taskGridRowCount) {
    m_taskGrid->AppendRows(tasksLength - taskGridRowCount);
  } else if (tasksLength < taskGridRowCount) {
    m_taskGrid->DeleteRows(0, taskGridRowCount - tasksLength);
  }
  if (questionsLength > questionGridRowCount) {
    m_questionGrid->AppendRows(questionsLength - questionGridRowCount);
  } else if (questionsLength < questionGridRowCount) {
    m_questionGrid->DeleteRows(0, questionGridRowCount - questionsLength);
  }
  for (int i = 0; i < tasksLength; ++i) {
    const Task &task = tasks.at(i);
    m_taskGrid->SetCellValue(wxGridCellCoords(i, 0), task.getDescription());
    m_taskGrid->SetCellValue(wxGridCellCoords(i, 1), std::to_string(task.getHours()));
  }
  for (int i = 0; i < questionsLength; ++i) {
    const Question &question = questions.at(i);
    m_questionGrid->SetCellValue(wxGridCellCoords(i, 0), question.getQuestion());
    m_questionGrid->SetCellValue(wxGridCellCoords(i, 1), question.getAnswer());
  }
  m_taskGrid->AutoSizeRows(false);
  m_questionGrid->AutoSizeRows(false);
  m_taskGrid->Enable(!tasks.empty());
  m_questionGrid->Enable(!questions.empty());
}

void EstimatorFrame::updateBuffer() {
  m_bufferField->SetValue(m_manager->getModel()->getBuffer());
}

void EstimatorFrame::onTaskCellChange(wxGridEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const int row = event.GetRow();
  const int column = event.GetCol();
  std::string newValue = m_taskGrid->GetCellValue(row, column).Trim().ToStdString();
  if (column == 0) {
    if (newValue.empty()) {
      event.Veto();
      wxMessageBox(emptyDescription, invalidValueTitle, wxOK | wxCENTRE | wxICON_WARNING, this);
    } else {
      model->updateDescription(row, newValue);
    }
  } else if (column == 1) {
    const int hours = std::stoi(newValue);
    if (hours <= 0) {
      event.Veto();
      wxMessageBox(nonPositiveHours, invalidValueTitle, wxOK | wxCENTRE | wxICON_WARNING, this);
    } else {
      model->updateHours(row, hours);
    }
  } else {
    event.Veto();
  }
  event.Skip();
}

void EstimatorFrame::onQuestionCellChange(wxGridEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const int row = event.GetRow();
  const int column = event.GetCol();
  std::string newValue = m_questionGrid->GetCellValue(row, column).Trim().ToStdString();
  if (column == 0) {
    if (newValue.empty()) {
      event.Veto();
      wxMessageBox(emptyQuestion, invalidValueTitle, wxOK | wxCENTRE | wxICON_WARNING, this);
    } else {
      model->updateQuestion(row, newValue);
    }
  } else if (column == 1) {
    model->updateAnswer(row, newValue);
  } else {
    event.Veto();
  }
  event.Skip();
}

void EstimatorFrame::onTaskGridRightClick(wxGridEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const int row = event.GetRow();
  if (row < 0 || row >= m_taskGrid->GetNumberRows()) {
    return;
  }
  m_taskGrid->SelectRow(row);
  wxMenu menu;
  menu.Append(DELETE_ROW_ACTION, deleteRowLabel);
  const int selection = m_taskGrid->GetPopupMenuSelectionFromUser(menu, event.GetPosition());
  if (selection == DELETE_ROW_ACTION) {
    model->deleteTask(row);
  }
}

void EstimatorFrame::onQuestionGridRightClick(wxGridEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const int row = event.GetRow();
  if (row < 0 || row >= m_questionGrid->GetNumberRows()) {
    return;
  }
  m_questionGrid->SelectRow(row);
  wxMenu menu;
  menu.Append(DELETE_ROW_ACTION, deleteRowLabel);
  const int selection = m_questionGrid->GetPopupMenuSelectionFromUser(menu, event.GetPosition());
  if (selection == DELETE_ROW_ACTION) {
    model->deleteQuestion(row);
  }
}

void EstimatorFrame::onTaskGridRowMove(wxGridEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const int from = event.GetRow();
  const int to = event.GetNewRow();
  model->moveTask(from, to);
  event.Veto();
}

void EstimatorFrame::onQuestionGridRowMove(wxGridEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const int from = event.GetRow();
  const int to = event.GetNewRow();
  model->moveQuestion(from, to);
  event.Veto();
}

void EstimatorFrame::resizeGrid(wxSizeEvent &event) {
  wxGrid *grid = wxDynamicCast(event.GetEventObject(), wxGrid);
  if (!grid) {
    event.Skip();
    return;
  }
  int totalWidth = grid->GetClientSize().GetWidth();
  int rowLabelWidth = grid->GetRowLabelSize();
  int availableWidth = totalWidth - rowLabelWidth;
  int columnCount = grid->GetNumberCols();
  if (columnCount > 0 && availableWidth > 0) {
    int columnWidth = availableWidth / columnCount;
    for (int i = 0; i < columnCount; ++i) {
      grid->SetColSize(i, columnWidth);
    }
  }
  grid->AutoSizeRows(false);
  event.Skip();
}

void EstimatorFrame::onNew(wxCommandEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  if (wxMessageBox("Are you sure you want to start a new estimate?", "New", wxYES_NO | wxCENTRE | wxICON_QUESTION, this) == wxYES) {
    m_filename->Clear();
    m_descriptionField->Clear();
    m_hoursField->SetValue(0);
    m_questionField->Clear();
    m_answerField->Clear();
    model->reset();
    m_manager->clearUndoRedo();
  }
}

void EstimatorFrame::onOpen(wxCommandEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  wxString openFilePath = wxFileSelector(openFileTitle, "", "", ".json", "JSON files (*.json)|*.json|All files|*", wxFD_OPEN | wxFD_FILE_MUST_EXIST | wxFD_CHANGE_DIR, this);
  if (openFilePath.empty()) {
    return;
  }
  wxFile inputFile(openFilePath);
  if (!inputFile.IsOpened()) {
    wxLogError("Cannot open file '%s'.", openFilePath);
    return;
  }
  wxString contents;
  inputFile.ReadAll(&contents);
  try {
    model->fromJson(contents.ToStdString());
  } catch (...) {
    wxMessageBox("Invalid file format.", openFileTitle, wxOK | wxCENTRE | wxICON_ERROR, this);
    return;
  }
  m_filename->Assign(openFilePath);
  m_manager->clearUndoRedo();
}

void EstimatorFrame::onSave(wxCommandEvent &event) {
  if (m_filename->Exists()) {
    writeToFile(m_filename->GetFullPath());
  } else {
    onSaveAs(event);
  }
}

void EstimatorFrame::onSaveAs(wxCommandEvent &event) {
  wxString saveFilePath = wxFileSelector(saveFileTitle, "", "", ".json", "JSON files (*.json)|*.json|All files|*", wxFD_SAVE | wxFD_OVERWRITE_PROMPT | wxFD_CHANGE_DIR, this);
  if (saveFilePath.empty()) {
    return;
  }
  if (writeToFile(saveFilePath)) {
    m_filename->Assign(saveFilePath);
    updateStatusText();
  }
}

bool EstimatorFrame::writeToFile(const wxString &path) {
  const std::unique_ptr<Model> &model = m_manager->getModel();
  wxFile saveFile;
  saveFile.Create(path, true);
  if (!saveFile.Write(model->toJson())) {
    wxLogError("Failed to save to '%s'.", path);
    saveFile.Close();
    return false;
  }
  saveFile.Close();
  m_manager->markClean();
  wxMessageBox("Changes saved successfully.", saveFileTitle, wxOK | wxCENTRE | wxICON_INFORMATION, this);
  return true;
}

void EstimatorFrame::onExit(wxCommandEvent &event) {
  Close(false);
}

void EstimatorFrame::onUndo(wxCommandEvent &event) {
  m_manager->undo();
}

void EstimatorFrame::onRedo(wxCommandEvent &event) {
  m_manager->redo();
}

void EstimatorFrame::onAbout(wxCommandEvent &event) {
  wxMessageBox("Estimator - Written by Saba Saba", "About Estimator", wxOK | wxCENTRE | wxICON_INFORMATION, this);
}

void EstimatorFrame::addTask(wxCommandEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const std::string description = m_descriptionField->GetValue().Trim().ToStdString();
  const int hours = m_hoursField->GetValue();
  if (description.empty()) {
    wxMessageBox(emptyDescription, invalidValueTitle, wxOK | wxCENTRE | wxICON_WARNING, this);
    return;
  }
  if (hours <= 0) {
    wxMessageBox(nonPositiveHours, invalidValueTitle, wxOK | wxCENTRE | wxICON_WARNING, this);
    return;
  }
  model->addTask(Task(description, hours));
  m_descriptionField->Clear();
  m_hoursField->SetValue(0);
}

void EstimatorFrame::addQuestion(wxCommandEvent &event) {
  std::unique_ptr<Model> &model = m_manager->getModel();
  const std::string question = m_questionField->GetValue().Trim().ToStdString();
  const std::string answer = m_answerField->GetValue().Trim().ToStdString();
  if (question.empty()) {
    wxMessageBox(emptyQuestion, invalidValueTitle, wxOK | wxCENTRE | wxICON_WARNING, this);
    return;
  }
  model->addQuestion(Question(question, answer));
  m_questionField->Clear();
  m_answerField->Clear();
}

void EstimatorFrame::onBufferChange(wxCommandEvent &event) {
  m_manager->getModel()->setBuffer(m_bufferField->GetValue());
}

void EstimatorFrame::onClosing(wxCloseEvent &event) {
  if (m_manager->isDirty() && wxMessageBox("You have unsaved changes that may be lost. Are you sure you want to close the application?", "Unsaved Changes", wxYES_NO | wxCENTRE | wxICON_EXCLAMATION, this) == wxNO) {
    event.Veto();
    return;
  }
  event.Skip();
}
