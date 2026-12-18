#include <stdio.h>
#include <stdlib.h>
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

/* 0 the application logic */

/* void toggleClick(Widget w, XtPointer client_data, XtPointer call_data) {
    Boolean state = False;
    XtVaGetValues(w,
        XtNstate, &state,
        NULL);
        
    if (state) {
        XtVaSetValues(w, XtNlabel, "ON", NULL);
    } else {
        XtVaSetValues(w, XtNlabel, "OFF", NULL);
    }
}

void listSelect(Widget w, XtPointer client_data, XtPointer call_data) {
    XawListReturnStruct *item = (XawListReturnStruct *)call_data;
} */

void applyColors(Widget w, XtPointer client_data, XtPointer call_data);

/* 0 some page functionality things */

Widget mainpage, colors, fonts, editor;
Widget colorstxtentry1, colortestlabel, colorstxtentry2, colorstxtentry3, invalidcolorlabel;
Widget fontstxtentry1, fontstxtentry2, fontstxtentry3, fontstxtentry4, fontstxtentry5, invalidfontlabel;
void selectPage(Widget w, XtPointer client_data, XtPointer call_data);

/* 0 The widgets */

int main(int argc, char *argv[]) {
    XtAppContext app;
    Widget toplevel, viewport, settingsBox, label, toggle, colorsButton, fontsButton, editorButton, spacer;

    toplevel = XtVaAppInitialize(&app, "xawconfig", NULL, 0, &argc, argv, NULL, 
    XtNminWidth, 330,
    XtNminHeight, 200, 
    XtNmaxWidth, 330,
    XtNmaxHeight, 200, 
    NULL);
        
    viewport = XtVaCreateManagedWidget("pageContainer", formWidgetClass, toplevel,
    XtNvSpace, 0,
    XtNhSpace, 0,
    XtNborderWidth, 0,
    XtNdefaultDistance, 0,
    NULL);

    /* 1 The main page */
    mainpage = XtVaCreateManagedWidget("mainpage", panedWidgetClass, viewport, 
        XtNwidth, 330,
        XtNheight, 200,
        XtNborderWidth, 0,
        NULL);

        /* 2 The label */
        label = XtVaCreateManagedWidget("label", labelWidgetClass, mainpage,
            XtNlabel, "The X11 configurator",
            XtNjustify, XtJustifyCenter,
            XtNwidth, 330,
            XtNborderWidth, 0,
            XtNtop, XtChainTop,
            XtNbottom, XtChainTop,
            XtNleft, XtChainLeft,
            XtNright, XtChainRight,
            NULL);
    
        /* 2 The buttons */
        settingsBox = XtVaCreateManagedWidget("settingsBox", boxWidgetClass, mainpage,
            XtNorientation, XtorientHorizontal,
            XtNshowGrip, False,
            NULL);
    
            /* 3 Settings box */
            colorsButton = XtVaCreateManagedWidget("colorsButton", commandWidgetClass, settingsBox,
                XtNlabel, "Colors",
                NULL);
            XtAddCallback(colorsButton, XtNcallback, selectPage, "colors");
            
            fontsButton = XtVaCreateManagedWidget("fontsButton", commandWidgetClass, settingsBox,
                XtNlabel, "Fonts",
                NULL);
            XtAddCallback(fontsButton, XtNcallback, selectPage, "fonts");
            
            editorButton = XtVaCreateManagedWidget("editorButton", commandWidgetClass, settingsBox,
                XtNlabel, "Editor",
                NULL);
            XtAddCallback(editorButton, XtNcallback, selectPage, "editor");
        
            /* toggle = XtVaCreateManagedWidget("toggleButton", toggleWidgetClass, settingsBox,
                XtNlabel, "OFF",
                NULL);
            XtAddCallback(toggle, XtNcallback, toggleClick, "ON"); */
            
    /* 1 Colors page */
    Widget backbtn, colorsPane, colorssubpane, colorstxtentrylabel, colorstxtentrylabel1, colorsapplybtn;
    
    colors = XtVaCreateManagedWidget("colors", panedWidgetClass, viewport, 
        XtNwidth, 330,
        XtNheight, 200,
        XtNborderWidth, 0,
        NULL);
        
        /* 2 Label */
        label = XtVaCreateManagedWidget("label", labelWidgetClass, colors,
                XtNlabel, "Colors",
                XtNjustify, XtJustifyCenter,
                XtNwidth, 330,
                XtNborderWidth, 0,
                XtNtop, XtChainTop,
                XtNbottom, XtChainTop,
                XtNleft, XtChainLeft,
                XtNright, XtChainRight,
                NULL);
                
        /* 2 the other box */
        colorsPane = XtVaCreateManagedWidget("colorsPane", boxWidgetClass, colors,
            XtNshowGrip, False,
            XtNwidth, 100,
            NULL);
            
            /* 3 the children */
            backbtn = XtVaCreateManagedWidget("backbtn", commandWidgetClass, colorsPane,
                XtNlabel, "Back",
                NULL);
            XtAddCallback(backbtn, XtNcallback, selectPage, "mainpage");
            
            spacer = XtVaCreateManagedWidget("spacer", labelWidgetClass, colorsPane,
                XtNlabel, "",
                XtNwidth, 32767,
                XtNheight, 1,
                XtNborderWidth, 0,
                NULL);
            
            colorssubpane = XtVaCreateManagedWidget("colorssubpane", formWidgetClass, colorsPane, 
                XtNwidth, 330,
                XtNborderWidth, 0,
                XtNfromVert, backbtn,
                NULL);
        
                /* 4 the things inside the page */
                colorstxtentrylabel = XtVaCreateManagedWidget("colorstxtentrylabel", labelWidgetClass, colorssubpane,
                        XtNlabel, "Background color",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        NULL);
                        
                colorstxtentry1 = XtVaCreateManagedWidget("colorstxtentry1", asciiTextWidgetClass, colorssubpane,
                        XtNeditType, XawtextEdit,
                        XtNstring, "indigo",
                        XtNheight, 18,
                        XtNfromHoriz, colorstxtentrylabel,
                        NULL);
                        
                colorstxtentrylabel1 = XtVaCreateManagedWidget("colorstxtentrylabel1", labelWidgetClass, colorssubpane,
                        XtNlabel, "Foreground color",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNfromVert, colorstxtentry1,
                        NULL);
                    
                colorstxtentry2 = XtVaCreateManagedWidget("colorstxtentry2", asciiTextWidgetClass, colorssubpane,
                            XtNeditType, XawtextEdit,
                            XtNstring, "khaki",
                            XtNheight, 18,
                            XtNfromHoriz, colorstxtentrylabel,
                            XtNfromVert, colorstxtentry1,
                            NULL);
                            
                colorstxtentrylabel = XtVaCreateManagedWidget("colorstxtentrylabel", labelWidgetClass, colorssubpane,
                        XtNlabel, "Border color",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNfromVert, colorstxtentry2,
                        NULL);
                    
                colorstxtentry3 = XtVaCreateManagedWidget("colorstxtentry3", asciiTextWidgetClass, colorssubpane,
                            XtNeditType, XawtextEdit,
                            XtNstring, "sky blue",
                            XtNheight, 18,
                            XtNfromHoriz, colorstxtentrylabel1,
                            XtNfromVert, colorstxtentry2,
                            NULL);
                                                    
                colorsapplybtn = XtVaCreateManagedWidget("colorsapplybtn", commandWidgetClass, colorssubpane,
                            XtNlabel, "Apply",
                            XtNfromVert, colorstxtentry3,
                            NULL);
                        XtAddCallback(colorsapplybtn, XtNcallback, applyColors, "NULL");
            
                colortestlabel = XtVaCreateManagedWidget("colortestlabel", labelWidgetClass, colorssubpane,
                            XtNwidth, 100,
                            XtNheight, 50,
                            XtNlabel, "Color",
                            XtNbackground, (XtArgVal)arc4random(), 
                            XtNforeground, (XtArgVal)arc4random(), 
                            XtNborder, (XtArgVal)arc4random(), 
                            XtNborderWidth, 2, 
                            XtNtop, XtChainTop,
                            XtNbottom, XtChainTop,
                            XtNleft, XtChainLeft,
                            XtNfromVert, colorsapplybtn,
                            XtNhorizDistance, 210,
                            XtNvertDistance, -10,
                            NULL);
                        
                invalidcolorlabel = XtVaCreateWidget("invalidcolorlabel", labelWidgetClass, colorssubpane,
                            XtNlabel, "Invalid color",
                            XtNborderWidth, 0, 
                            XtNtop, XtChainTop,
                            XtNbottom, XtChainTop,
                            XtNleft, XtChainLeft,
                            XtVaTypedArg, XtNbackground, XtRString, "Red",   strlen("Red") + 1,
                            XtVaTypedArg, XtNforeground, XtRString, "white",   strlen("white") + 1,
                            XtNfromVert, colorsapplybtn,
                            XtNfromHoriz, colorsapplybtn,
                            XtNhorizDistance, 50,
                            XtNvertDistance, 26,
                            NULL);
                    XtUnmanageChild(invalidcolorlabel);
                
    /* 1 Fonts */    
    Widget fontsPane, fontssubpane, fontstxtentrylabel, fontsapplybtn;
    fonts = XtVaCreateManagedWidget("fonts", panedWidgetClass, viewport, 
            XtNwidth, 330,
            XtNheight, 200,
            XtNborderWidth, 0,
            NULL);
            
            /* 2 Label */
            label = XtVaCreateManagedWidget("label", labelWidgetClass, fonts,
                    XtNlabel, "Fonts",
                    XtNjustify, XtJustifyCenter,
                    XtNwidth, 330,
                    XtNborderWidth, 0,
                    XtNtop, XtChainTop,
                    XtNbottom, XtChainTop,
                    XtNleft, XtChainLeft,
                    XtNright, XtChainRight,
                    NULL);
                    
            /* 2 the other box */
            fontsPane = XtVaCreateManagedWidget("fontsPane", boxWidgetClass, fonts,
                XtNshowGrip, False,
                XtNwidth, 100,
                NULL);
                
                /* 3 the children */
                backbtn = XtVaCreateManagedWidget("backbtn", commandWidgetClass, fontsPane,
                    XtNlabel, "Back",
                    NULL);
                XtAddCallback(backbtn, XtNcallback, selectPage, "mainpage");
            
                fontstxtentrylabel = XtVaCreateManagedWidget("fontstxtentrylabel", labelWidgetClass, fontsPane,
                        XtNlabel, "Use xfontsel for fonts",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        NULL);
                        
                invalidfontlabel = XtVaCreateWidget("invalidfontlabel", labelWidgetClass, fontsPane,
                        XtNlabel, "Invalid font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtVaTypedArg, XtNbackground, XtRString, "red",   strlen("red") + 1,
                        XtVaTypedArg, XtNforeground, XtRString, "white",   strlen("white") + 1,
                        XtNfromHoriz, fontstxtentrylabel,
                        NULL);
        
                fontssubpane = XtVaCreateManagedWidget("fontssubpane", formWidgetClass, fontsPane, 
                    XtNwidth, 330,
                    XtNborderWidth, 0,
                    XtNfromVert, backbtn,
                    NULL);
            
                    /* 4 the things inside the page */
                    fontstxtentrylabel = XtVaCreateManagedWidget("fontstxtentrylabel", labelWidgetClass, fontssubpane,
                        XtNlabel, "Title font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNwidth, 100,
                        NULL);
                        
                    fontstxtentry1 = XtVaCreateManagedWidget("fontstxtentry1", asciiTextWidgetClass, fontssubpane,
                        XtNeditType, XawtextEdit,
                        XtNstring, NULL,
                        XtNheight, 18,
                        XtNfromHoriz, fontstxtentrylabel,
                        XtNwidth, 206,
                        NULL);
                        
                    fontstxtentrylabel = XtVaCreateManagedWidget("fontstxtentrylabel", labelWidgetClass, fontssubpane,
                        XtNlabel, "Resize font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNfromVert, fontstxtentry1,
                        XtNwidth, 100,
                        NULL);
                        
                    fontstxtentry2 = XtVaCreateManagedWidget("fontstxtentry2", asciiTextWidgetClass, fontssubpane,
                        XtNeditType, XawtextEdit,
                        XtNstring, NULL,
                        XtNheight, 18,
                        XtNfromHoriz, fontstxtentrylabel,
                        XtNfromVert, fontstxtentry1,
                        XtNwidth, 206,
                        NULL);
                        
                    fontstxtentrylabel = XtVaCreateManagedWidget("fontstxtentrylabel", labelWidgetClass, fontssubpane,
                        XtNlabel, "Menu font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNfromVert, fontstxtentry2,
                        XtNwidth, 100,
                        NULL);
                        
                    fontstxtentry3 = XtVaCreateManagedWidget("fontstxtentry3", asciiTextWidgetClass, fontssubpane,
                        XtNeditType, XawtextEdit,
                        XtNstring, NULL,
                        XtNheight, 18,
                        XtNfromHoriz, fontstxtentrylabel,
                        XtNfromVert, fontstxtentry2,
                        XtNwidth, 206,
                        NULL);
                        
                    fontstxtentrylabel = XtVaCreateManagedWidget("fontstxtentrylabel", labelWidgetClass, fontssubpane,
                        XtNlabel, "Icon font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNfromVert, fontstxtentry3,
                        XtNwidth, 100,
                        NULL);
                        
                    fontstxtentry4 = XtVaCreateManagedWidget("fontstxtentry4", asciiTextWidgetClass, fontssubpane,
                        XtNeditType, XawtextEdit,
                        XtNstring, NULL,
                        XtNheight, 18,
                        XtNfromHoriz, fontstxtentrylabel,
                        XtNfromVert, fontstxtentry3,
                        XtNwidth, 206,
                        NULL);
                        
                    fontstxtentrylabel = XtVaCreateManagedWidget("fontstxtentrylabel", labelWidgetClass, fontssubpane,
                        XtNlabel, "Manager font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNfromVert, fontstxtentry4,
                        XtNwidth, 100,
                        NULL);
                        
                    fontstxtentry5 = XtVaCreateManagedWidget("fontstxtentry5", asciiTextWidgetClass, fontssubpane,
                        XtNeditType, XawtextEdit,
                        XtNstring, NULL,
                        XtNheight, 18,
                        XtNfromHoriz, fontstxtentrylabel,
                        XtNfromVert, fontstxtentry4,
                        XtNwidth, 206,
                        NULL);
                            
                    fontsapplybtn = XtVaCreateManagedWidget("fontsapplybtn", commandWidgetClass, fontssubpane,
                        XtNlabel, "Apply",
                        XtNfromVert, fontstxtentry5,
                        XtNwidth, 190,
                        XtNhorizDistance, 70,
                        NULL);
                    XtAddCallback(backbtn, XtNcallback, selectPage, "mainpage");  
                    
    /* 1 Editor */    
    Widget editorPane, editorsubpane, editorlabel;
    editor = XtVaCreateManagedWidget("editor", panedWidgetClass, viewport, 
            XtNwidth, 330,
            XtNheight, 200,
            XtNborderWidth, 0,
            NULL);
            
            /* 2 Label */
            label = XtVaCreateManagedWidget("label", labelWidgetClass, editor,
                    XtNlabel, "Editor",
                    XtNjustify, XtJustifyCenter,
                    XtNwidth, 330,
                    XtNborderWidth, 0,
                    XtNtop, XtChainTop,
                    XtNbottom, XtChainTop,
                    XtNleft, XtChainLeft,
                    XtNright, XtChainRight,
                    NULL);
                    
            /* 2 the other box */
            editorPane = XtVaCreateManagedWidget("editorPane", boxWidgetClass, editor,
                XtNshowGrip, False,
                XtNwidth, 100,
                NULL);
                
                /* 3 the children */
                backbtn = XtVaCreateManagedWidget("backbtn", commandWidgetClass, editorPane,
                    XtNlabel, "Back",
                    NULL);
                XtAddCallback(backbtn, XtNcallback, selectPage, "mainpage");
                
                spacer = XtVaCreateManagedWidget("spacer", labelWidgetClass, editorPane,
                    XtNlabel, "",
                    XtNwidth, 32767,
                    XtNheight, 1,
                    XtNborderWidth, 0,
                    NULL);
                
                editorsubpane = XtVaCreateManagedWidget("editorsubpane", formWidgetClass, editorPane, 
                    XtNwidth, 330,
                    XtNborderWidth, 0,
                    XtNfromVert, backbtn,
                    NULL);
            
                    /* 4 the things inside the page */
                    editorlabel = XtVaCreateManagedWidget("editorlabel", labelWidgetClass, editorsubpane,
                        XtNlabel, "Title font",
                        XtNborderWidth, 0, 
                        XtNtop, XtChainTop,
                        XtNbottom, XtChainTop,
                        XtNleft, XtChainLeft,
                        XtNwidth, 100,
                        NULL);
                                  
    /* 1 final things */    
    XtUnmanageChild(colors);
    XtUnmanageChild(fonts);
    XtUnmanageChild(editor);
    
    XtRealizeWidget(toplevel);
    XtAppMainLoop(app);

    return 0;
}


/* 0 Logic that has to come after main things for some reason */

void selectPage(Widget w, XtPointer client_data, XtPointer call_data) {
    char *page = (char *)client_data;
    XtUnmanageChild(mainpage);
    XtUnmanageChild(colors);
    XtUnmanageChild(fonts);
    XtUnmanageChild(editor);
    
    if (strcmp(page, "mainpage") == 0) {
        XtManageChild(mainpage);
    } else if (strcmp(page, "colors") == 0) {
        XtManageChild(colors);
        XtVaSetValues(colortestlabel,
            XtNbackground, (XtArgVal)arc4random(),
            XtNforeground, (XtArgVal)arc4random(),
            XtNborder, (XtArgVal)arc4random(),
            NULL
        );
    } else if (strcmp(page, "fonts") == 0) {
        XtManageChild(fonts);
    } else if (strcmp(page, "editor") == 0) {
        XtManageChild(editor);
    }
}

void applyColors(Widget w, XtPointer client_data, XtPointer call_data) {
    XtUnmanageChild(invalidcolorlabel);
    String backgroundcolor, foregroundcolor, bordercolor;
    XtVaGetValues(colorstxtentry1, XtNstring, &backgroundcolor, NULL);
    XtVaGetValues(colorstxtentry2, XtNstring, &foregroundcolor, NULL);
    XtVaGetValues(colorstxtentry3, XtNstring, &bordercolor, NULL);
    
    Display *dpy = XtDisplay(colortestlabel);
    Colormap cmap = DefaultColormap(dpy, DefaultScreen(dpy));
    XColor exact, screen;

    if (!XAllocNamedColor(dpy, cmap, backgroundcolor, &screen, &exact) || !XAllocNamedColor(dpy, cmap, foregroundcolor, &screen, &exact) || !XAllocNamedColor(dpy, cmap, bordercolor, &screen, &exact)) {
        XtManageChild(invalidcolorlabel);
        return;
    }
    XtVaSetValues(colortestlabel,
        XtVaTypedArg, XtNbackground, XtRString, backgroundcolor, strlen(backgroundcolor) + 1,
        XtVaTypedArg, XtNforeground, XtRString, foregroundcolor, strlen(foregroundcolor) + 1,
        XtVaTypedArg, XtNborder, XtRString, bordercolor, strlen(bordercolor) + 1,
        NULL
    );
}