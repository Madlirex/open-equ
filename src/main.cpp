#include <wx/wx.h>

class MainFrame : public wxFrame
{
public:
    MainFrame() : wxFrame(nullptr, wxID_ANY, "OpenEqu")
    {
        auto* panel = new wxPanel(this);
        new wxStaticText(panel, wxID_ANY, "Hello OpenEqu!", wxPoint(20, 20));
    }
};

class OpenEquApp : public wxApp
{
public:
    bool OnInit() override
    {
        auto* frame = new MainFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(OpenEquApp); // NOLINT(*-pro-type-static-cast-downcast)
