#include <stdio.h>
#include <stdlib.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>

#include <X11/Xaw/Box.h>
#include <X11/Xaw/Command.h>
#include <X11/Xaw/Label.h>
#include <X11/Xaw/List.h>
#include <X11/Xaw/MenuButton.h>
#include <X11/Xaw/Paned.h>
#include <X11/Xaw/Scrollbar.h>
#include <X11/Xaw/SimpleMenu.h>
#include <X11/Xaw/SmeBSB.h>
#include <X11/Xaw/Text.h>
#include <X11/Xaw/AsciiText.h>
#include <X11/Xaw/Toggle.h>
#include <X11/Xaw/Viewport.h>

void on_button_click(Widget w, XtPointer client_data, XtPointer call_data) {
    printf("Button clicked: %s\n", (char *)client_data);
}

void on_quit(Widget w, XtPointer client_data, XtPointer call_data) {
    exit(0);
}

void on_list_select(Widget w, XtPointer client_data, XtPointer call_data) {
    XawListReturnStruct *item = (XawListReturnStruct *)call_data;
    printf("Selected item [%d]: %s\n", item->list_index, item->string);
}

int main(int argc, char *argv[]) {
    XtAppContext app;
    Widget toplevel, viewport, paned, button_box;
    Widget menu_bar, menu_btn, menu_btn2, menu, menu_item;
    Widget label, cmd_btn, toggle, text_box, list, scrollbar;

    toplevel = XtVaAppInitialize(&app, "AthenaShowcase", NULL, 0, &argc, argv, NULL, NULL);

    viewport = XtVaCreateManagedWidget("viewport", viewportWidgetClass, toplevel,
        XtNallowVert, True,
        XtNwidth, 350,
        XtNheight, 350,
        NULL);

    paned = XtVaCreateManagedWidget("paned", panedWidgetClass, viewport, NULL);

    menu_bar = XtVaCreateManagedWidget("menu_bar", boxWidgetClass, paned,
    XtNorientation, XtorientHorizontal,
    XtNallowResize, True,
    NULL);
    
    menu_btn = XtVaCreateManagedWidget("menuButton", menuButtonWidgetClass, menu_bar,
        XtNlabel, "File Menu",
        XtNmenuName, "fileMenu",
        NULL);
    
	menu_btn2 = XtVaCreateManagedWidget("menuButton", menuButtonWidgetClass, menu_bar,
        XtNlabel, "2222",
        XtNmenuName, "filemenu2",
        NULL);

    menu = XtVaCreatePopupShell("filemenu2", simpleMenuWidgetClass, menu_btn2, NULL);
    menu_item = XtVaCreateManagedWidget("quitItem", smeBSBObjectClass, menu,
        XtNlabel, "Quit Application 2",
        NULL);
    XtAddCallback(menu_item, XtNcallback, on_quit, NULL);
    
    menu = XtVaCreatePopupShell("fileMenu", simpleMenuWidgetClass, menu_btn, NULL);
    menu_item = XtVaCreateManagedWidget("quitItem", smeBSBObjectClass, menu,
        XtNlabel, "Quit Application 1",
        NULL);
    XtAddCallback(menu_item, XtNcallback, on_quit, NULL);


    label = XtVaCreateManagedWidget("label", labelWidgetClass, paned,
        XtNlabel, "X Athena Widgets",
        NULL);

    button_box = XtVaCreateManagedWidget("buttonBox", boxWidgetClass, paned, NULL);

    cmd_btn = XtVaCreateManagedWidget("cmdButton", commandWidgetClass, button_box,
        XtNlabel, "Command Button",
        NULL);
    XtAddCallback(cmd_btn, XtNcallback, on_button_click, "Command Button");

    toggle = XtVaCreateManagedWidget("toggleButton", toggleWidgetClass, button_box,
        XtNlabel, "Toggle Switch",
        NULL);
    XtAddCallback(toggle, XtNcallback, on_button_click, "Toggle Switch");

    text_box = XtVaCreateManagedWidget("textBox", asciiTextWidgetClass, paned,
        XtNeditType, XawtextEdit,
        XtNstring, "Type here! (Athena AsciiText widget)",
        XtNheight, 18,
        NULL);

    static String items[] = { "List Item 1", "List Item 2", "List Item 3", "List Item 4", NULL };
    list = XtVaCreateManagedWidget("listWidget", listWidgetClass, paned,
        XtNlist, items,
        XtNdefaultColumns, 1,
        XtNforceColumns, True,
        NULL);
    XtAddCallback(list, XtNcallback, on_list_select, NULL);

    scrollbar = XtVaCreateManagedWidget("scrollbar", scrollbarWidgetClass, paned,
        XtNorientation, XtorientHorizontal,
        XtNlength, 300,
        NULL);

    XtRealizeWidget(toplevel);
    XtAppMainLoop(app);

    return 0;
}
