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
  private:
    void initializeMenu();
};
