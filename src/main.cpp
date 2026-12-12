#include "gui.hpp"

wxIMPLEMENT_APP(EstimatorApp);

bool EstimatorApp::OnInit() {
  EstimatorFrame *frame = new EstimatorFrame();
  frame->Show(true);
  return true;
}

EstimatorFrame::EstimatorFrame() : wxFrame(NULL, wxID_ANY, "Estimator") {
  this->initializeMenu();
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
}
