#include <wx/wxprec.h>

#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

class EstimatorApp : public wxApp {
  public:
    virtual bool OnInit();
};

class EstimatorFrame : public wxFrame {
  public:
    EstimatorFrame();
};

wxIMPLEMENT_APP(EstimatorApp);

bool EstimatorApp::OnInit() {
  EstimatorFrame *frame = new EstimatorFrame();
  frame->Show(true);
  return true;
}

EstimatorFrame::EstimatorFrame() : wxFrame(NULL, wxID_ANY, "Estimator") {
}
