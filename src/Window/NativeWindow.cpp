// OS-specific window calls. Kept in a separate file because windows.h and X11
// define names (Window, None, Status) that clash with this project and SFML.
#include <SFML/Window/WindowHandle.hpp>

#if defined(_WIN32)
#include <windows.h>

void MinimizeNativeWindow(sf::WindowHandle handle) {
	ShowWindow(handle, SW_MINIMIZE);
}

void SetupNativeWindow(sf::WindowHandle) {}
#elif defined(__linux__)
#include <X11/Xlib.h>

// A window made with sf::Style::None tells the window manager it can't be moved, minimized
// or closed, so GNOME and KDE hide the close button in their window overview.
// Keep the window frameless, but allow those actions again.
void SetupNativeWindow(sf::WindowHandle handle) {
	Display* display = XOpenDisplay(nullptr);
	if (!display)
		return;

	struct MotifWmHints {
		unsigned long flags;
		unsigned long functions;
		unsigned long decorations;
		long input_mode;
		unsigned long status;
	};
	const unsigned long MWM_HINTS_FUNCTIONS = 1UL << 0;
	const unsigned long MWM_HINTS_DECORATIONS = 1UL << 1;
	const unsigned long MWM_FUNC_MOVE = 1UL << 2;
	const unsigned long MWM_FUNC_MINIMIZE = 1UL << 3;
	const unsigned long MWM_FUNC_CLOSE = 1UL << 5;

	MotifWmHints hints{};
	hints.flags = MWM_HINTS_FUNCTIONS | MWM_HINTS_DECORATIONS;
	hints.functions = MWM_FUNC_MOVE | MWM_FUNC_MINIMIZE | MWM_FUNC_CLOSE;
	hints.decorations = 0; // still no system title bar: the app draws its own

	Atom hints_atom = XInternAtom(display, "_MOTIF_WM_HINTS", False);
	XChangeProperty(display, handle, hints_atom, hints_atom, 32, PropModeReplace,
		reinterpret_cast<unsigned char*>(&hints), 5);
	XFlush(display);
	XCloseDisplay(display);
}

void MinimizeNativeWindow(sf::WindowHandle handle) {
	Display* display = XOpenDisplay(nullptr);
	if (!display)
		return;
	XIconifyWindow(display, handle, DefaultScreen(display));
	XFlush(display);
	XCloseDisplay(display);
}
#else
void MinimizeNativeWindow(sf::WindowHandle) {}
void SetupNativeWindow(sf::WindowHandle) {}
#endif
