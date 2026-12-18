#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>

#include <X11/Xaw/Box.h>
#include <X11/Xaw/Command.h>
#include <X11/Xaw/Label.h>
#include <X11/Xaw/List.h>
#include <X11/Xaw/Form.h>
#include <X11/Xaw/MenuButton.h>
#include <X11/Xaw/Paned.h>
#include <X11/Xaw/Scrollbar.h>
#include <X11/Xaw/SimpleMenu.h>
#include <X11/Xaw/SmeBSB.h>
#include <X11/Xaw/Text.h>
#include <X11/Xaw/AsciiText.h>
#include <X11/Xaw/Toggle.h>
#include <X11/Xaw/Viewport.h>

void runCommand(Widget w, XtPointer client_data, XtPointer call_data);

void extraToggle(Widget w, XtPointer client_data, XtPointer call_data);

Widget toplevel, viewport, label, runBox, runButton, runEntry, toggleButton, extraBox, extraToggle1, extraToggle2, extraToggle3;

int main(int argc, char *argv[]) {
    XtAppContext app;
    
    toplevel = XtVaAppInitialize(&app, "xawrun", NULL, 0, &argc, argv, NULL, 
    XtNminWidth, 200,
    XtNminHeight, 100, 
    XtNwidth, 200,
    XtNheight, 100,
    NULL);
        
    viewport = XtVaCreateManagedWidget("pageContainer", panedWidgetClass, toplevel,
    XtNvSpace, 0,
    XtNhSpace, 0,
    XtNborderWidth, 0,
    XtNdefaultDistance, 0,
    XtNorientation, XtorientVertical,
    XtNshowGrip, False,
    NULL);
    
    Dimension height1 = 24;
    label = XtVaCreateManagedWidget("label", labelWidgetClass, viewport,
        XtNlabel, "Enter a command",
        XtNjustify, XtJustifyCenter,
        XtNwidth, 200,
        XtNborderWidth, 0,
        XtNtop, XtChainTop,
        XtNbottom, XtChainTop,
        XtNleft, XtChainLeft,
        XtNright, XtChainRight,
        XtNheight, height1,
        XtNminHeight, height1,
        XtNmaxHeight, height1,
        XtNshowGrip, False,
        XtNskipAdjust, True,
        NULL);
        
    runEntry = XtVaCreateManagedWidget("runEntry", asciiTextWidgetClass, viewport,
        XtNjustify, XtJustifyCenter,
        XtNeditType, XawtextEdit,
        XtNstring, NULL,
        XtNwidth, 200,
        XtNwidth, 50,
        XtNallowResize, true,
        XtNborderWidth, 0,
        XtNtop, XtChainTop,
        XtNbottom, XtChainTop,
        XtNleft, XtChainLeft,
        XtNright, XtChainRight,
        XtNshowGrip, False,
        XtNskipAdjust, False,
        NULL);
        
    runBox = XtVaCreateManagedWidget("runBox", formWidgetClass, viewport,
        XtNskipAdjust, True,
        XtNshowGrip, False,
        XtNwidth, 200,
        NULL);
        
        toggleButton = XtVaCreateManagedWidget("toggleButton", toggleWidgetClass, runBox,
            XtNlabel, "Options",
            XtNleft,  XtChainLeft,
            XtNright,  XtChainLeft,
            NULL);
        XtAddCallback(toggleButton, XtNcallback, extraToggle, true);

        runButton = XtVaCreateManagedWidget("runButton", commandWidgetClass, runBox,
            XtNfromHoriz, toggleButton,
            XtNlabel, "Run",
            XtNleft,  XtChainRight,
            XtNright,  XtChainRight,
            NULL);
        XtAddCallback(runButton, XtNcallback, runCommand, NULL);
        
    extraBox = XtVaCreateWidget("extraBox", boxWidgetClass, viewport,
        XtNskipAdjust, True,
        XtNshowGrip, False,
        XtNwidth, 200,
        XtNminHeight, 100, 
        NULL);
        
            extraToggle1 = XtVaCreateManagedWidget("extraToggle1", toggleWidgetClass, extraBox,
                XtNlabel, "xterm",
                NULL);
            XtAddCallback(extraToggle1, XtNcallback, extraToggle, true);
            
            extraToggle2 = XtVaCreateManagedWidget("extraToggle2", toggleWidgetClass, extraBox,
                XtNlabel, "Allow newline",
                NULL);
            XtAddCallback(extraToggle2, XtNcallback, extraToggle, true);
            
            extraToggle3 = XtVaCreateManagedWidget("extraToggle3", toggleWidgetClass, extraBox,
                XtNlabel, "Exit",
                NULL);
            XtAddCallback(extraToggle2, XtNcallback, extraToggle, true);
    
    XtRealizeWidget(toplevel);
    XtAppMainLoop(app);
    
    return 0;
}

bool xterm;
bool allowNewLine;

void extraToggle(Widget w, XtPointer client_data, XtPointer call_data) {
    if (w == toggleButton) {
        Boolean state = false;
        XtVaGetValues(w,
            XtNstate, &state,
            NULL);
            
        if (state) {
            XtManageChild(extraBox);
        } else {
            XtUnmanageChild(extraBox);
        }
    } else if (w == extraToggle1) {
        Boolean state = false;
        XtVaGetValues(w,
            XtNstate, &state,
            NULL);
            
        if (state) {
            xterm = true;
        } else {
            xterm = false;
        }
    }
}

void runCommand(Widget w, XtPointer client_data, XtPointer call_data) {
    String command;
    XtVaGetValues(runEntry, XtNstring, &command, NULL);
    XCloseDisplay(XtDisplay(w));
    if (xterm == false) {
        system(command);
    } else {
        char xtermcmd[strlen(command) + 16];
        sprintf(xtermcmd, "xterm -hold -e %s", command);
        system(xtermcmd);
    }
    exit(0);
}